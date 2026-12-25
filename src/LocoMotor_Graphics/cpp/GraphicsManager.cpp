//Ogre includes
#include <OgreRoot.h>
#include <OgreConfigFile.h>
#include <OgreRenderWindow.h>
#include <OgreGpuProgramManager.h>
#include <OgreShaderGenerator.h>
#include <OgreOverlayManager.h>
#include <OgreOverlaySystem.h>
#include <OgreViewport.h>
#include <OgreMaterialManager.h>
#include <OgreSceneNode.h>
#include <OgreRTShaderSystem.h>
//SDL includes
#include <SDL.h>
#include <SDL_video.h>
#include <SDL_syswm.h>
//Std include
#include <iostream>
//Graphics includes
#include "GraphicsManager.h"
#include "SGTechniqueResolverListener.h"
#include "OverlayManager.h"
//Core includes
#include "Screen.h"
#include "LocalSave.h"
#include "Platform.h"
#include "json/JSON.h"

constexpr const char* FULLSCREENMODE_KEY = "LM_Graphics_Fullscreen";
constexpr const char* WINDOWWIDTH_KEY = "LM_Graphics_WindowWidth";
constexpr const char* WINDOWHEIGHT_KEY = "LM_Graphics_WindowHeight";
constexpr const char* VSYNCCOUNT_KEY = "LM_Graphics_VSync";

using namespace LocoMotor;
using namespace Graphics;

GraphicsManager* GraphicsManager::_instance = nullptr;

GraphicsManager::GraphicsManager() {
	_activeScene = nullptr;
	_mShaderGenerator = nullptr;
	_root = nullptr;
	_nodeRoot = nullptr;
}

GraphicsManager::~GraphicsManager() {
	shutdown();
}

bool LocoMotor::Graphics::GraphicsManager::Init() {
	assert(_instance == nullptr);
	_instance = new GraphicsManager();

	std::string result = _instance->initialize();

	if (result != "") {
		std::cerr << "\033[1;31m" << result << "\033[0m" << std::endl;
		delete _instance;
		_instance = nullptr;
		return false;
	}

	return true;
}

bool LocoMotor::Graphics::GraphicsManager::Init(const Json::JSONObject& graphicsData) {
	assert(_instance == nullptr);
	_instance = new GraphicsManager();

	std::string result = _instance->initialize(graphicsData);

	if (result != "") {
		std::cerr << "\033[1;31m" << result << "\033[0m" << std::endl;
		delete _instance;
		_instance = nullptr;
		return false;
	}

	return true;
}

GraphicsManager* LocoMotor::Graphics::GraphicsManager::GetInstance() {
	assert(_instance != nullptr);
	return _instance;
}

void LocoMotor::Graphics::GraphicsManager::Release() {
	assert(_instance != nullptr);
	Platform::GetInstance()->windowResize = nullptr;
	delete _instance;
	_instance = nullptr;
}

std::string LocoMotor::Graphics::GraphicsManager::initialize() {

	try {
		_root = new Ogre::Root();
	}
	catch (Ogre::Exception e) {
		delete _root;
		_root = nullptr;
		return "Error while constructing internal ogre library: \n\t" + e.getDescription() + "\n\t@" + e.getFile() + ": " + std::to_string(e.getLine());
	}

	if (!OverlayManager::Init()) {
		return "Error while initializing OverlayManager";
	}

	try {
		_root->showConfigDialog(nullptr);
		_root->restoreConfig();
		_root->initialise(false);
	}
	catch (...) {
		return "Error while initializing internal ogre library";
	}

	Platform::GetInstance()->windowResize = [this](int w, int h) { return onWindowChanged(w, h); };

	return "";
}

std::string GraphicsManager::initialize(const Json::JSONObject& graphicsData) {

	_graphicsInitData.readFromJson(graphicsData);

	return initialize();

}

void GraphicsManager::createScene(std::string name) {
	if (_scenes.count(name) > 0) {
		return;
	}
	Ogre::SceneManager* sM = _root->createSceneManager();
	sM->createStaticGeometry(sM->getName() + "_static");

	sM->setShadowTechnique(Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED); //SHADOWTYPE_STENCIL_ADDITIVE, SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED
	sM->setShadowFarDistance(20.0f);
	sM->setShadowTextureSettings(1024, 2, Ogre::PF_DEPTH16);

	_scenes.insert({ name, sM });
	if (_activeScene == nullptr)
		setActiveScene(name);
}

