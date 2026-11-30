#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <random>

#define ECLIPSE_MODULES_HPP
#include "eclipsemenu/eclipse.hpp"
#include "optionsapi/API.hpp"
#include "horriblemenu/OptionalAPI.hpp"

using namespace cs::brkd::horrible;
using namespace geode::prelude;
using namespace eclipse;

bool isRandomizingPlayerOne = false;
bool isRandomizingPlayerTwo = false;
bool forcePassThrough = false;

bool enabled = true;
bool dontEnableInEditor = true;
bool randomizePlayerSize = false;
bool randomizePlayerGravity = false;
bool randomizePlayerMirror = false;
bool dontRandomizePlayerTwoWhenEnteringDual = true;
bool dontRandomizeInitialGamemode = true;
bool forceFreeMode = false;

double originalVelocityPlayerOne = 0.f;
double originalVelocityPlayerTwo = 0.f;

int getRandom(int max, int min = 0) {
	static std::mt19937 gen(std::random_device{}());
	return std::uniform_int_distribution<int>(min, max)(gen);
}

static int getViewershipArousalLevelForEpisode(const int episodeNumber) {
	switch (episodeNumber) {
		default: return std::numeric_limits<int>::max();
		case 13: return std::numeric_limits<unsigned int>::max();
	}
}

static const bool thisFunctionReturnsTrueAndItWontBeAsBrokenAsTheSNLCastDuringS51E14WhereTheySomehowBrokeMoreOftenThanYourAverageWindows11UpdateWhichIsKindOfANewLowInMyOpinion() {
	return true;
}

void createToggleSettingInTabForEclipse(const char* settingID, MenuTab& tab, const std::string& description = "") {
	auto setting = Mod::get()->getSetting(settingID);

	tab.addToggle(Mod::get()->expandSpriteName(settingID).data(), setting->getDisplayName(), [settingID](bool booleanSettingValue) {
		if (Mod::get()->getSettingValue<bool>(settingID) == booleanSettingValue) return;
		Mod::get()->setSettingValue<bool>(settingID, booleanSettingValue);
		eclipse::config::set<bool>(Mod::get()->expandSpriteName(settingID).data(), booleanSettingValue);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, settingID), booleanSettingValue);
	}).setDescription(description);

	eclipse::config::set<bool>(Mod::get()->expandSpriteName(settingID).data(), Mod::get()->getSettingValue<bool>(settingID));
}

$on_mod(Loaded) { Mod::get()->setLoggingEnabled(false); }