bool GraphicsManager::render() {
	//Si falta la escena no lo consideramos un error fatal
	if (_activeScene == nullptr) return true;

	try {
		_root->renderOneFrame();
	}
	catch (Ogre::Exception o) {
		std::cerr << "\033[1;31m" << "Couldn't render scene: Ogre Exception -> " << o.getDescription() << " @ " << o.getFile()
			<< ":" << o.getLine() << "\033[0m" << std::endl;
		return false;
	}
	return true;
}

Ogre::RenderWindow* GraphicsManager::getRenderWindow() {
	return _mWindow.render;
}

void GraphicsManager::setActiveScene(std::string name) {
	if (_scenes.count(name) == 0) {
		std::cerr << "ERROR: No existe una escena con el nombre \"" << name << "\".\n";
		return;
	}
	for (auto it = _scenes.begin(); it != _scenes.end(); ++it) {
		if (it->first == name) {
			_activeScene = it->second;
			_mShaderGenerator->addSceneManager(it->second);
			_nodeRoot = it->second->getRootSceneNode();

			it->second->addRenderQueueListener(OverlayManager::GetInstance()->getOgreSystem());
			return;
		}
	}
}

int GraphicsManager::getWindowHeight() {
	int w, h;
	SDL_GetWindowSize(_mWindow.native, &w, &h);
	return h;
}

int GraphicsManager::getWindowWidth() {
	int w, h;
	SDL_GetWindowSize(_mWindow.native, &w, &h);
	return w;
}

void LocoMotor::Graphics::GraphicsManager::setFullscreen(bool on) {

	if (getFullscreen() == on) return;

	int desiredWidth = 0;
	int desiredHeigth = 0;
	if (on) {
		desiredWidth = Porting::Screen::GetDesiredWidth();
		desiredHeigth = Porting::Screen::GetDesiredHeight();

		_graphicsInitData._resWidth = getWindowWidth();
		_graphicsInitData._resHeight = getWindowHeight();
	}
	else {
		desiredWidth = _graphicsInitData._resWidth;
		desiredHeigth = _graphicsInitData._resHeight;
	}

	if (on) {
		// Remove decorations and resize to monitor
		SDL_SetWindowBordered(_mWindow.native, SDL_FALSE);
		SDL_SetWindowResizable(_mWindow.native, SDL_FALSE);

		SDL_DisplayMode dm;
		SDL_GetCurrentDisplayMode(0, &dm);
		SDL_SetWindowPosition(_mWindow.native, 0, 0);
		SDL_SetWindowSize(_mWindow.native, dm.w, dm.h);
	}
	else {
		// Restore windowed size and decorations
		SDL_SetWindowBordered(_mWindow.native, SDL_TRUE);
		SDL_SetWindowResizable(_mWindow.native, SDL_TRUE);
		SDL_SetWindowSize(_mWindow.native, desiredWidth, desiredHeigth);
		SDL_SetWindowPosition(_mWindow.native, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
	}
	int w, h;
	SDL_GetWindowSize(_mWindow.native, &w, &h);
	_mWindow.render->resize(w, h);
	_mWindow.render->windowMovedOrResized();

	_isFullscreen = on;

	Porting::LocalSave::SetRegisterInt(FULLSCREENMODE_KEY, on ? 1 : 0);
}

bool LocoMotor::Graphics::GraphicsManager::getFullscreen() const {
	return _isFullscreen;
}

void LocoMotor::Graphics::GraphicsManager::deactivateScene(std::string name) {
	if (_scenes.count(name) == 0) {
		std::cerr << "ERROR: No existe una escena con el nombre \"" << name << "\".\n";
		return;
	}
	for (auto it = _scenes.begin(); it != _scenes.end(); ++it) {
		if (it->first == name) {

			_sceneNodes.clear();
			it->second->setShadowTechnique(Ogre::SHADOWTYPE_NONE);

			it->second->destroyAllCameras();
			it->second->destroyAllParticleSystems();
			it->second->destroyAllAnimations();

			it->second->removeRenderQueueListener(OverlayManager::GetInstance()->getOgreSystem());
			_mShaderGenerator->removeSceneManager(it->second);
			_nodeRoot = nullptr;
			//_activeScene = nullptr;
			return;
		}
	}
}

void LocoMotor::Graphics::GraphicsManager::destroyScene(std::string name) {
	deactivateScene(name);

	//_root->destroySceneManager(_scenes[name]);
	//_scenes.erase(name);
}

void GraphicsManager::loadResources() {
	Ogre::ConfigFile cf;
	cf.load("resources.cfg");

	Ogre::String sec_name , type_name , arch_name;
	Ogre::ConfigFile::SettingsBySection_ seci = cf.getSettingsBySection();

	for (Ogre::ConfigFile::SettingsBySection_::const_iterator it = seci.cbegin(); it != seci.cend(); ++it) {
		sec_name = it->first;
		Ogre::ConfigFile::SettingsMultiMap settings = it->second;
		Ogre::ConfigFile::SettingsMultiMap::iterator i;

		for (i = settings.begin(); i != settings.end(); ++i) {
			type_name = i->first;
			arch_name = i->second;
			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
				arch_name , type_name , sec_name);
		}
	}

	sec_name = "Essential";

	arch_name = "./GraphicSettings";
	type_name = "FileSystem";

	Ogre::ResourceGroupManager::getSingleton().addResourceLocation(arch_name, type_name, sec_name);

	const Ogre::ResourceGroupManager::LocationList genLocs = Ogre::ResourceGroupManager::getSingleton().getResourceLocationList(sec_name);

	Ogre::ResourceGroupManager::getSingleton().addResourceLocation(arch_name + "/RTShaderLib" , type_name , sec_name);
	Ogre::ResourceGroupManager::getSingleton().addResourceLocation(arch_name + "/Main" , type_name , sec_name);


	auto* matMgr = &Ogre::MaterialManager::getSingleton();
	matMgr->setActiveScheme(Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME);

	if (Ogre::RTShader::ShaderGenerator::initialize()) {
		_mShaderGenerator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();

		//_mShaderGenerator->setShaderCachePath("RTShaderCache");

		auto* scheme = _mShaderGenerator->getRenderState(Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME);

		auto* sm = _mShaderGenerator->createSubRenderState(Ogre::RTShader::SRS_SHADOW_MAPPING);
		//sm->setParameter("light_count", std::to_string(3));
		scheme->addTemplateSubRenderState(sm);

		// Create and register the material manager listener if it doesn't exist yet.
		if (!_mMaterialMgrListener) {
			_mMaterialMgrListener = new SGTechniqueResolverListener(_mShaderGenerator);
			Ogre::MaterialManager::getSingleton().addListener((Ogre::MaterialManager::Listener*) _mMaterialMgrListener);
		}
	}
	else {
		std::cerr << "\033[1;31m" << "Shaders couldn't be correctly initialized" << "\033[0m" << std::endl;
		throw 1; //Tenemos que hacer esto para que el try/catch lo pillen
	}

	Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
}