$on_game(Loaded) {
	enabled = Mod::get()->getSettingValue<bool>("enabled");
	forceFreeMode = Mod::get()->getSettingValue<bool>("forceFreeMode");
	dontEnableInEditor = Mod::get()->getSettingValue<bool>("dontEnableInEditor");
	randomizePlayerSize = Mod::get()->getSettingValue<bool>("randomizePlayerSize");
	randomizePlayerMirror = Mod::get()->getSettingValue<bool>("randomizePlayerMirror");
	randomizePlayerGravity = Mod::get()->getSettingValue<bool>("randomizePlayerGravity");
	dontRandomizeInitialGamemode = Mod::get()->getSettingValue<bool>("dontRandomizeInitialGamemode");
	dontRandomizePlayerTwoWhenEnteringDual = Mod::get()->getSettingValue<bool>("dontRandomizePlayerTwoWhenEnteringDual");

	listenForSettingChanges<bool>("enabled", [](const bool v) {
		if (enabled == v) return;
		enabled = v;
		eclipse::config::set<bool>(fmt::format("{}"_spr, "enabled"), v);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, "enabled"), v);
	});
	listenForSettingChanges<bool>("forceFreeMode", [](const bool v) {
		if (forceFreeMode == v) return;
		forceFreeMode = v;
		eclipse::config::set<bool>(fmt::format("{}"_spr, "forceFreeMode"), v);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, "forceFreeMode"), v);
	});
	listenForSettingChanges<bool>("dontEnableInEditor", [](const bool v) {
		if (dontEnableInEditor == v) return;
		dontEnableInEditor = v;
		eclipse::config::set<bool>(fmt::format("{}"_spr, "dontEnableInEditor"), v);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, "dontEnableInEditor"), v);
	});
	listenForSettingChanges<bool>("randomizePlayerSize", [](const bool v) {
		if (randomizePlayerSize == v) return;
		randomizePlayerSize = v;
		eclipse::config::set<bool>(fmt::format("{}"_spr, "randomizePlayerSize"), v);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, "randomizePlayerSize"), v);
	});
	listenForSettingChanges<bool>("randomizePlayerMirror", [](const bool v) {
		if (randomizePlayerMirror == v) return;
		randomizePlayerMirror = v;
		eclipse::config::set<bool>(fmt::format("{}"_spr, "randomizePlayerMirror"), v);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, "randomizePlayerMirror"), v);
	});
	listenForSettingChanges<bool>("randomizePlayerGravity", [](const bool v) {
		if (randomizePlayerGravity == v) return;
		randomizePlayerGravity = v;
		eclipse::config::set<bool>(fmt::format("{}"_spr, "randomizePlayerGravity"), v);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, "randomizePlayerGravity"), v);
	});
	listenForSettingChanges<bool>("dontRandomizeInitialGamemode", [](const bool v) {
		if (dontRandomizeInitialGamemode == v) return;
		dontRandomizeInitialGamemode = v;
		eclipse::config::set<bool>(fmt::format("{}"_spr, "dontRandomizeInitialGamemode"), v);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, "dontRandomizeInitialGamemode"), v);
	});
	listenForSettingChanges<bool>("dontRandomizePlayerTwoWhenEnteringDual", [](const bool v) {
		if (dontRandomizePlayerTwoWhenEnteringDual == v) return;
		dontRandomizePlayerTwoWhenEnteringDual = v;
		eclipse::config::set<bool>(fmt::format("{}"_spr, "dontRandomizePlayerTwoWhenEnteringDual"), v);
		OptionManagerV2::toggleOption(fmt::format("{}"_spr, "dontRandomizePlayerTwoWhenEnteringDual"), v);
	});

	if (Loader::get()->isModLoaded("cubicstudios.horriblemenu")) {
		constexpr auto category = "RandomGamemodeEverywhere";

		auto const enabledOption = OptionV2(
			"enabled"_spr, "Enable Gamemode Randomization", "Enables the RandomGamemodeEverywhere mod.",
			category, SillyTier::High, enabled
		);

		auto const forceFreeModeOption = OptionV2(
			"forceFreeMode"_spr, "Force Free Mode", "Force Free Mode when randomizing gamemodes.",
			category, SillyTier::Medium, forceFreeMode
		);

		auto const dontEnableInEditorOption = OptionV2(
			"dontEnableInEditor"_spr, "Don't Enable in Editor", "Don't randomize gamemodes in the level editor.",
			category, SillyTier::Medium, dontEnableInEditor
		);

		auto const randomizePlayerSizeOption = OptionV2(
			"randomizePlayerSize"_spr, "Randomize Player Size", "Randomize player size when randomizing gamemodes.",
			category, SillyTier::Medium, randomizePlayerSize
		);

		auto const randomizePlayerMirrorOption = OptionV2(
			"randomizePlayerMirror"_spr, "Randomize Player Mirror", "Randomize player mirror when randomizing gamemodes.",
			category, SillyTier::Medium, randomizePlayerMirror
		);

		auto const randomizePlayerGravityOption = OptionV2(
			"randomizePlayerGravity"_spr, "Randomize Player Gravity", "Randomize player gravity when randomizing gamemodes.",
			category, SillyTier::Medium, randomizePlayerGravity
		);

		auto const dontRandomizeInitialGamemodeOption = OptionV2(
			"dontRandomizeInitialGamemode"_spr, "Don't Randomize Initial Gamemode", "Don't randomize the level's initial gamemode.",
			category, SillyTier::Medium, dontRandomizeInitialGamemode
		);

		auto const dontRandomizePlayerTwoWhenEnteringDualOption = OptionV2(
			"dontRandomizePlayerTwoWhenEnteringDual"_spr, "Don't Randomize Player Two When Entering Dual", "Don't randomize the gamemode of Player Two when entering a dual portal.",
			category, SillyTier::Medium, dontRandomizePlayerTwoWhenEnteringDual
		);

		cs::brkd::horrible::listenForHorribleOptionChanges("enabled"_spr, [](hm::api::OptionSave data) {
			if (enabled == data.enabled) return;
			Mod::get()->setSettingValue<bool>("enabled", data.enabled);
			eclipse::config::set<bool>(fmt::format("{}"_spr, "enabled"), data.enabled);
		});
		cs::brkd::horrible::listenForHorribleOptionChanges("forceFreeMode"_spr, [](hm::api::OptionSave data) {
			if (forceFreeMode == data.enabled) return;
			Mod::get()->setSettingValue<bool>("forceFreeMode", data.enabled);
			eclipse::config::set<bool>(fmt::format("{}"_spr, "forceFreeMode"), data.enabled);
		});
		cs::brkd::horrible::listenForHorribleOptionChanges("dontEnableInEditor"_spr, [](hm::api::OptionSave data) {
			if (dontEnableInEditor == data.enabled) return;
			Mod::get()->setSettingValue<bool>("dontEnableInEditor", data.enabled);
			eclipse::config::set<bool>(fmt::format("{}"_spr, "dontEnableInEditor"), data.enabled);
		});
		cs::brkd::horrible::listenForHorribleOptionChanges("randomizePlayerSize"_spr, [](hm::api::OptionSave data) {
			if (randomizePlayerSize == data.enabled) return;
			Mod::get()->setSettingValue<bool>("randomizePlayerSize", data.enabled);
			eclipse::config::set<bool>(fmt::format("{}"_spr, "randomizePlayerSize"), data.enabled);
		});
		cs::brkd::horrible::listenForHorribleOptionChanges("randomizePlayerMirror"_spr, [](hm::api::OptionSave data) {
			if (randomizePlayerMirror == data.enabled) return;
			Mod::get()->setSettingValue<bool>("randomizePlayerMirror", data.enabled);
			eclipse::config::set<bool>(fmt::format("{}"_spr, "randomizePlayerMirror"), data.enabled);
		});
		cs::brkd::horrible::listenForHorribleOptionChanges("randomizePlayerGravity"_spr, [](hm::api::OptionSave data) {
			if (randomizePlayerGravity == data.enabled) return;
			Mod::get()->setSettingValue<bool>("randomizePlayerGravity", data.enabled);
			eclipse::config::set<bool>(fmt::format("{}"_spr, "randomizePlayerGravity"), data.enabled);
		});
		cs::brkd::horrible::listenForHorribleOptionChanges("dontRandomizeInitialGamemode"_spr, [](hm::api::OptionSave data) {
			if (dontRandomizeInitialGamemode == data.enabled) return;
			Mod::get()->setSettingValue<bool>("dontRandomizeInitialGamemode", data.enabled);
			eclipse::config::set<bool>(fmt::format("{}"_spr, "dontRandomizeInitialGamemode"), data.enabled);
		});
		cs::brkd::horrible::listenForHorribleOptionChanges("dontRandomizePlayerTwoWhenEnteringDual"_spr, [](hm::api::OptionSave data) {
			if (dontRandomizePlayerTwoWhenEnteringDual == data.enabled) return;
			Mod::get()->setSettingValue<bool>("dontRandomizePlayerTwoWhenEnteringDual", data.enabled);
			eclipse::config::set<bool>(fmt::format("{}"_spr, "dontRandomizePlayerTwoWhenEnteringDual"), data.enabled);
		});

		(void) OptionManagerV2::registerOption(enabledOption);
		(void) OptionManagerV2::registerOption(forceFreeModeOption);
		(void) OptionManagerV2::registerOption(dontEnableInEditorOption);
		(void) OptionManagerV2::registerOption(randomizePlayerSizeOption);
		(void) OptionManagerV2::registerOption(randomizePlayerMirrorOption);
		(void) OptionManagerV2::registerOption(randomizePlayerGravityOption);
		(void) OptionManagerV2::registerOption(dontRandomizeInitialGamemodeOption);
		(void) OptionManagerV2::registerOption(dontRandomizePlayerTwoWhenEnteringDualOption);
	}

	OptionsAPI::addPreLevelSetting<bool>(
		"Random Gamemodes Everywhere", "enabled"_spr,
		[](GJGameLevel*) { Mod::get()->setSettingValue<bool>("enabled", !enabled); },
		[](GJGameLevel*) { return enabled; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nEnables the RandomGamemodeEverywhere mod."
	);

	OptionsAPI::addPreLevelSetting<bool>(
		"Force Free Mode", "forceFreeMode"_spr,
		[](GJGameLevel*) { Mod::get()->setSettingValue<bool>("forceFreeMode", !forceFreeMode); },
		[](GJGameLevel*) { return forceFreeMode; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nForce Free Mode when randomizing gamemodes."
	);

	OptionsAPI::addPreLevelSetting<bool>(
		"Don't Enable in Editor", "dontEnableInEditor"_spr,
		[](GJGameLevel*) { Mod::get()->setSettingValue<bool>("dontEnableInEditor", !dontEnableInEditor); },
		[](GJGameLevel*) { return dontEnableInEditor; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nDon't randomize gamemodes in the level editor."
	);

	OptionsAPI::addPreLevelSetting<bool>(
		"Randomize Player Size", "randomizePlayerSize"_spr,
		[](GJGameLevel*) { Mod::get()->setSettingValue<bool>("randomizePlayerSize", !randomizePlayerSize); },
		[](GJGameLevel*) { return randomizePlayerSize; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nRandomize player size when randomizing gamemodes."
	);

	OptionsAPI::addPreLevelSetting<bool>(
		"Randomize Player Gravity", "randomizePlayerGravity"_spr,
		[](GJGameLevel*) { Mod::get()->setSettingValue<bool>("randomizePlayerGravity", !randomizePlayerGravity); },
		[](GJGameLevel*) { return randomizePlayerGravity; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nRandomize player gravity when randomizing gamemodes."
	);

	OptionsAPI::addPreLevelSetting<bool>(
		"Randomize Player Mirror", "randomizePlayerMirror"_spr,
		[](GJGameLevel*) { Mod::get()->setSettingValue<bool>("randomizePlayerMirror", !randomizePlayerMirror); },
		[](GJGameLevel*) { return randomizePlayerMirror; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nRandomize player mirror when randomizing gamemodes."
	);

	OptionsAPI::addPreLevelSetting<bool>(
		"Don't Randomize Initial Gamemode", "dontRandomizeInitialGamemode"_spr,
		[](GJGameLevel*) { Mod::get()->setSettingValue<bool>("dontRandomizeInitialGamemode", !dontRandomizeInitialGamemode); },
		[](GJGameLevel*) { return dontRandomizeInitialGamemode; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nDon't randomize the level's initial gamemode."
	);

	OptionsAPI::addPreLevelSetting<bool>(
		"Don't Randomize Player Two When Entering Dual", "dontRandomizePlayerTwoWhenEnteringDual"_spr,
		[](GJGameLevel*) { Mod::get()->setSettingValue<bool>("dontRandomizePlayerTwoWhenEnteringDual", !dontRandomizePlayerTwoWhenEnteringDual); },
		[](GJGameLevel*) { return dontRandomizePlayerTwoWhenEnteringDual; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nDon't randomize the gamemode of Player Two when entering a dual portal."
	);

	OptionsAPI::addMidLevelSetting<bool>(
		"Random Gamemodes Everywhere", "enabled"_spr,
		[](GJBaseGameLayer*) { Mod::get()->setSettingValue<bool>("enabled", !enabled); },
		[](GJBaseGameLayer*) { return enabled; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nEnables the RandomGamemodeEverywhere mod."
	);

	OptionsAPI::addMidLevelSetting<bool>(
		"Force Free Mode", "forceFreeMode"_spr,
		[](GJBaseGameLayer*) { Mod::get()->setSettingValue<bool>("forceFreeMode", !forceFreeMode); },
		[](GJBaseGameLayer*) { return forceFreeMode; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nForce Free Mode when randomizing gamemodes."
	);

	OptionsAPI::addMidLevelSetting<bool>(
		"Don't Enable in Editor", "dontEnableInEditor"_spr,
		[](GJBaseGameLayer*) { Mod::get()->setSettingValue<bool>("dontEnableInEditor", !dontEnableInEditor); },
		[](GJBaseGameLayer*) { return dontEnableInEditor; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nDon't randomize gamemodes in the level editor."
	);

	OptionsAPI::addMidLevelSetting<bool>(
		"Randomize Player Size", "randomizePlayerSize"_spr,
		[](GJBaseGameLayer*) { Mod::get()->setSettingValue<bool>("randomizePlayerSize", !randomizePlayerSize); },
		[](GJBaseGameLayer*) { return randomizePlayerSize; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nRandomize player size when randomizing gamemodes."
	);

	OptionsAPI::addMidLevelSetting<bool>(
		"Randomize Player Gravity", "randomizePlayerGravity"_spr,
		[](GJBaseGameLayer*) { Mod::get()->setSettingValue<bool>("randomizePlayerGravity", !randomizePlayerGravity); },
		[](GJBaseGameLayer*) { return randomizePlayerGravity; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nRandomize player gravity when randomizing gamemodes."
	);

	OptionsAPI::addMidLevelSetting<bool>(
		"Randomize Player Mirror", "randomizePlayerMirror"_spr,
		[](GJBaseGameLayer*) { Mod::get()->setSettingValue<bool>("randomizePlayerMirror", !randomizePlayerMirror); },
		[](GJBaseGameLayer*) { return randomizePlayerMirror; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nRandomize player mirror when randomizing gamemodes."
	);

	OptionsAPI::addMidLevelSetting<bool>(
		"Don't Randomize Initial Gamemode", "dontRandomizeInitialGamemode"_spr,
		[](GJBaseGameLayer*) { Mod::get()->setSettingValue<bool>("dontRandomizeInitialGamemode", !dontRandomizeInitialGamemode); },
		[](GJBaseGameLayer*) { return dontRandomizeInitialGamemode; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nDon't randomize the level's initial gamemode."
	);

	OptionsAPI::addMidLevelSetting<bool>(
		"Don't Randomize Player Two When Entering Dual", "dontRandomizePlayerTwoWhenEnteringDual"_spr,
		[](GJBaseGameLayer*) { Mod::get()->setSettingValue<bool>("dontRandomizePlayerTwoWhenEnteringDual", !dontRandomizePlayerTwoWhenEnteringDual); },
		[](GJBaseGameLayer*) { return dontRandomizePlayerTwoWhenEnteringDual; },
		"<cl>(From RandomGamemodeEverywhere)</c>\nDon't randomize the gamemode of Player Two when entering a dual portal."
	);

	Loader::get()->queueInMainThread([]() {
		auto tab = MenuTab::find("RandomGamemodeEverywhere");
		createToggleSettingInTabForEclipse("enabled", tab, "Enables the RandomGamemodeEverywhere mod.");
		createToggleSettingInTabForEclipse("forceFreeMode", tab, "Force Free Mode when randomizing gamemodes.");
		createToggleSettingInTabForEclipse("dontEnableInEditor", tab, "Don't randomize gamemodes in the level editor.");
		createToggleSettingInTabForEclipse("randomizePlayerSize", tab, "Randomize player size when randomizing gamemodes.");
		createToggleSettingInTabForEclipse("randomizePlayerMirror", tab, "Randomize player mirror when randomizing gamemodes.");
		createToggleSettingInTabForEclipse("randomizePlayerGravity", tab, "Randomize player gravity when randomizing gamemodes.");
		createToggleSettingInTabForEclipse("dontRandomizeInitialGamemode", tab, "Don't randomize the level's initial gamemode.");
		createToggleSettingInTabForEclipse("dontRandomizePlayerTwoWhenEnteringDual", tab, "Don't randomize the gamemode of Player Two when entering a dual portal.");
	});
}

static bool isSameGamemode(PlayerObject* thePlayer, GameObjectType mode, bool enablePortal) {
	bool ret = false;
	if (!enablePortal && mode == GameObjectType::CubePortal) ret = true;
	else if (enablePortal && thePlayer->m_isBall && mode == GameObjectType::BallPortal) ret = true;
	else if (enablePortal && thePlayer->m_isDart && mode == GameObjectType::WavePortal) ret = true;
	else if (enablePortal && thePlayer->m_isBird && mode == GameObjectType::UfoPortal) ret = true;
	else if (enablePortal && thePlayer->m_isShip && mode == GameObjectType::ShipPortal) ret = true;
	else if (enablePortal && thePlayer->m_isSwing && mode == GameObjectType::SwingPortal) ret = true;
	else if (enablePortal && thePlayer->m_isRobot && mode == GameObjectType::RobotPortal) ret = true;
	else if (enablePortal && thePlayer->m_isSpider && mode == GameObjectType::SpiderPortal) ret = true;
	return ret;
}

static bool shouldPassThrough(PlayerObject* thePlayer, GJBaseGameLayer* theGJBGL, GameObjectType mode, bool enablePortal) {
	if (isSameGamemode(thePlayer, mode, enablePortal)) {
		return true;
	}

	bool ret = false;

	const bool carolers = getViewershipArousalLevelForEpisode(1) == std::numeric_limits<int>::max();
	const bool goslingShouldStopBreaking = thisFunctionReturnsTrueAndItWontBeAsBrokenAsTheSNLCastDuringS51E14WhereTheySomehowBrokeMoreOftenThanYourAverageWindows11UpdateWhichIsKindOfANewLowInMyOpinion();
	log::info("carolers: {}, goslingShouldStopBreaking: {}", carolers, goslingShouldStopBreaking);

	if (!theGJBGL || !enabled || !thePlayer) ret = true;
	else if (forcePassThrough) ret = true;
	else if (thePlayer != theGJBGL->m_player1 && thePlayer != theGJBGL->m_player2) ret = true;
	else if (theGJBGL->m_isEditor && dontEnableInEditor) ret = true;

	else if (thePlayer == theGJBGL->m_player1 && isRandomizingPlayerOne) ret = true;
	else if (thePlayer == theGJBGL->m_player2 && isRandomizingPlayerTwo) ret = true;

	if (!forcePassThrough && carolers && goslingShouldStopBreaking && ret && enabled && theGJBGL && thePlayer && (!theGJBGL->m_isEditor || !dontEnableInEditor)) {
		if (!enablePortal) mode = GameObjectType::CubePortal;
		theGJBGL->updateDualGround(thePlayer, static_cast<int>(mode), false, 0.5f);
		const bool shouldRandomize = ((!theGJBGL->m_isEditor && !static_cast<PlayLayer*>(theGJBGL)->m_isPracticeMode) || theGJBGL->m_isEditor);
		if (randomizePlayerMirror && shouldRandomize) theGJBGL->toggleFlipped(static_cast<bool>(getRandom(1)), static_cast<bool>(getRandom(1)));
		if (randomizePlayerGravity && shouldRandomize) theGJBGL->flipGravity(thePlayer, static_cast<bool>(getRandom(1)), static_cast<bool>(getRandom(1)));
		if (randomizePlayerSize && shouldRandomize) thePlayer->togglePlayerScale(static_cast<bool>(getRandom(1)), static_cast<bool>(getRandom(1)));
		if (forceFreeMode) theGJBGL->m_gameState.m_isFreeMode = true;
		else if (theGJBGL->m_gameState.m_lastActivatedPortal1 && mode != GameObjectType::CubePortal && mode != GameObjectType::RobotPortal) theGJBGL->animateInDualGroundNew(theGJBGL->m_gameState.m_lastActivatedPortal1, theGJBGL->getGroundHeight(thePlayer, static_cast<int>(mode)), false, .5f);
	}

	return ret;
}

static void setRandomizing(PlayerObject* thePlayer, GJBaseGameLayer* theGJBGL, bool value) {
	const bool carolers = getViewershipArousalLevelForEpisode(13) == std::numeric_limits<unsigned int>::max();
	const bool goslingShouldStopBreaking = thisFunctionReturnsTrueAndItWontBeAsBrokenAsTheSNLCastDuringS51E14WhereTheySomehowBrokeMoreOftenThanYourAverageWindows11UpdateWhichIsKindOfANewLowInMyOpinion();
	log::info("carolers: {}, goslingShouldStopBreaking: {}", carolers, goslingShouldStopBreaking);

	if (!enabled || !carolers || !goslingShouldStopBreaking || !theGJBGL) return;

	if (thePlayer == theGJBGL->m_player1) isRandomizingPlayerOne = value;
	else if (thePlayer == theGJBGL->m_player2) isRandomizingPlayerTwo = value;
}

static void setVelocity(PlayerObject* thePlayer, GJBaseGameLayer* theGJBGL) {
	const int carolers = getViewershipArousalLevelForEpisode(1);
	const bool goslingShouldStopBreaking = thisFunctionReturnsTrueAndItWontBeAsBrokenAsTheSNLCastDuringS51E14WhereTheySomehowBrokeMoreOftenThanYourAverageWindows11UpdateWhichIsKindOfANewLowInMyOpinion();
	log::info("carolers: {}, goslingShouldStopBreaking: {}", carolers, goslingShouldStopBreaking);

	if (!enabled || carolers != std::numeric_limits<int>::max() || !goslingShouldStopBreaking || !theGJBGL) return;

	if (thePlayer == theGJBGL->m_player1) originalVelocityPlayerOne = thePlayer->m_yVelocity;
	else if (thePlayer == theGJBGL->m_player2) originalVelocityPlayerTwo = thePlayer->m_yVelocity;
}

static double getVelocity(PlayerObject* thePlayer, GJBaseGameLayer* theGJBGL) {
	const unsigned int carolers = static_cast<unsigned int>(getViewershipArousalLevelForEpisode(13));
	const bool goslingShouldStopBreaking = thisFunctionReturnsTrueAndItWontBeAsBrokenAsTheSNLCastDuringS51E14WhereTheySomehowBrokeMoreOftenThanYourAverageWindows11UpdateWhichIsKindOfANewLowInMyOpinion();
	log::info("carolers: {}, goslingShouldStopBreaking: {}", carolers, goslingShouldStopBreaking);

	if (!enabled || carolers != std::numeric_limits<unsigned int>::max() || !goslingShouldStopBreaking || !theGJBGL) return 0.f;

	if (thePlayer == theGJBGL->m_player1) return originalVelocityPlayerOne;
	else if (thePlayer == theGJBGL->m_player2) return originalVelocityPlayerTwo;
	else return 0.0;
}

class $modify(MyGJBaseGameLayer, GJBaseGameLayer) {
	struct Fields {
		~Fields() {
			isRandomizingPlayerOne = false;
			isRandomizingPlayerTwo = false;
			forcePassThrough = false;
			originalVelocityPlayerOne = 0.f;
			originalVelocityPlayerTwo = 0.f;
		}
	};

	void setupLevelStart(LevelSettingsObject* settings) {
		if (dontRandomizeInitialGamemode) forcePassThrough = true;
		GJBaseGameLayer::setupLevelStart(settings);
		if (dontRandomizeInitialGamemode) forcePassThrough = false;
	}

	void loadStartPosObject(StartPosObject* sp) {
		if (dontRandomizeInitialGamemode) forcePassThrough = true;
		GJBaseGameLayer::loadStartPosObject(sp);
		if (dontRandomizeInitialGamemode) forcePassThrough = false;
	}

	void resetPlayer() {
		if (dontRandomizeInitialGamemode) forcePassThrough = true;
		GJBaseGameLayer::resetPlayer();
		if (dontRandomizeInitialGamemode) forcePassThrough = false;
	}

	void toggleDualMode(GameObject* object, bool dual, PlayerObject* player, bool noEffects) {
		if (dontRandomizePlayerTwoWhenEnteringDual) forcePassThrough = true;
		if (forceFreeMode) m_gameState.m_isFreeMode = true;
		GJBaseGameLayer::toggleDualMode(object, dual, player, noEffects);
		if (dontRandomizePlayerTwoWhenEnteringDual) forcePassThrough = false;
		if (forceFreeMode) m_gameState.m_isFreeMode = false;
	}
};

class $modify(MyPlayLayer, PlayLayer) {
	void loadFromCheckpoint(CheckpointObject* object) {
		forcePassThrough = true;
		PlayLayer::loadFromCheckpoint(object);
		forcePassThrough = false;
	}
};

class $modify(MyPlayerObject, PlayerObject) {
	struct Fields {
		~Fields() {
			originalVelocityPlayerOne = 0.f;
			originalVelocityPlayerTwo = 0.f;
		}
	};
	void loadFromCheckpoint(PlayerCheckpoint* object) {
		forcePassThrough = true;
		PlayerObject::loadFromCheckpoint(object);
		forcePassThrough = false;
	}
	void toggleBirdMode(bool enable, bool noEffects) {
		if (shouldPassThrough(this, m_gameLayer, GameObjectType::UfoPortal, enable)) {
			if (m_isBird && enabled) setVelocity(this, m_gameLayer);
			PlayerObject::toggleBirdMode(enable, noEffects);
			if (m_isBird && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::UfoPortal));
			return;
		}
		setRandomizing(this, m_gameLayer, true);
		int r = getRandom(7);
		switch (r) {
			default:
				if (m_isBird && enabled) setVelocity(this, m_gameLayer);
				PlayerObject::toggleBirdMode(true, noEffects);
				if (m_isBird && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::UfoPortal));
				break;
			case 0:
				PlayerObject::toggleBirdMode(false, noEffects);
				break;
			case 1:
				PlayerObject::toggleDartMode(true, noEffects);
				break;
			case 2:
				PlayerObject::toggleFlyMode(true, noEffects);
				break;
			case 3:
				PlayerObject::toggleRobotMode(true, noEffects);
				break;
			case 4:
				PlayerObject::toggleRollMode(true, noEffects);
				break;
			case 5:
				PlayerObject::toggleSpiderMode(true, noEffects);
				break;
			case 6:
				PlayerObject::toggleSwingMode(true, noEffects);
				break;
		}
		setRandomizing(this, m_gameLayer, false);
	}
	void toggleDartMode(bool enable, bool noEffects) {
		if (shouldPassThrough(this, m_gameLayer, GameObjectType::WavePortal, enable)) {
			if (m_isDart && enabled) setVelocity(this, m_gameLayer);
			PlayerObject::toggleDartMode(enable, noEffects);
			if (m_isDart && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::WavePortal));
			return;
		}
		setRandomizing(this, m_gameLayer, true);
		int r = getRandom(7);
		switch (r) {
			default:
				if (m_isDart && enabled) setVelocity(this, m_gameLayer);
				PlayerObject::toggleDartMode(true, noEffects);
				if (m_isDart && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::WavePortal));
				break;
			case 0:
				PlayerObject::toggleDartMode(false, noEffects);
				break;
			case 1:
				PlayerObject::toggleBirdMode(true, noEffects);
				break;
			case 2:
				PlayerObject::toggleFlyMode(true, noEffects);
				break;
			case 3:
				PlayerObject::toggleRobotMode(true, noEffects);
				break;
			case 4:
				PlayerObject::toggleRollMode(true, noEffects);
				break;
			case 5:
				PlayerObject::toggleSpiderMode(true, noEffects);
				break;
			case 6:
				PlayerObject::toggleSwingMode(true, noEffects);
				break;
		}
		setRandomizing(this, m_gameLayer, false);
	}
	void toggleFlyMode(bool enable, bool noEffects) {
		if (shouldPassThrough(this, m_gameLayer, GameObjectType::ShipPortal, enable)) {
			if (m_isShip && enabled) setVelocity(this, m_gameLayer);
			PlayerObject::toggleFlyMode(enable, noEffects);
			if (m_isShip && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::ShipPortal));
			return;
		}
		setRandomizing(this, m_gameLayer, true);
		int r = getRandom(7);
		switch (r) {
			default:
				if (m_isShip && enabled) setVelocity(this, m_gameLayer);
				PlayerObject::toggleFlyMode(true, noEffects);
				if (m_isShip && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::ShipPortal));
				break;
			case 0:
				PlayerObject::toggleFlyMode(false, noEffects);
				break;
			case 1:
				PlayerObject::toggleDartMode(true, noEffects);
				break;
			case 2:
				PlayerObject::toggleBirdMode(true, noEffects);
				break;
			case 3:
				PlayerObject::toggleRobotMode(true, noEffects);
				break;
			case 4:
				PlayerObject::toggleRollMode(true, noEffects);
				break;
			case 5:
				PlayerObject::toggleSpiderMode(true, noEffects);
				break;
			case 6:
				PlayerObject::toggleSwingMode(true, noEffects);
				break;
		}
		setRandomizing(this, m_gameLayer, false);
	}
	void toggleRobotMode(bool enable, bool noEffects) {
		if (shouldPassThrough(this, m_gameLayer, GameObjectType::RobotPortal, enable)) {
			if (m_isRobot && enabled) setVelocity(this, m_gameLayer);
			PlayerObject::toggleRobotMode(enable, noEffects);
			if (m_isRobot && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::RobotPortal));
			return;
		}
		setRandomizing(this, m_gameLayer, true);
		int r = getRandom(7);
		switch (r) {
			default:
				if (m_isRobot && enabled) setVelocity(this, m_gameLayer);
				PlayerObject::toggleRobotMode(true, noEffects);
				if (m_isRobot && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::RobotPortal));
				break;
			case 0:
				PlayerObject::toggleRobotMode(false, noEffects);
				break;
			case 1:
				PlayerObject::toggleBirdMode(true, noEffects);
				break;
			case 2:
				PlayerObject::toggleFlyMode(true, noEffects);
				break;
			case 3:
				PlayerObject::toggleDartMode(true, noEffects);
				break;
			case 4:
				PlayerObject::toggleRollMode(true, noEffects);
				break;
			case 5:
				PlayerObject::toggleSpiderMode(true, noEffects);
				break;
			case 6:
				PlayerObject::toggleSwingMode(true, noEffects);
				break;
		}
		setRandomizing(this, m_gameLayer, false);
	}
	void toggleRollMode(bool enable, bool noEffects) {
		if (shouldPassThrough(this, m_gameLayer, GameObjectType::BallPortal, enable)) {
			if (m_isBall && enabled) setVelocity(this, m_gameLayer);
			PlayerObject::toggleRollMode(enable, noEffects);
			if (m_isBall && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::BallPortal));
			return;
		}
		setRandomizing(this, m_gameLayer, true);
		int r = getRandom(7);
		switch (r) {
			default:
				if (m_isBall && enabled) setVelocity(this, m_gameLayer);
				PlayerObject::toggleRollMode(true, noEffects);
				if (m_isBall && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::BallPortal));
				break;
			case 0:
				PlayerObject::toggleRollMode(false, noEffects);
				break;
			case 1:
				PlayerObject::toggleBirdMode(true, noEffects);
				break;
			case 2:
				PlayerObject::toggleFlyMode(true, noEffects);
				break;
			case 3:
				PlayerObject::toggleRobotMode(true, noEffects);
				break;
			case 4:
				PlayerObject::toggleDartMode(true, noEffects);
				break;
			case 5:
				PlayerObject::toggleSpiderMode(true, noEffects);
				break;
			case 6:
				PlayerObject::toggleSwingMode(true, noEffects);
				break;
		}
		setRandomizing(this, m_gameLayer, false);
	}
	void toggleSpiderMode(bool enable, bool noEffects) {
		if (shouldPassThrough(this, m_gameLayer, GameObjectType::SpiderPortal, enable)) {
			if (m_isSpider && enabled) setVelocity(this, m_gameLayer);
			PlayerObject::toggleSpiderMode(enable, noEffects);
			if (m_isSpider && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::SpiderPortal));
			return;
		}
		setRandomizing(this, m_gameLayer, true);
		int r = getRandom(7);
		switch (r) {
			default:
				if (m_isSpider && enabled) setVelocity(this, m_gameLayer);
				PlayerObject::toggleSpiderMode(true, noEffects);
				if (m_isSpider && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::SpiderPortal));
				break;
			case 0:
				PlayerObject::toggleSpiderMode(false, noEffects);
				break;
			case 1:
				PlayerObject::toggleDartMode(true, noEffects);
				break;
			case 2:
				PlayerObject::toggleBirdMode(true, noEffects);
				break;
			case 3:
				PlayerObject::toggleRobotMode(true, noEffects);
				break;
			case 4:
				PlayerObject::toggleRollMode(true, noEffects);
				break;
			case 5:
				PlayerObject::toggleFlyMode(true, noEffects);
				break;
			case 6:
				PlayerObject::toggleSwingMode(true, noEffects);
				break;
		}
		setRandomizing(this, m_gameLayer, false);
	}
	void toggleSwingMode(bool enable, bool noEffects) {
		if (shouldPassThrough(this, m_gameLayer, GameObjectType::SwingPortal, enable)) {
			if (m_isSwing && enabled) setVelocity(this, m_gameLayer);
			PlayerObject::toggleSwingMode(enable, noEffects);
			if (m_isSwing && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::SwingPortal));
			return;
		}
		setRandomizing(this, m_gameLayer, true);
		int r = getRandom(7);
		switch (r) {
			default:
				if (m_isSwing && enabled) setVelocity(this, m_gameLayer);
				PlayerObject::toggleSwingMode(true, noEffects);
				if (m_isSwing && enabled) this->setYVelocity(getVelocity(this, m_gameLayer), static_cast<int>(GameObjectType::SwingPortal));
				break;
			case 0:
				PlayerObject::toggleSwingMode(false, noEffects);
				break;
			case 1:
				PlayerObject::toggleBirdMode(true, noEffects);
				break;
			case 2:
				PlayerObject::toggleFlyMode(true, noEffects);
				break;
			case 3:
				PlayerObject::toggleDartMode(true, noEffects);
				break;
			case 4:
				PlayerObject::toggleRollMode(true, noEffects);
				break;
			case 5:
				PlayerObject::toggleSpiderMode(true, noEffects);
				break;
			case 6:
				PlayerObject::toggleRobotMode(true, noEffects);
				break;
		}
		setRandomizing(this, m_gameLayer, false);
	}
};