bool GraphicsManager::initWindow(std::string name) {
	uint32_t w, h;
	Ogre::NameValuePairList miscParams;

	//Reads from ogre.cfg, we dont like that i would prefer to read from "playerprefs" like in unity
	Ogre::ConfigOptionMap ropts = _root->getRenderSystem()->getConfigOptions();

	Ogre::StringVector possibleResolutions = Ogre::StringVector(ropts["Video Mode"].possibleValues);

	miscParams["FSAA"] = ropts["FSAA"].currentValue;
	miscParams["gamma"] = ropts["sRGB Gamma Conversion"].currentValue;

	if (!SDL_WasInit(SDL_INIT_VIDEO)) {
		SDL_InitSubSystem(SDL_INIT_VIDEO);
	}

	Uint32 flags = 0;

	int fullscreenModeSaved = Porting::LocalSave::GetRegisterInt(FULLSCREENMODE_KEY, -1);
	if (fullscreenModeSaved == -1) {
		fullscreenModeSaved = _graphicsInitData._fullscreen;
		Porting::LocalSave::SetRegisterInt(FULLSCREENMODE_KEY, fullscreenModeSaved);
	}

	if (fullscreenModeSaved == 1) {
		flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;

		w = Porting::Screen::GetDesiredWidth();
		h = Porting::Screen::GetDesiredHeight();
	}
	else if (fullscreenModeSaved == 2) {
		flags |= SDL_WINDOW_FULLSCREEN;

		w = Porting::Screen::GetDesiredWidth();
		h = Porting::Screen::GetDesiredHeight();
	}
	else {
		int savedWidth = Porting::LocalSave::GetRegisterInt(WINDOWWIDTH_KEY, -1);
		if (savedWidth == -1) {
			savedWidth = _graphicsInitData._resWidth;
		}
		if (savedWidth < 200) {
			savedWidth = 200;
		}
		Porting::LocalSave::SetRegisterInt(WINDOWWIDTH_KEY, savedWidth);

		int savedHeight = Porting::LocalSave::GetRegisterInt(WINDOWHEIGHT_KEY, -1);
		if (savedHeight == -1) {
			savedHeight = _graphicsInitData._resHeight;
		}
		if (savedHeight < 200) {
			savedHeight = 200;
		}
		Porting::LocalSave::SetRegisterInt(WINDOWHEIGHT_KEY, savedHeight);

		w = savedWidth;
		h = savedHeight;
	}

	int savedVSyncValue = Porting::LocalSave::GetRegisterInt(VSYNCCOUNT_KEY, -1);
	if (savedVSyncValue == -1) {
		savedVSyncValue = _graphicsInitData._vSync;
	}
	if (savedVSyncValue < 0) {
		savedVSyncValue = 0;
	}
	Porting::LocalSave::SetRegisterInt(VSYNCCOUNT_KEY, savedVSyncValue);

	if (savedVSyncValue > 0) {
		miscParams["vsync"] = "Yes";
		miscParams["vsyncInterval"] = std::to_string(savedVSyncValue);
	}
	else {
		miscParams["vsync"] = "No";
	}

	_mWindow.native = SDL_CreateWindow(name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _graphicsInitData._resWidth, _graphicsInitData._resHeight, SDL_WINDOW_SHOWN);

	SDL_SysWMinfo wmInfo;
	SDL_VERSION(&wmInfo.version);
	SDL_GetWindowWMInfo(_mWindow.native , &wmInfo);

	miscParams["externalWindowHandle"] = Ogre::StringConverter::toString(size_t(wmInfo.info.win.window));

	_mWindow.render = _root->createRenderWindow(name, w, h, false, &miscParams);

	setFullscreen(flags > 0);

	_isFullscreen = flags > 0;

	try {
		loadResources();
	}
	catch (Ogre::Exception e) {
		std::cerr << "\033[1;31m" << e.getDescription() << "\033[0m" << std::endl;
		return false;
	}

	return true;
}


void GraphicsManager::shutdown() {

	for (auto& nameNodePair : _sceneNodes) {
		_nodeRoot->removeAndDestroyChild(nameNodePair.second);
	}
	_sceneNodes.clear();

	// Unregister the material manager listener.
	if (_mMaterialMgrListener != nullptr) {
	// Restore default scheme.
		Ogre::MaterialManager::getSingleton().setActiveScheme(Ogre::MaterialManager::DEFAULT_SCHEME_NAME);
		Ogre::MaterialManager::getSingleton().removeListener((Ogre::MaterialManager::Listener*) _mMaterialMgrListener);
		delete _mMaterialMgrListener;
		_mMaterialMgrListener = nullptr;
	}

	// Destroy RTShader system.
	if (_mShaderGenerator != nullptr) {
		Ogre::RTShader::ShaderGenerator::destroy();
		_mShaderGenerator = nullptr;
	}

	for (auto it = _scenes.begin(); it != _scenes.end(); it = _scenes.erase(it)) {
		if (it->second == _activeScene) {
			_activeScene = nullptr;
		}
		it->second->removeRenderQueueListener(OverlayManager::GetInstance()->getOgreSystem());
		_root->destroySceneManager(it->second);
		//delete it->second;
	}

	if (_mWindow.render != nullptr) {
		_root->destroyRenderTarget(_mWindow.render);
		_mWindow.render = nullptr;
	}

	if (_mWindow.native != nullptr) {
		SDL_DestroyWindow(_mWindow.native);
		SDL_QuitSubSystem(SDL_INIT_VIDEO);
		_mWindow.native = nullptr;
	}

	if (OverlayManager::GetInstance() != nullptr)
		OverlayManager::Release();

	delete _root;
	_root = nullptr;
}

void LocoMotor::Graphics::GraphicsManager::onWindowChanged(int w, int h) {
}

Ogre::SceneNode* GraphicsManager::createNode(std::string name) {
	if(name == "Root") {
		std::cerr << "A node with the name " << name << " is already created\n";
		return nullptr;
	}
	if(_sceneNodes.count(name) > 0) {
		return _sceneNodes[name];
	}
	Ogre::SceneNode* node = _nodeRoot->createChildSceneNode(name);
	_sceneNodes.insert({ name,node });

	return node;
}

Ogre::SceneNode* GraphicsManager::getNode(std::string name) {
	if (_sceneNodes.count(name) == 0) {
		std::cerr << "No node with the name " << name << " found\n";
		return nullptr;
	}
	if (name == "Root") {
		return _nodeRoot;
	}

	return _sceneNodes.at(name);
}

void GraphicsManager::destroyNode(std::string name) {
	if (_sceneNodes.count(name) == 0 || name == "Root") {
		std::cerr << "No node with the name " << name << " found\n";
	}
	else {
		_nodeRoot->removeAndDestroyChild(_sceneNodes[name]);
		_sceneNodes.erase(name);
	}
}

Ogre::SceneManager* LocoMotor::Graphics::GraphicsManager::getOgreSceneManager() {
	if (_activeScene == nullptr) {
		std::cerr << "No active scene\n";
		return nullptr;
	}
	return _activeScene;
}

MOTOR_API int LocoMotor::Graphics::GraphicsManager::ShowPopUpWindow(int type, std::string msg) {
	const SDL_MessageBoxButtonData buttons[] = {
		{0, 1, "Close Game" },
		{0, 0, "Ok" },

	};
	const SDL_MessageBoxButtonData buttons2[] = {
		{0, 1, "Close Game" },

	};
	const SDL_MessageBoxColorScheme colorScheme = { {0, 29, 112} };


	SDL_MessageBoxData messageBoxData;
	if (type == 0) {
		messageBoxData = {
			SDL_MESSAGEBOX_INFORMATION,
			NULL,
			"Info",
			msg.c_str(),
			SDL_arraysize(buttons),
			buttons,
			&colorScheme
		};
	}
	else if (type == 1) {
		messageBoxData = {
			SDL_MESSAGEBOX_WARNING,
			NULL,
			"Warning",
			msg.c_str(),
			SDL_arraysize(buttons),
			buttons,
			&colorScheme
		};
	}
	else {
		messageBoxData = {
			SDL_MESSAGEBOX_ERROR,
			NULL,
			"Error",
			msg.c_str(),
			SDL_arraysize(buttons2),
			buttons2,
			&colorScheme
		};
	}
	int butId = -1;
	SDL_ShowMessageBox(&messageBoxData, &butId);

	return butId;
}

void LocoMotor::Graphics::GraphicsInitData::readFromJson(const Json::JSONObject& json)
{
	Json::JSONValue* vsyncValue = json.at("Vsync");
	if (vsyncValue != nullptr) {
		if (vsyncValue->IsBool()) {
			this->_vSync = vsyncValue->AsBool() ? 1 : 0;
		}
		if (vsyncValue->IsNumber()) {
			this->_vSync = (int)vsyncValue->AsNumber();
		}
	}

	Json::JSONValue* fullscreenValue = json.at("Fullscreen");
	if (fullscreenValue != nullptr) {
		if (fullscreenValue->IsBool()) {
			this->_fullscreen = fullscreenValue->AsBool() ? 1 : 0;
		}
		if (fullscreenValue->IsNumber()) {
			this->_fullscreen = (int)fullscreenValue->AsNumber();
		}
	}

	Json::JSONValue* widthValue = json.at("Resolution_width");
	if (widthValue != nullptr) {
		if (widthValue->IsNumber()) {
			this->_resWidth = (int) widthValue->AsNumber();
		}
	}

	Json::JSONValue* heightValue = json.at("Resolution_height");
	if (heightValue != nullptr) {
		if (heightValue->IsNumber()) {
			this->_resHeight = (int) heightValue->AsNumber();
		}
	}
}
