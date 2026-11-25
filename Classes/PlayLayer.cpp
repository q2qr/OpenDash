#include "PlayLayer.h"
#include "SimpleAudioEngine.h"
#include "GameManager.h"
#include "AppDelegate.h"
#include "LevelTools.h"
#include "PauseLayer.h"
#include "GameStatsManager.h"
#include "RetryLevelLayer.h"
#include "EndLevelLayer.h"
#include "GameSoundManager.h"
#include "AudioEffectsLayer.h"
#include "GameEffectsManager.h"
#include "CCLightFlash.h"
#include "CCCircleWave.h"
#include "GameToolbox.h"
#include "GUI/CCControlExtension/CCControlUtils.h"
using namespace CocosDenshion;
USING_NS_CC;
USING_NS_CC_EXT;

// static helper without a symbol in 1.71 (splits on ';'); 1.3 inlines this split into createObjectsFromSetup
static CCArray* splitToCCArray(std::string str)
{
	CCArray* arr = CCArray::create();
	size_t start = 0;
	size_t end = str.find(";", 0);
	size_t len = str.length();
	while (true) {
		std::string token = str.substr(start, end - start);
		if (token.length() != 0 || start != len)
			arr->addObject(CCString::create(std::string(token.c_str())));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find(";", start);
	}
	return arr;
}

// 0x199d50
int xComp(void const* a, void const* b)
{
	return (int)(*(GameObject**)a)->getSpawnXPos() - (int)(*(GameObject**)b)->getSpawnXPos();
}

// 1.3 @0x13afd8
PlayLayer::~PlayLayer()
{
	CC_SAFE_RELEASE(m_GEM);
	CC_SAFE_RELEASE(m_sections);
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_hazards);
	CC_SAFE_RELEASE(m_activeObjects);
	CC_SAFE_RELEASE(m_objects);
	CC_SAFE_RELEASE(m_sortedSpawnObjects);
	CC_SAFE_RELEASE(m_spawnObjects);
	CC_SAFE_RELEASE(m_checkpoints);
	CC_SAFE_RELEASE(m_stateObjects);
	CC_SAFE_RELEASE(m_levelSettings);
	CC_SAFE_RELEASE(m_particles);
	GameManager::sharedState()->setPlayLayer(nullptr);
}

// 0x1a95a0
PlayLayer* PlayLayer::create(GJGameLevel* level)
{
	PlayLayer* ret = new PlayLayer();
	if (ret->init(level)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x1a9a80
CCScene* PlayLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	PlayLayer* layer = PlayLayer::create(level);
	scene->addChild(layer);
	scene->setObjType(CCObjectType::PlayLayer);
	return scene;
}

// 1.3 @0x13f3a8
bool PlayLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	GameManager::sharedState()->getRecordGameplay();
	m_testMode = false;
	m_activeEnterEffect = EnterEffect::unk1;
	m_startPos = ccp(0, 105);
	unk_0x1c0 = 0;
	m_clkTimer = 0;
	m_attempts = 0;
	m_jumps = 0;
	m_endTriggered = false;

	GameManager::sharedState()->setEditMode(false);
	GameManager::sharedState()->setPlayLayer(this);
	GameManager::sharedState()->setWasHigh(false);

	m_level = level;
	m_level->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_particles = CCDictionary::create();
	m_particles->retain();

	m_gameLayer = CCLayer::create();
	addChild(m_gameLayer, 1);

	m_checkpoints = CCArray::create();
	m_checkpoints->retain();
	m_hazards = CCArray::create();
	m_hazards->retain();
	m_activeObjects = CCArray::create();
	m_activeObjects->retain();
	m_objects = CCArray::create();
	m_objects->retain();
	m_spawnObjects = CCArray::create();
	m_spawnObjects->retain();
	m_stateObjects = CCArray::create();
	m_stateObjects->retain();

	CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet.png");
	m_batchNode = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_gameLayer->addChild(m_batchNode, 1);
	m_batchNodeAdd = CCSpriteBatchNode::createWithTexture(texture, 29);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };
	m_batchNodeAdd->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAdd, 0);

	m_flyGroundBottom = CCLayer::create();
	addChild(m_flyGroundBottom, 5);
	m_flyGroundTop = CCLayer::create();
	addChild(m_flyGroundTop, 5);

	unk_0x1b8 = (int)(round(CCRANDOM_0_1() * 2) + 1);

	m_glitter = CCParticleSystemQuad::create("glitterEffect.plist");
	m_glitter->setPositionType(kCCPositionTypeFree);
	m_gameLayer->addChild(m_glitter, 0);
	// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenScaleFactorW() / getScreenScaleFactor() etc.
	CCDirector* director = CCDirector::sharedDirector();
	m_glitter->setPosVar(ccp(director->getScreenScaleFactorW() * 480 / director->getScreenScaleFactor() / 1.8f,
		director->getScreenScaleFactorH() * 320 / director->getScreenScaleFactor() * 0.5f));
	m_glitter->stopSystem();

	m_background = CCSprite::create("game_bg_01_001.png");
	ccTexParams texParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_background->getTexture()->setTexParameters(&texParams);
	addChild(m_background, -1);
	m_background->setAnchorPoint(ccp(0, 0));
	m_background->setScale(director->getScreenScaleFactorMax() / director->getScreenScaleFactor());
	ccBlendFunc bgBlend = { GL_ONE, GL_ZERO };
	m_background->setBlendFunc(bgBlend);
	m_background->setColor(ccc3(40, 125, 255));
	CCRect bgRect = m_background->getTextureRect();
	unk_0x15c = bgRect.size.width * m_background->getScale();
	bgRect.size.width *= 2;
	m_background->setTextureRect(bgRect);

	m_ground = GJGroundLayer::create();
	addChild(m_ground, 4);
	m_rollGroundBottom = GJGroundLayer::create();
	addChild(m_rollGroundBottom, 4);
	m_rollGroundTop = GJGroundLayer::create();
	addChild(m_rollGroundTop, 4);
	m_rollGroundTop->setScaleY(-1);

	unk_0x140 = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	unk_0x140->setAnchorPoint(ccp(0, 1));
	CCRect squareRect = unk_0x140->getTextureRect();
	unk_0x140->setScaleX((winSize.width + 20) / squareRect.size.width);
	unk_0x140->setScaleY(((winSize.height - 320) * 0.5f + 10 + 20) / squareRect.size.height);
	unk_0x140->setPosition(ccp(-10, 0));
	unk_0x140->setColor(ccc3(0, 102, 255));
	m_flyGroundBottom->addChild(unk_0x140, 5);

	unk_0x144 = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	unk_0x144->setAnchorPoint(ccp(0, 0));
	unk_0x144->setScaleX((winSize.width + 20) / squareRect.size.width);
	unk_0x144->setScaleY(((winSize.height - 320) * 0.5f + 10 + 20) / squareRect.size.height);
	unk_0x144->setPosition(ccp(-10, 0));
	unk_0x144->setColor(ccc3(0, 102, 255));
	m_flyGroundTop->addChild(unk_0x144, 5);

	unk_0x148 = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	m_flyGroundBottom->addChild(unk_0x148, 6);
	unk_0x148->setPosition(ccp(winSize.width * 0.5f, 0));
	unk_0x148->setBlendFunc(additive);

	unk_0x14c = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	m_flyGroundTop->addChild(unk_0x14c, 6);
	unk_0x14c->setPosition(ccp(winSize.width * 0.5f, 0));
	unk_0x14c->setBlendFunc(additive);

	unk_0x1a0 = winSize.height * 0.5f - 160 + 10;
	unk_0x1a4 = winSize.height * 0.5f + 160 - 10;
	m_flyGroundBottom->setPosition(ccp(0, unk_0x1a0));
	m_flyGroundTop->setPosition(ccp(0, unk_0x1a4));

	m_GEM = GameEffectsManager::create(this);
	m_GEM->retain();

	m_uiLayer = UILayer::create();
	addChild(m_uiLayer, 10);

	m_player = PlayerObject::create(GameManager::sharedState()->getPlayerFrame(), nullptr);
	m_player->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor()));
	m_player->setSecondColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
	m_batchNode->addChild(m_player, 10);

	m_glitter->setStartColor(ccc4FFromccc3B(m_player->getColor()));
	m_glitter->setEndColor(ccc4FFromccc3B(ccc3(0, 0, 0)));

	m_sections = CCArray::create();
	m_sections->retain();

	createObjectsFromSetup(m_level->getLevelString());

	if (!m_levelSettings) {
		m_levelSettings = LevelSettingsObject::create();
		m_levelSettings->retain();
	}

	m_player->setPosition(m_startPos);

	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	SimpleAudioEngine::sharedEngine()->preloadBackgroundMusic(LevelTools::getAudioFileName(m_level->getAudioTrack()));

	m_audioEffectsLayer = AudioEffectsLayer::create(LevelTools::getAudioString(m_level->getAudioTrack()));
	m_background->addChild((CCNode*)m_audioEffectsLayer, 1);

	m_attempts = 0;
	m_attemptLabel = CCLabelBMFont::create("Attempt 1", "bigFont.fnt", -1, kCCTextAlignmentLeft);
	m_gameLayer->addChild(m_attemptLabel, 3);

	runAction(CCSequence::create(CCDelayTime::create(1.0f), CCCallFunc::create(this, callfunc_selector(PlayLayer::startGame)), nullptr));

	m_cleanReset = true;
	unk_0x1a9 = true;
	updateCamera(0);
	updateVisibility();
	m_attemptLabel->setPosition(ccp(m_cameraPos.x + winSize.width * 0.5f, m_cameraPos.y + winSize.height * 0.5f + 125));

	m_player->setVisible(m_testMode);

	tintBackground(m_levelSettings->getStartBGColor(), 0);
	tintGround(m_levelSettings->getStartGColor(), 0);
	toggleAudioRain(false);
	toggleGlitter(false);
	animateOutFlyGround(true);
	animateOutRollGround(true);
	GameManager::sharedState()->resetMusic();
	return true;
}

// 1.3 @0x13e790
void PlayLayer::createObjectsFromSetup(std::string setup)
{
	if (setup != " " && setup != "") {
		// 1.3 inlines this ';' split
		CCArray* objectStrings = splitToCCArray(std::string(setup.c_str()));
		m_levelSettings = LevelSettingsObject::objectFromString(std::string(((CCString*)objectStrings->objectAtIndex(0))->getCString()));
		m_levelSettings->retain();

		for (unsigned int i = 1; i < objectStrings->count(); i++) {
			GameObject* obj = GameObject::objectFromString(std::string(((CCString*)objectStrings->objectAtIndex(i))->getCString()));
			if (!obj)
				continue;

			obj->setVisible(false);
			if (obj->getStartPos().x > unk_0x1c0)
				unk_0x1c0 = obj->getStartPos().x;

			if (obj->getBlendAdditive()) {
				if (obj->getUsePlayerColor())
					obj->setColor(m_player->getColor());
				else if (obj->getUsePlayerColor2())
					obj->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
				obj->setObjectParent(m_batchNodeAdd);
			}
			else {
				obj->setObjectParent(m_batchNode);
			}

			addToSection(obj);
			m_objects->addObject(obj);
			if (obj->getShouldSpawn()) {
				m_spawnObjects->addObject(obj);
				obj->calculateSpawnXPos();
			}

			if (obj->getFrame().find("rod_0") != std::string::npos) {
				// binary calls GameObject::getBallFrame(int) without an object (static in the binary)
				GameObject* ball = GameObject::create(obj->getBallFrame(unk_0x1b8));
				ball->setColor(m_player->getColor());
				ball->setObjectParent(m_batchNodeAdd);
				ball->setObjectKey(37);
				ball->customSetup();
				int notFlipped = !obj->isFlipY();
				CCPoint world = obj->convertToWorldSpace(ccp(0.5f * obj->getTextureRect().size.width, (float)notFlipped * obj->getTextureRect().size.height + (float)(notFlipped * 10)));
				ball->setStartPos(m_batchNodeAdd->convertToNodeSpace(world));
				ball->setScale(0.1f);
				addToSection(ball);
				ball->setVisible(false);
			}
			else if (obj->getFrame().find("portal_0") != std::string::npos) {
				const char* backFrame;
				if (obj->getFrame() == "portal_01_front_001.png")
					backFrame = "portal_01_back_001.png";
				else if (obj->getFrame() == "portal_02_front_001.png")
					backFrame = "portal_02_back_001.png";
				else if (obj->getFrame() == "portal_03_front_001.png")
					backFrame = "portal_03_back_001.png";
				else if (obj->getFrame() == "portal_04_front_001.png")
					backFrame = "portal_04_back_001.png";
				else if (obj->getFrame() == "portal_05_front_001.png")
					backFrame = "portal_05_back_001.png";
				else if (obj->getFrame() == "portal_06_front_001.png")
					backFrame = "portal_06_back_001.png";
				else
					backFrame = "portal_07_back_001.png";

				GameObject* back = GameObject::create(backFrame);
				back->setObjectKey(38);
				back->customSetup();
				back->setStartPos(obj->getPosition());
				back->setObjectParent(m_batchNode);
				back->setObjectZ(-1);
				back->setFlipX(obj->isFlipX());
				back->setFlipY(obj->isFlipY());
				back->setRotation(obj->getRotation());
				back->setStartRotation(obj->getRotation());
				addToSection(back);
			}
			else if (obj->getObjectKey() == 31) {
				if (obj->getPosition().x > m_startPos.x) {
					m_startPos = obj->getPosition();
					m_testMode = true;
				}
			}
		}
	}

	// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenRight()
	m_levelLength = unk_0x1c0 + 340;
	if (!(m_levelLength > CCDirector::sharedDirector()->getScreenRight() + 300))
		m_levelLength = CCDirector::sharedDirector()->getScreenRight() + 300;

	m_endObject = EndPortalObject::create();
	m_endObject->setStartPos(ccp(m_levelLength, 225));
	m_endObject->setObjectParent(m_batchNode);
	m_endObject->setObjectZ(11);
	addToSection(m_endObject);
	m_endObject->updateColors(m_player->getColor());
	m_endObject->setVisible(false);
	m_spawnObjects->addObject(m_endObject);
	m_endObject->calculateSpawnXPos();
}

// 1.3 @0x13e188
void PlayLayer::update(float dt)
{
	float step = dt * 60;

	if (!m_player->getIsLocked())
		m_player->setPosition(m_realPlayerPos);
	m_player->setTouchedRing(nullptr);

	for (unsigned int i = 0; i < m_stateObjects->count(); i++)
		((GameObject*)m_stateObjects->objectAtIndex(i))->setStateVar(false);
	for (unsigned int i = 0; i < m_activeObjects->count(); i++)
		((GameObject*)m_activeObjects->objectAtIndex(i))->update(step);

	int steps = 4;
	float rounded = roundf(step * 4);
	if (rounded > 4)
		steps = (int)rounded;

	m_player->setLastP(m_player->getPosition());

	for (int i = 0; !m_playerDead && i < steps; i++) {
		m_player->update(step / steps);
		checkCollisions(step / steps);
	}

	if (m_player->getFlyMode())
		m_player->updateShipRotation(step);

	for (unsigned int i = 0; i < m_stateObjects->count(); i++)
		((GameObject*)m_stateObjects->objectAtIndex(i))->updateState();

	bool flipping = false;
	CCPoint flipPos;
	if (!m_player->getIsLocked()) {
		m_realPlayerPos = m_player->getPosition();
		float flip = m_flipValue;
		if (flip != 0 && flip != 1) {
			if (unk_0x1d8 == -1)
				flip = 1 - flip;
			flipPos = m_player->getPosition() + ccp(flip * 150, 0);
			flipping = true;
		}
	}

	updateCamera(step);
	updateVisibility();
	checkSpawnObjects();
	m_clkTimer += dt;
	m_audioEffectsLayer->audioStep(dt);
	if (flipping)
		m_player->setPosition(flipPos);
}

// 1.3 @0x13be48
// was 0x19ea60
void PlayLayer::updateCamera(float dt)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float xOffset = 75 - winSize.width * 0.5f;
	CCPoint camPos = m_cameraPos;
	float targetY = camPos.y;
	CCPoint playerPos = m_player->getPosition();
	float rate;

	if (m_player->getFlyMode()) {
		targetY = unk_0x110 - winSize.height * 0.5f;
		if (!(targetY > 0))
			targetY = 0;
		rate = 30;
	}
	else {
		float bottomMargin;
		float topMargin;
		if (m_player->getGravityFlipped()) {
			bottomMargin = 90;
			topMargin = 120;
		}
		else {
			bottomMargin = 120;
			topMargin = 90;
		}
		if (m_player->getPosition().y > camPos.y + winSize.height - topMargin)
			targetY = playerPos.y - winSize.height + topMargin;
		else if (bottomMargin + camPos.y > m_player->getPosition().y)
			targetY = playerPos.y - bottomMargin;

		rate = 10;
		if (!m_player->getGravityFlipped() && m_player->getLastGroundPos().y == 105) {
			if (camPos.y + winSize.height - topMargin >= m_player->getPosition().y)
				targetY = 0;
		}
	}

	rate = rate / dt;
	float newY = camPos.y + (targetY - camPos.y) / rate;
	newY = newY > 0 ? newY : 0;
	float maxY = 1440 - winSize.height;
	newY = newY < maxY ? newY : maxY;
	camPos.y = newY;
	camPos = ccp(xOffset + m_player->getPosition().x, newY);

	if (unk_0x1a9)
		camPos.x = camPos.x > 15 ? camPos.x : 15;

	if (!m_cameraMovingX || !m_cameraMovingY) {
		float levelLength = m_levelLength;
		float width = winSize.width;
		// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenLeft()
		float screenLeft = CCDirector::sharedDirector()->getScreenLeft();
		if (m_levelLength > 0) {
			float maxX = levelLength - width + screenLeft;
			camPos.x = camPos.x < maxX ? camPos.x : maxX;
			if (50 > maxX - camPos.x)
				moveCameraToPos(ccp(maxX, m_endObject->getPosition().y - winSize.height * 0.5f));
		}
		if (!m_cameraMovingX)
			m_cameraPos.x = camPos.x;
		if (!m_cameraMovingY)
			m_cameraPos.y = camPos.y;
	}

	CCPoint pos = m_cameraPos;
	if (m_shaking) {
		pos.x = CCRANDOM_MINUS1_1() * m_shakeStrength + pos.x;
		pos.y = CCRANDOM_MINUS1_1() * m_shakeStrength + pos.y;
	}

	if (m_flipValue == 1) {
		unk_0x1d8 = -1;
		m_attemptLabel->setScaleX(-1);
	}
	else if (m_flipValue == 0) {
		unk_0x1d8 = 1;
		m_attemptLabel->setScaleX(1);
	}

	m_gameLayer->getCamera()->setCenterXYZ(pos.x, pos.y, 0);
	m_gameLayer->getCamera()->setEyeXYZ(pos.x, pos.y, unk_0x1d8);

	float flipMod;
	if (0.5f < m_flipValue)
		flipMod = (m_flipValue - 0.5f) * -2;
	else
		flipMod = 1 - (m_flipValue + m_flipValue);

	float offset;
	if (unk_0x1d4 == 0)
		offset = 0;
	else
		offset = xOffset - pos.x - unk_0x1d4;

	CCPoint bgPos = ccp(m_background->getPosition().x + 0.1f * offset * flipMod, -pos.y * 0.1f);
	float bgWidth = unk_0x15c;
	if (-bgWidth > bgPos.x) {
		do bgPos.x += bgWidth; while (-bgWidth > bgPos.x);
	}
	if (bgPos.x > 0) {
		do bgPos.x -= bgWidth; while (bgPos.x > 0);
	}
	m_background->setPosition(bgPos);

	CCPoint groundPos = ccp(m_ground->getGroundSprite()->getPosition().x + offset * flipMod, 90);
	// the binary wraps bgPos.x a second time here (no effect, bgPos is not used again)
	bgWidth = unk_0x15c;
	if (-bgWidth > bgPos.x) {
		do bgPos.x += bgWidth; while (-bgWidth > bgPos.x);
	}
	if (bgPos.x > 0) {
		do bgPos.x -= bgWidth; while (bgPos.x > 0);
	}
	float groundWidth = m_ground->getGroundWidth();
	if (-groundWidth > groundPos.x) {
		do groundPos.x += groundWidth; while (-groundWidth > groundPos.x);
	}
	if (groundPos.x > 0) {
		do groundPos.x -= groundWidth; while (groundPos.x > 0);
	}
	m_ground->getGroundSprite()->setPosition(groundPos);
	m_rollGroundBottom->getGroundSprite()->setPosition(groundPos);
	m_rollGroundTop->getGroundSprite()->setPosition(groundPos);

	m_ground->setPosition(ccp(0, -pos.y));
	m_glitter->setPosition(ccp(winSize.width * 0.5f + pos.x, winSize.height * 0.5f + pos.y));

	unk_0x1d4 = xOffset - pos.x;
}

// 1.3 @0x13cc3c
void PlayLayer::updateVisibility()
{
	float audioScale = m_audioEffectsLayer->getAudioScale();
	bool flipping = isFlipping();
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float camX = m_cameraPos.x;
	int startSection = (int)(floorf(camX / 100) - 1);
	int endSection = (int)(ceilf((camX + winSize.width) / 100) + 1);
	// built in the binary but never used
	CCRect viewRect = CCRect(camX, m_cameraPos.y, winSize.width, winSize.height);

	for (int s = startSection; s <= endSection; s++) {
		if (s < 0 || s >= (int)m_sections->count())
			continue;
		CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < section->count(); i++) {
			GameObject* obj = (GameObject*)section->objectAtIndex(i);
			obj->activateObject();

			if (obj->getUseAudioScale())
				obj->setScale(audioScale);

			CCPoint realPos = obj->getRealPosition();
			float extra = 0;
			if (obj->getType() == Decoration)
				extra = obj->getTextureRect().size.width * obj->getScaleX() * 0.4f;
			float mod = getRelativeMod(realPos, 70, 70, extra);

			if (obj->getDontTransform())
				continue;

			obj->setOpacity((GLubyte)(mod * 255));

			applyEnterEffect(obj);

			if (flipping) {
				float flip = m_flipValue;
				if (unk_0x1d8 == -1)
					flip = 1 - flip;
				CCPoint objPos = obj->getPosition();
				// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenRight() / getScreenLeft()
				float screenRight = CCDirector::sharedDirector()->getScreenRight();
				float screenLeft = CCDirector::sharedDirector()->getScreenLeft();
				obj->setPosition(ccp(((screenRight + screenLeft) - (objPos.x - m_cameraPos.x) * 2) * flip + objPos.x, objPos.y));

				float rotation = fabsf(obj->getRotation());
				bool sideways = rotation == 90 || rotation == 270;
				if (obj->getUseAudioScale())
					continue;
				if (unk_0x1d8 == 1) {
					if (m_flipValue < 0.5f)
						continue;
				}
				else {
					if (0.5f < m_flipValue)
						continue;
				}
				if (sideways)
					obj->setScaleY(-obj->getScaleY());
				else
					obj->setScaleX(-obj->getScaleX());
			}
		}
	}

	for (int s = unk_0x1b0; s <= unk_0x1b4; s++) {
		if (s < 0 || s >= (int)m_sections->count())
			continue;
		CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < section->count(); i++)
			((GameObject*)section->objectAtIndex(i))->deactivateObject();
	}

	unk_0x1b0 = startSection;
	unk_0x1b4 = endSection;
}

// 1.3 @0x13d8a8
void PlayLayer::checkCollisions(float dt)
{
	bool checkTop = true;
	if (m_player->getPosition().y < 105 && !m_player->getFlyMode()) {
		if (m_player->getGravityFlipped()) {
			destroyPlayer();
			return;
		}
		m_player->setPosition(ccp(m_player->getPosition().x, 105));
		m_player->hitGround(false);
		checkTop = false;
	}
	if (checkTop && m_player->getPosition().y > 1590) {
		destroyPlayer();
		return;
	}

	if (m_player->getFlyMode() || m_player->getRollMode()) {
		if (m_player->getPosition().y > unk_0x11c - 15) {
			m_player->setPosition(ccp(m_player->getPosition().x, unk_0x11c - 15));
			m_player->hitGround(!m_player->getGravityFlipped());
		}
		else if (m_player->getPosition().y < unk_0x118 + 15) {
			m_player->setPosition(ccp(m_player->getPosition().x, unk_0x118 + 15));
			m_player->hitGround(m_player->getGravityFlipped());
		}
	}

	int section = sectionForPos(m_player->getPosition());
	for (int s = section - 1; s <= section + 1; s++) {
		if (s < 0 || s >= (int)m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (obj->getType() == Hazard) {
				m_hazards->addObject(obj);
				continue;
			}
			if (obj->getIsDisabled())
				continue;
			if (obj->getHasBeenActivated())
				continue;

			CCRect playerRect = m_player->getObjectRect();
			CCRect objRect = obj->getObjectRect();
			if (!playerRect.intersectsRect(objRect))
				continue;

			switch (obj->getType()) {
			case InvertGravityPortal:
				if (!m_player->getGravityFlipped())
					playGravityEffect(true);
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				m_player->flipGravity(true);
				obj->triggerActivated();
				break;
			case NormalGravityPortal:
				if (m_player->getGravityFlipped())
					playGravityEffect(false);
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				m_player->flipGravity(false);
				obj->triggerActivated();
				break;
			case ShipPortal:
				switchToFlyMode(obj, false);
				obj->triggerActivated();
				break;
			case CubePortal:
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				exitFlyMode();
				exitRollMode();
				obj->triggerActivated();
				break;
			case YellowPad:
				m_player->setPortalP(obj->getPosition() + ccp(0, -10));
				obj->triggerActivated();
				m_player->setPortalObject(obj);
				m_player->propellPlayer(1.0f);
				break;
			case GravityPad: {
				bool flipY = obj->isFlipY();
				bool upsideDown = fabsf(obj->getRotation()) == 180;
				bool flip = flipY ? upsideDown : !upsideDown;
				if (flip == m_player->getGravityFlipped())
					break;
				playGravityEffect(flip);
				m_player->setPortalP(obj->getPosition() + ccp(0, -10));
				obj->triggerActivated();
				m_player->setPortalObject(obj);
				m_player->propellPlayer(0.8f);
				m_player->flipGravity(flip);
				break;
			}
			case YellowRing:
			case GravityRing:
				m_player->setTouchedRing(obj);
				obj->powerOnObject();
				m_player->ringJump();
				break;
			case unk13:
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				toggleFlipped(true, false);
				obj->triggerActivated();
				break;
			case unk14:
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				toggleFlipped(false, false);
				obj->triggerActivated();
				break;
			case unk15:
				switchToRollMode(obj, false);
				obj->triggerActivated();
				break;
			default:
				m_player->collidedWithObject(dt, obj);
				break;
			}
		}
	}

	for (unsigned int i = 0; i < m_hazards->count(); i++) {
		GameObject* hazard = (GameObject*)m_hazards->objectAtIndex(i);
		CCRect playerRect = m_player->getObjectRect();
		CCRect hazardRect = hazard->getObjectRect();
		if (playerRect.intersectsRect(hazardRect)) {
			destroyPlayer();
			return;
		}
	}
	m_hazards->removeAllObjects();
}

// 1.3 @0x1399cc
void PlayLayer::destroyPlayer()
{
	if (m_player->getIsLocked() || m_playerDead)
		return;

	if (!m_showingHint && m_level->getLevelID() == 1 && !m_player->getHasJumped() && m_attempts > 1)
		showHint();
	if (!m_showingHint && m_level->getLevelID() == 3 && !m_player->getHasRingJumped() && m_attempts > 1)
		showHint();

	m_playerDead = true;
	m_player->playerDestroyed();

	if (!m_practiceMode)
		SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);

	GameSoundManager::sharedManager()->playEffect("explode_11.ogg", 1, 0, 0.65f);

	if (!GameManager::sharedState()->getAutoRetryLevel() && !m_practiceMode) {
		GameManager::sharedState()->getPlayLayer()->getUILayer()->disableMenu();
		runAction(CCSequence::create(CCDelayTime::create(0.5f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showRetryLayer)), nullptr));
	}
	else {
		m_resetQueued = true;
		runAction(CCSequence::create(CCDelayTime::create(1.0f), CCCallFunc::create(this, callfunc_selector(PlayLayer::delayedResetLevel)), nullptr));
	}

	if (!m_testMode) {
		int percent = (int)(m_player->getPosition().x / m_levelLength * 100);
		m_level->savePercentage(percent, m_practiceMode);
		if (m_level->getLevelType() == (GJLevelType)1)
			GameManager::sharedState()->reportPercentageForLevel(m_level->getLevelID(), percent, m_practiceMode);
	}
	if (!m_practiceMode)
		m_lastRunPercent = (int)(m_player->getPosition().x / m_levelLength * 100);

	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode) {
		// TODO: 1.3 calls GameManager vtable slot 0x200 (getAutoRetryLevel) here and discards the result; purpose unclear
		GameManager::sharedState()->getAutoRetryLevel();
	}
}

// 1.3 @0x13d0bc
void PlayLayer::resetLevel()
{
	m_resetQueued = false;
	m_showingEndLayer = false;
	m_endTriggered = false;
	m_didAwardStars = false;
	m_uiLayer->enableMenu();
	stopCameraShake();
	m_activeEnterEffect = EnterEffect::unk1;
	stopActionByTag(0);
	stopActionByTag(1);
	m_cameraMovingX = false;
	m_cameraMovingY = false;
	toggleGlitter(false);
	unk_0x1a9 = m_cleanReset;
	m_playerDead = false;

	for (unsigned int i = 0; i < m_objects->count(); i++) {
		GameObject* obj = (GameObject*)m_objects->objectAtIndex(i);
		obj->resetObject();
		obj->setEnterEffect(1);
	}

	m_isFlipped = false;
	m_flipValue = 0;
	unk_0x1d4 = 0;
	unk_0x1d8 = 1;
	stopActionByTag(4);
	m_audioEffectsLayer->resetAudioVars();
	m_player->resetObject();
	animateOutFlyGround(true);
	animateOutRollGround(true);

	CC_SAFE_RELEASE_NULL(m_sortedSpawnObjects);
	m_sortedSpawnObjects = CCArray::create();
	m_sortedSpawnObjects->retain();
	for (unsigned int i = 0; i < m_spawnObjects->count(); i++)
		m_sortedSpawnObjects->addObject(m_spawnObjects->objectAtIndex(i));
	qsort(m_sortedSpawnObjects->data->arr, m_sortedSpawnObjects->data->num, sizeof(CCObject*), xComp);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_cameraPos.y = m_player->getPosition().y - winSize.height + 90;
	updateCamera(0);
	updateVisibility();
	m_cleanReset = false;

	tintBackground(m_levelSettings->getStartBGColor(), 0);
	tintGround(m_levelSettings->getStartGColor(), 0);

	loadLastCheckpoint();

	m_realPlayerPos = m_player->getPosition();
	updateCamera(0);
	updateVisibility();
	updateAttempts();
	GameStatsManager::sharedState()->incrementStat("2");
	m_level->setAttempts(m_level->getAttempts() + 1);

	if (m_practiceMode) {
		SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
	else if (m_player->getPosition().x > 0) {
		if (!SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying())
			SimpleAudioEngine::sharedEngine()->playBackgroundMusic(LevelTools::getAudioFileName(m_level->getAudioTrack()), false);
		// 1.3 literal 0x439bca41
		SimpleAudioEngine::sharedEngine()->setBackgroundMusicTime(m_player->getPosition().x / 311.580109f);
		SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
	else {
		if (SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying())
			SimpleAudioEngine::sharedEngine()->rewindBackgroundMusic();
		else
			SimpleAudioEngine::sharedEngine()->playBackgroundMusic(LevelTools::getAudioFileName(m_level->getAudioTrack()), false);
	}

	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode)
		tryStartRecord();
}

// 0x199db0
void PlayLayer::stopCameraShake()
{
	m_shaking = false;
}

// 0x199df0
void PlayLayer::animateOutFlyGroundFinished()
{
	m_flyGroundBottom->setVisible(false);
	m_flyGroundTop->setVisible(false);
}

// 0x199e40
void PlayLayer::animateOutRollGroundFinished()
{
	m_rollGroundBottom->setVisible(false);
	m_rollGroundTop->setVisible(false);
}

// 0x19a470
void PlayLayer::onEnterTransitionDidFinish()
{
	AppDelegate::get()->setPaused(false);
	CCLayer::onEnterTransitionDidFinish();
}

// 0x19a6d0
void PlayLayer::flipFinished()
{
	m_player->levelFlipFinished();
}

// 0x19a750
void PlayLayer::showRetryLayer()
{
	m_showingEndLayer = true;
	CCLog("Showing Retry Level Layer!");
	RetryLevelLayer* layer = RetryLevelLayer::create();
	addChild(layer, 100);
	layer->showLayer(false);
}

// 0x19a7c0
void PlayLayer::showEndLayer()
{
	m_showingEndLayer = true;
	CCLog("Showing End Level Layer!");
	EndLevelLayer* layer = EndLevelLayer::create();
	addChild(layer, 100);
	layer->showLayer(false);
}

// 0x19a830
void PlayLayer::spawnCircle()
{
	// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenRight()
	CCCircleWave* wave = CCCircleWave::create(10, CCDirector::sharedDirector()->getScreenRight(), 0.5f, true);
	wave->setLineWidth(4);
	wave->setColor(m_player->getColor());
	wave->setPosition(m_endObject->getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->setCircleMode(CircleMode::Outline);
}

// 0x19a950
void PlayLayer::onExit()
{
	if (!AppDelegate::get()->getPaused()) {
		AppDelegate::get()->setPaused(true);
		CCLayer::onExit();
	}
}

// 0x19c830
std::string PlayLayer::getParticleKey(int objType, const char* file, int zOrder, tCCPositionType positionType)
{
	return std::string(CCString::createWithFormat("%i%s%i%i", objType, file, zOrder, positionType)->getCString());
}

// 0x19ca90
std::string PlayLayer::getParticleKey2(std::string key)
{
	return std::string(CCString::createWithFormat("%s%s", key.c_str(), "2")->getCString());
}

// 0x19d580
int PlayLayer::sectionForPos(CCPoint pos)
{
	return (int)floorf(pos.x / 100);
}

// 0x19d5c0
void PlayLayer::addToSection(GameObject* obj)
{
	int section = sectionForPos(obj->getPosition());
	while (m_sections->count() < (unsigned int)(section + 1))
		m_sections->addObject(CCArray::create());
	((CCArray*)m_sections->objectAtIndex(section))->addObject(obj);
	obj->setSectionIdx(section);
}

// 0x19d690
void PlayLayer::removeObjectFromSection(GameObject* obj)
{
	((CCArray*)m_sections->objectAtIndex(obj->getSectionIdx()))->removeObject(obj, true);
}

// 0x19d6f0
void PlayLayer::reorderObjectSection(GameObject* obj)
{
	if (sectionForPos(obj->getRealPosition()) != obj->getSectionIdx()) {
		removeObjectFromSection(obj);
		addToSection(obj);
	}
}

// 0x19d780
void PlayLayer::registerActiveObject(GameObject* obj)
{
	if (!m_activeObjects->containsObject(obj))
		m_activeObjects->addObject(obj);
}

// 0x19d7e0
void PlayLayer::unregisterActiveObject(GameObject* obj)
{
	m_activeObjects->removeObject(obj, true);
}

// 0x19d820
void PlayLayer::registerStateObject(GameObject* obj)
{
	if (!m_stateObjects->containsObject(obj))
		m_stateObjects->addObject(obj);
}

// 0x19d880
void PlayLayer::unregisterStateObject(GameObject* obj)
{
	m_stateObjects->removeObject(obj, true);
}

// 0x19dc80
void PlayLayer::setActiveEnterEffect(EnterEffect effect)
{
	m_activeEnterEffect = effect;
}

// 0x19dca0
float PlayLayer::getRelativeMod(CCPoint pos, float rightMod, float leftMod, float offset)
{
	float camX = m_cameraPos.x;
	// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenRight()
	float half = CCDirector::sharedDirector()->getScreenRight() * 0.5f;
	float dist;
	float mod;
	if (pos.x > camX + half) {
		dist = pos.x - offset - camX - half;
		mod = rightMod;
	}
	else {
		dist = camX + half - pos.x - offset;
		mod = leftMod;
	}
	float result = (half - dist) / (mod < 1 ? 1 : mod);
	if (result < 1)
		return result > 0 ? result : 0;
	return 1;
}

// 0x19e8e0
void PlayLayer::cameraMoveX(float value, float duration, float rate)
{
	stopActionByTag(10);
	m_cameraMovingX = true;
	CCAction* action = CCEaseInOut::create(CCActionTween::create(duration, "cTX", m_cameraPos.x, value), rate);
	action->setTag(10);
	runAction(action);
}

// 0x19e960
void PlayLayer::cameraMoveY(float value, float duration, float rate)
{
	stopActionByTag(11);
	m_cameraMovingY = true;
	CCAction* action = CCEaseInOut::create(CCActionTween::create(duration, "cTY", m_cameraPos.y, value), rate);
	action->setTag(11);
	runAction(action);
}

// 0x19e9e0
void PlayLayer::moveCameraToPos(CCPoint pos)
{
	cameraMoveX(pos.x, 1.2f, 1.8f);
	cameraMoveY(pos.y, 1.2f, 1.8f);
}

// 1.3 @0x139e04
void PlayLayer::animateInFlyGround(bool instant)
{
	if (unk_0x160)
		return;
	unk_0x160 = true;
	m_flyGroundBottom->stopAllActions();
	m_flyGroundTop->stopAllActions();
	m_flyGroundBottom->setVisible(true);
	m_flyGroundTop->setVisible(true);
	if (instant) {
		m_flyGroundBottom->setPosition(ccp(0, unk_0x1a0));
		m_flyGroundTop->setPosition(ccp(0, unk_0x1a4));
		unk_0x140->setOpacity(255);
		unk_0x144->setOpacity(255);
		unk_0x148->setOpacity(255);
		unk_0x14c->setOpacity(255);
	}
	else {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(0.5f, ccp(0, unk_0x1a0)), 2);
		CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(0.5f, ccp(0, unk_0x1a4)), 2);
		m_flyGroundBottom->runAction(bottomMove);
		m_flyGroundTop->runAction(topMove);
		unk_0x140->setOpacity(0);
		unk_0x144->setOpacity(0);
		unk_0x148->setOpacity(0);
		unk_0x14c->setOpacity(0);
		unk_0x140->runAction(CCFadeIn::create(0.5f));
		unk_0x144->runAction(CCFadeIn::create(0.5f));
		unk_0x148->runAction(CCFadeIn::create(0.5f));
		unk_0x14c->runAction(CCFadeIn::create(0.5f));
	}
}

// 1.3 @0x139c68
void PlayLayer::animateOutFlyGround(bool instant)
{
	unk_0x160 = false;
	// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenBottom() / getScreenTop()
	CCPoint bottomPos = ccp(0, CCDirector::sharedDirector()->getScreenBottom() - 2);
	CCPoint topPos = ccp(0, CCDirector::sharedDirector()->getScreenTop() + 2);
	if (!instant) {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(0.4f, bottomPos), 1.5f);
		CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(0.4f, topPos), 1.5f);
		CCSequence* seq = CCSequence::create(CCDelayTime::create(0.6f), CCCallFunc::create(this, callfunc_selector(PlayLayer::animateOutFlyGroundFinished)), nullptr);
		m_flyGroundBottom->runAction(bottomMove);
		m_flyGroundTop->runAction(topMove);
		m_flyGroundBottom->runAction(seq);
		unk_0x140->stopAllActions();
		unk_0x144->stopAllActions();
		unk_0x140->runAction(CCFadeOut::create(0.4f));
		unk_0x144->runAction(CCFadeOut::create(0.4f));
		unk_0x148->stopAllActions();
		unk_0x14c->stopAllActions();
		unk_0x148->runAction(CCFadeOut::create(0.4f));
		unk_0x14c->runAction(CCFadeOut::create(0.4f));
	}
	else {
		m_flyGroundBottom->stopAllActions();
		m_flyGroundTop->stopAllActions();
		animateOutFlyGroundFinished();
		m_flyGroundBottom->setPosition(bottomPos);
		m_flyGroundTop->setPosition(topPos);
	}
}

// 1.3 @0x13a19c
void PlayLayer::animateInRollGround(bool instant)
{
	if (unk_0x161)
		return;
	unk_0x161 = true;
	m_rollGroundBottom->stopAllActions();
	m_rollGroundTop->stopAllActions();
	m_rollGroundBottom->setVisible(true);
	m_rollGroundTop->setVisible(true);
	if (instant) {
		m_rollGroundBottom->setPosition(ccp(0, unk_0x190));
		m_rollGroundTop->setPosition(ccp(0, unk_0x194));
		m_rollGroundBottom->showGround();
		m_rollGroundTop->showGround();
	}
	else {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(0.5f, ccp(0, unk_0x190)), 2);
		CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(0.5f, ccp(0, unk_0x194)), 2);
		m_rollGroundBottom->runAction(bottomMove);
		m_rollGroundTop->runAction(topMove);
		m_rollGroundBottom->fadeInGround(0.5f);
		m_rollGroundTop->fadeInGround(0.5f);
	}
}

// 1.3 @0x13a004
void PlayLayer::animateOutRollGround(bool instant)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	unk_0x161 = false;
	float groundY = m_rollGroundBottom->getGroundSprite()->getPosition().y;
	// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenBottom() / getScreenTop()
	CCPoint bottomPos = ccp(0, CCDirector::sharedDirector()->getScreenBottom() - 2 - groundY);
	CCPoint topPos = ccp(0, CCDirector::sharedDirector()->getScreenTop() + 2 - (winSize.height - groundY));
	if (!instant) {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(0.4f, bottomPos), 1.5f);
		CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(0.4f, topPos), 1.5f);
		CCSequence* seq = CCSequence::create(CCDelayTime::create(0.6f), CCCallFunc::create(this, callfunc_selector(PlayLayer::animateOutRollGroundFinished)), nullptr);
		m_rollGroundBottom->runAction(bottomMove);
		m_rollGroundTop->runAction(topMove);
		m_rollGroundTop->runAction(seq);
		m_rollGroundBottom->fadeOutGround(0.4f);
		m_rollGroundTop->fadeOutGround(0.4f);
	}
	else {
		m_rollGroundBottom->stopAllActions();
		m_rollGroundTop->stopAllActions();
		animateOutRollGroundFinished();
		m_rollGroundBottom->setPosition(bottomPos);
		m_rollGroundTop->setPosition(topPos);
	}
}

// 0x1a0ae0
void PlayLayer::exitRollMode()
{
	m_player->toggleRollMode(false);
	animateOutRollGround(false);
}

// 1.3 @0x13a9f4
void PlayLayer::toggleGlitter(bool visible)
{
	if (visible)
		m_glitter->resumeSystem();
	else
		m_glitter->stopSystem();
}

// 1.3 @0x13a428
void PlayLayer::switchToFlyMode(GameObject* portal, bool instant)
{
	exitRollMode();
	m_player->setPortalP(portal->getPosition());
	m_player->setPortalObject(portal);
	m_player->toggleFlyMode(true);
	toggleGlitter(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	unk_0x118 = portal->getStartPos().y - 160 + 10;
	float floorY = floorf(unk_0x118 / 30) * 30;
	unk_0x118 = floorY > 90 ? floorY : 90;
	unk_0x11c = unk_0x118 + 320 - 20;
	unk_0x110 = unk_0x118 + 160 - 10;
	unk_0x1a0 = winSize.height * 0.5f - 160 + 10;
	unk_0x1a4 = winSize.height * 0.5f + 160 - 10;
	animateInFlyGround(instant);
	unk_0x114 = winSize.height * -0.5f + unk_0x110;
	if (instant) {
		m_cameraMovingY = true;
		m_cameraPos.y = unk_0x114;
	}
	else {
		cameraMoveY(unk_0x114, 0.5f, 1.4f);
	}
}

// 1.3 @0x13a5e8
void PlayLayer::exitFlyMode()
{
	m_player->toggleFlyMode(false);
	toggleGlitter(false);
	animateOutFlyGround(false);
	m_cameraMovingY = false;
}

// 1.3 @0x13a614
void PlayLayer::switchToRollMode(GameObject* portal, bool instant)
{
	exitFlyMode();
	m_player->setPortalP(portal->getPosition());
	m_player->setPortalObject(portal);
	m_player->toggleRollMode(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	unk_0x118 = portal->getStartPos().y - 130 + 10;
	float floorY = floorf(unk_0x118 / 30) * 30;
	unk_0x118 = floorY > 90 ? floorY : 90;
	unk_0x11c = unk_0x118 + 260 - 20;
	unk_0x110 = unk_0x118 + 130 - 10;
	float groundY = m_rollGroundBottom->getGroundSprite()->getPosition().y;
	unk_0x190 = winSize.height * 0.5f - 130 + 10 - groundY;
	unk_0x194 = winSize.height * 0.5f + 130 - 10 - (winSize.height - groundY);
	animateInRollGround(instant);
	unk_0x114 = winSize.height * -0.5f + unk_0x110;
	if (instant) {
		m_cameraMovingY = true;
		m_cameraPos.y = unk_0x114;
	}
	else {
		cameraMoveY(unk_0x114, 0.5f, 1.4f);
	}
}

// 0x1a1230
void PlayLayer::toggleAudioRain(bool active)
{
	m_audioEffectsLayer->setRainActive(active);
}

// 0x1a6420
void PlayLayer::delayedResetLevel()
{
	if (m_resetQueued)
		resetLevel();
}

// 1.3 @0x139658
void PlayLayer::toggleFlipped(bool flipped, bool instant)
{
	if (m_isFlipped == flipped)
		return;
	m_isFlipped = flipped;
	m_player->deactivateStreak();
	if (instant) {
		m_flipValue = flipped ? 1 : 0;
		return;
	}
	m_player->spawnPortalCircle(flipped ? ccc3(255, 150, 0) : ccc3(0, 255, 255), 50);
	float target = flipped ? 1 : 0;
	m_player->levelWillFlip();
	CCSequence* seq = CCSequence::create(
		CCEaseInOut::create(CCActionTween::create(0.5f, "fTX", m_flipValue, target), 1.2f),
		CCCallFunc::create(this, callfunc_selector(PlayLayer::flipFinished)),
		nullptr);
	seq->setTag(4);
	runAction(seq);
}

// 0x1a2aa0
bool PlayLayer::isFlipping()
{
	return m_flipValue != 0 && m_flipValue != 1;
}

// 0x1a3c20
CheckpointObject* PlayLayer::getLastCheckpoint()
{
	if (m_checkpoints->count())
		return (CheckpointObject*)m_checkpoints->lastObject();
	return nullptr;
}

// 1.3 @0x13a9f4
void PlayLayer::checkSpawnObjects()
{
	while (m_sortedSpawnObjects->count()) {
		GameObject* obj = (GameObject*)m_sortedSpawnObjects->objectAtIndex(0);
		if (!(obj->getSpawnXPos() < m_player->getPosition().x))
			return;
		obj->triggerObject();
		m_sortedSpawnObjects->removeObjectAtIndex(0, true);
	}
}

// 0x1a4260
void PlayLayer::startRecording()
{
	m_shouldRestartAfterStopped = false;
}

// 0x1a4270
void PlayLayer::tryStartRecord()
{
	startRecording();
}

// 0x1a42a0
void PlayLayer::updateAttempts()
{
	m_attempts++;
	m_attemptLabel->setString(CCString::createWithFormat("Attempt %i", m_attempts)->getCString());
	if (m_attempts != 1) {
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x + 50, winSize.height * 0.5f + m_cameraPos.y + 125));
	}
}

// 0x1a4450
void PlayLayer::pauseGame()
{
	if (m_endTriggered || AppDelegate::get()->getPaused())
		return;
	SimpleAudioEngine::sharedEngine()->pauseAllEffects();
	SimpleAudioEngine::sharedEngine()->pauseBackgroundMusic();
	GameManager::sharedState()->getRecordGameplay();
	PauseLayer* pauseLayer = PauseLayer::create();
	getParent()->addChild(pauseLayer, 10);
	onExit();
}

// 0x1a46d0
void PlayLayer::onQuit()
{
	stopAllActions();
	unscheduleAllSelectors();
	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	GameManager::sharedState()->returnToLastScene(GameManager::sharedState()->getPlayLayer()->getLevel());
	GameManager::sharedState()->fadeInMusic("menuLoop.mp3");
}

// 0x1a4940
void PlayLayer::removeLastCheckpoint()
{
	if (m_checkpoints->count()) {
		GameObject* obj = ((CheckpointObject*)m_checkpoints->lastObject())->getObject();
		removeObjectFromSection(obj);
		obj->removeGlow();
		obj->removeMeAndCleanup();
		m_checkpoints->removeLastObject(true);
	}
}

// 0x1a49d0
void PlayLayer::storeCheckpoint(CheckpointObject* checkpoint)
{
	m_checkpoints->addObject(checkpoint);
	addToSection(checkpoint->getObject());
}

// 1.3 @0x1394bc
CheckpointObject* PlayLayer::createCheckpoint()
{
	CheckpointObject* checkpoint = CheckpointObject::create();
	m_player->saveToCheckpoint(checkpoint);
	checkpoint->setBGColor(m_activeBGColor);
	checkpoint->setGroundColor(m_activeGroundColor);
	checkpoint->setActiveEnterEffect(m_activeEnterEffect);

	CCPoint cameraPos = GameManager::sharedState()->getPlayLayer()->getCameraPos();
	if (GameManager::sharedState()->getPlayLayer()->getPlayer()->getFlyMode() || GameManager::sharedState()->getPlayLayer()->getPlayer()->getRollMode())
		cameraPos.y = unk_0x114;
	checkpoint->setCameraPos(cameraPos);
	checkpoint->setIsFlipped(m_isFlipped);

	GameObject* obj = GameObject::create("checkpoint_01_001.png");
	obj->setObjectParent(m_batchNode);
	obj->setObjectKey(44);
	obj->customSetup();
	obj->setStartPos(m_player->getPosition());
	checkpoint->setObject(obj);
	return checkpoint;
}

// 0x1a5050
void PlayLayer::markCheckpoint()
{
	if (!m_player->getIsDead()) {
		CheckpointObject* checkpoint = createCheckpoint();
		storeCheckpoint(checkpoint);
		checkpoint->getObject()->activateObject();
	}
}

// 1.3 @0x13aa68
void PlayLayer::tintGround(ccColor3B color, float duration)
{
	m_ground->getGroundSprite()->stopAllActions();
	unk_0x140->stopActionByTag(3);
	unk_0x144->stopActionByTag(3);
	m_rollGroundBottom->getGroundSprite()->stopActionByTag(3);
	m_rollGroundTop->getGroundSprite()->stopActionByTag(3);
	m_activeGroundColor = color;
	if (duration > 0) {
		m_ground->getGroundSprite()->runAction(CCTintTo::create(duration, color.r, color.g, color.b));
		CCAction* tint = CCTintTo::create(duration, color.r, color.g, color.b);
		tint->setTag(3);
		unk_0x140->runAction(tint);
		tint = CCTintTo::create(duration, color.r, color.g, color.b);
		tint->setTag(3);
		unk_0x144->runAction(tint);
		tint = CCTintTo::create(duration, color.r, color.g, color.b);
		tint->setTag(3);
		m_rollGroundBottom->getGroundSprite()->runAction(tint);
		tint = CCTintTo::create(duration, color.r, color.g, color.b);
		tint->setTag(3);
		m_rollGroundTop->getGroundSprite()->runAction(tint);
	}
	else {
		m_ground->getGroundSprite()->setColor(color);
		unk_0x140->setColor(color);
		unk_0x144->setColor(color);
		m_rollGroundBottom->getGroundSprite()->setColor(color);
		m_rollGroundTop->getGroundSprite()->setColor(color);
	}
}

// 1.3 @0x13abec
void PlayLayer::tintBackground(ccColor3B color, float duration)
{
	m_background->stopAllActions();
	m_activeBGColor = color;
	if (duration > 0)
		m_background->runAction(CCTintTo::create(duration, color.r, color.g, color.b));
	else
		m_background->setColor(color);
}

// 1.3 @0x13ac54
void PlayLayer::loadLastCheckpoint()
{
	if (m_checkpoints->count() == 0)
		return;
	CheckpointObject* checkpoint = (CheckpointObject*)m_checkpoints->lastObject();
	m_cameraPos = checkpoint->getCameraPos();
	m_player->loadFromCheckpoint(checkpoint);
	if (checkpoint->getIsFlipped())
		toggleFlipped(true, true);
	tintBackground(checkpoint->getBGColor(), 0);
	tintGround(checkpoint->getGroundColor(), 0);
	setActiveEnterEffect(checkpoint->getActiveEnterEffect());
}

// 0x1a6300
void PlayLayer::resumeAndRestart()
{
	if (AppDelegate::get()->getPaused()) {
		AppDelegate::get()->setPaused(false);
		onEnter();
		resetLevel();
	}
}

// 0x1a6370
void PlayLayer::togglePracticeMode(bool practice)
{
	if (m_practiceMode == practice)
		return;
	m_practiceMode = practice;
	m_uiLayer->toggleCheckpointsMenu(practice);
	if (practice) {
		SimpleAudioEngine::sharedEngine()->pauseBackgroundMusic();
		SimpleAudioEngine::sharedEngine()->playBackgroundMusic("StayInsideMe.mp3", true);
		return;
	}
	while (m_checkpoints->count())
		removeLastCheckpoint();
	m_cleanReset = true;
	resetLevel();
}

// 0x1a6450
void PlayLayer::fullReset()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_clkTimer = 0;
	m_attempts = 0;
	m_jumps = 0;
	m_cleanReset = true;
	if (m_practiceMode)
		togglePracticeMode(false);
	else
		resetLevel();
	m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x, winSize.height * 0.5f + m_cameraPos.y + 125));
}

// 0x1a6570
void PlayLayer::startGame()
{
	scheduleUpdate();
	m_cleanReset = true;
	m_player->setVisible(true);
	resetLevel();
}

// 0x19b970
void PlayLayer::updateTweenAction(float value, const char* key)
{
	if (std::string(key) == std::string("cTX")) {
		m_cameraPos.x = value;
	}
	else if (std::string(key) == std::string("cTY")) {
		m_cameraPos.y = value;
	}
	else if (std::string(key) == std::string("fTX")) {
		m_flipValue = value;
	}
}

// 1.3 @0x13d608
CCParticleSystemQuad* PlayLayer::createParticle(int objType, const char* file, int zOrder, tCCPositionType positionType)
{
	std::string key = getParticleKey(objType, file, zOrder, positionType);
	if (!m_particles->objectForKey(key.c_str())) {
		CCArray* particles = CCArray::create();
		CCArray* claimed = CCArray::create();
		m_particles->setObject(particles, key.c_str());
		m_particles->setObject(claimed, getParticleKey2(key));
	}

	CCArray* particles = (CCArray*)m_particles->objectForKey(key.c_str());
	CCParticleSystemQuad* particle = NULL;
	if (particles->count() < 20) {
		particle = CCParticleSystemQuad::create(file);
		particle->setTag(zOrder);
		particle->setPositionType(positionType);
		particle->stopSystem();
		particles->addObject(particle);
		m_gameLayer->addChild(particle, zOrder);
	}
	return particle;
}

// 0x19ceb0
CCParticleSystemQuad* PlayLayer::claimParticle(std::string key)
{
	CCArray* particles = (CCArray*)m_particles->objectForKey(key.c_str());
	if (!particles)
		return NULL;

	CCParticleSystemQuad* particle = NULL;
	if (particles->count()) {
		particle = (CCParticleSystemQuad*)particles->lastObject();
		CCArray* claimed = (CCArray*)m_particles->objectForKey(getParticleKey2(key));
		claimed->addObject(particle);
		particles->removeLastObject(true);
		if (!particle->getParent()) {
			m_gameLayer->addChild(particle, particle->getTag());
		}
		particle->setVisible(true);
	}
	return particle;
}

// 0x19d110
void PlayLayer::unclaimParticle(const char* key, CCParticleSystemQuad* particle)
{
	if (!particle)
		return;

	CCArray* particles = (CCArray*)m_particles->objectForKey(key);
	if (!particles)
		return;

	CCArray* claimed = (CCArray*)m_particles->objectForKey(getParticleKey2(key));
	particles->addObject(particle);
	claimed->removeObject(particle, true);
	particle->setVisible(false);
	particle->removeFromParentAndCleanup(false);
}

// 0x19dd60
void PlayLayer::applyEnterEffect(GameObject* obj)
{
	CCPoint realPos = obj->getRealPosition();

	if (obj->getEnterEffect() == 0) {
		obj->setEnterEffect((int)m_activeEnterEffect);
		switch (m_activeEnterEffect) {
		case EnterEffect::unk8:
		case EnterEffect::unk9: {
			CCSize winSize = CCDirector::sharedDirector()->getWinSize();
			float midY = winSize.height * 0.5f + m_cameraPos.y;
			if (m_activeEnterEffect == EnterEffect::unk9) {
				if (realPos.y > midY)
					obj->setEnterAngle(-135);
				else
					obj->setEnterAngle(-45);
			}
			else {
				if (realPos.y > midY)
					obj->setEnterAngle(135);
				else
					obj->setEnterAngle(45);
			}
			break;
		}
		case EnterEffect::unk10:
			obj->setEnterAngle(CCRANDOM_MINUS1_1() * 180);
			break;
		case EnterEffect::unk11:
		case EnterEffect::unk12: {
			CCSize winSize = CCDirector::sharedDirector()->getWinSize();
			float midY = winSize.height * 0.5f + m_cameraPos.y;
			if (realPos.y > midY)
				obj->setEnterAngle(180);
			else
				obj->setEnterAngle(0);
			if (m_activeEnterEffect == EnterEffect::unk12)
				obj->setEnterAngle(obj->getEnterAngle() + 180);
			break;
		}
		default:
			break;
		}
	}

	float mod = getRelativeMod(realPos, 60, 60, 0);

	int effect = obj->getEnterEffect();
	if (effect == 2) {
		if (!obj->getUseAudioScale()) {
			obj->setScaleX(obj->getStartScaleX() * mod);
			obj->setScaleY(obj->getStartScaleY() * mod);
		}
		obj->setPosition(realPos);
	}
	else if (effect == 3) {
		if (!obj->getUseAudioScale()) {
			float scale = (1.0f - mod) * 0.75f + 1.0f;
			obj->setScaleX(obj->getStartScaleX() * scale);
			obj->setScaleY(obj->getStartScaleY() * scale);
		}
		obj->setPosition(realPos);
	}
	else {
		switch (effect) {
		case 4:
			obj->setPosition(realPos + CCPoint(0, (1.0f - mod) * 100));
			break;
		case 5:
			obj->setPosition(realPos + CCPoint(0, (1.0f - mod) * -100));
			break;
		case 6:
			obj->setPosition(realPos + CCPoint((1.0f - mod) * -100, 0));
			break;
		case 7:
			obj->setPosition(realPos + CCPoint((1.0f - mod) * 100, 0));
			break;
		case 8:
		case 9:
		case 10:
		case 11:
		case 12: {
			CCPoint dir = ccpForAngle(CC_DEGREES_TO_RADIANS(obj->getEnterAngle() - 90));
			float dist = (1.0f - mod) * 100;
			obj->setPosition(realPos + CCPoint(dir.x * dist, dir.y * dist));
			break;
		}
		default: // 0, 1 and > 12 (unsigned compare: negative values land here too)
			obj->setPosition(realPos);
			break;
		}
		if (!obj->getUseAudioScale()) {
			obj->setScaleX(obj->getStartScaleX());
			obj->setScaleY(obj->getStartScaleY());
		}
	}

	if (mod == 1.0f || mod == 0.0f) {
		obj->setEnterEffect(0);
	}
}

// 1.3 @0x13bc08
void PlayLayer::levelComplete()
{
	m_endTriggered = true;
	CCLog("YOU WIN!");

	if (!m_testMode && !m_practiceMode)
		m_level->setIsVerified(true);
	else
		CCLog("Test mode, not verified!");

	if (!m_testMode) {
		m_level->savePercentage(100, m_practiceMode);
		if (m_level->getLevelType() == GJLevelType::MainLevel)
			GameManager::sharedState()->reportPercentageForLevel(m_level->getLevelID(), 100, m_practiceMode);

		if (!m_practiceMode && m_level->getLevelType() != GJLevelType::LocalLevel) {
			if (m_level->getStars() > 0 && !GameStatsManager::sharedState()->hasCompletedStarLevel(m_level))
				m_didAwardStars = true;
			GameStatsManager::sharedState()->completedLevel(m_level);
		}
	}

	for (int i = 0; i < 5; i++) {
		runAction(CCSequence::create(CCDelayTime::create(i * 0.05f), CCCallFunc::create(this, callfunc_selector(PlayLayer::spawnCircle)), nullptr));
	}

	CCCircleWave* wave = CCCircleWave::create(10.0f, 250.0f, 0.5f, false);
	wave->setLineWidth(4);
	wave->setColor(m_player->getColor());
	wave->setPosition(m_endObject->getPosition());
	m_gameLayer->addChild(wave, 0);

	if (m_practiceMode) {
		runAction(CCSequence::create(CCDelayTime::create(0.1f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showCompleteText)), nullptr));
	}
	else {
		showCompleteEffect();
	}
}

// 1.3 @0x13b9dc
void PlayLayer::showCompleteEffect()
{
	GameSoundManager::sharedManager()->playEffect("endStart_02.ogg", 1.0f, 0.0f, 1.0f);

	// 1.3 binary: cocos2d-x 2.0.1 CCEGLView::getScreenRight / getScreenTop
	float radius = sqrtf(
		CCDirector::sharedDirector()->getScreenRight() * CCDirector::sharedDirector()->getScreenRight()
		+ (CCDirector::sharedDirector()->getScreenTop() * 0.5f) * (CCDirector::sharedDirector()->getScreenTop() * 0.5f));

	CCLightFlash* flash = CCLightFlash::create();
	m_gameLayer->addChild(flash, 0);
	flash->setFlashP(getParent());
	flash->setFlashZ(100);
	flash->playEffect(m_endObject->getPosition() + CCPoint(30.0f, 0.0f), m_player->getColor(),
		1.0f, 0.0f, 30.0f, 20.0f, radius + 30.0f + 10.0f,
		0.18f, 0.04f, 0.195f, 0.04f, 0.04f,
		-90.0f, 45.0f, 155.0f, 100.0f,
		8, true, false, 0.4f);

	// binary constant is 0x3ff99999 (1.9499999f), one ulp below 1.95f
	shakeCamera(1.9499999f);
	runAction(CCSequence::create(CCDelayTime::create(1.9499999f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showCompleteText)), nullptr));
}

// 1.3 @0x13b31c
void PlayLayer::showCompleteText()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint textPos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 35.0f);

	const char* frameName;
	float scale;
	if (m_practiceMode) {
		scale = 1.0f;
		frameName = "GJ_practiceComplete_001.png";
	}
	else {
		scale = 1.1f;
		frameName = "GJ_levelComplete_001.png";
	}

	CCSprite* text = CCSprite::createWithSpriteFrameName(frameName);
	addChild(text, 15);
	text->setPosition(textPos);
	text->setScale(0.01f);

	CCEaseElasticOut* scaleIn = CCEaseElasticOut::create(CCScaleTo::create(0.66f, scale), 0.6f);
	CCDelayTime* delay = CCDelayTime::create(0.88f);
	CCEaseIn* scaleOut = CCEaseIn::create(CCScaleTo::create(0.22f, 0.01f, 0.01f), 2.0f);
	CCHide* hide = CCHide::create();
	CCCallFunc* remove = CCCallFunc::create(text, callfunc_selector(CCNode::removeMeAndCleanup));
	text->runAction(CCSequence::create(scaleIn, delay, scaleOut, hide, remove, nullptr));

	CCPoint particlePos = text->getPosition();

	CCParticleSystemQuad* particle = CCParticleSystemQuad::create("levelComplete01.plist");
	particle->setAutoRemoveOnFinish(true);
	addChild(particle, 13);
	particle->setPosition(particlePos);
	particle->setStartColor(ccc4FFromccc3B(m_player->getColor()));
	particle->setEndColor(ccc4FFromccc3B(m_player->getColor()));

	CCParticleSystemQuad* particle2 = CCParticleSystemQuad::create("levelComplete01.plist");
	particle2->setAutoRemoveOnFinish(true);
	addChild(particle2, 13);
	particle2->setPosition(particle->getPosition());

	if (!m_practiceMode) {
		// 1.3 binary: cocos2d-x 2.0.1 CCEGLView::getScreenRight
		CCCircleWave* wave = CCCircleWave::create(10.0f, CCDirector::sharedDirector()->getScreenRight(), 0.8f, false);
		wave->setLineWidth(4);
		wave->setColor(m_player->getColor());
		wave->setPosition(m_endObject->getPosition());
		m_gameLayer->addChild(wave, 0);

		CCCircleWave* wave2 = CCCircleWave::create(10.0f, 250.0f, 0.8f, false);
		wave2->setLineWidth(4);
		wave2->setColor(m_player->getColor());
		wave2->setPosition(text->getPosition());
		addChild(wave2, 9);

		for (int i = 0; i < 5; i++) {
			runAction(CCSequence::create(CCDelayTime::create(i * 0.05f), CCCallFunc::create(this, callfunc_selector(PlayLayer::spawnCircle)), nullptr));
		}

		for (int i = 0; i < 10; i++) {
			runAction(CCSequence::create(CCDelayTime::create(i * 0.15f + CCRANDOM_MINUS1_1() * 0.08f), CCCallFunc::create(this, callfunc_selector(PlayLayer::spawnFirework)), nullptr));
		}
	}

	runAction(CCSequence::create(CCDelayTime::create(1.5f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showEndLayer)), nullptr));
}

// 1.3 @0x13b7c0
void PlayLayer::spawnFirework()
{
	ccColor3B color = GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2());
	ccColor3B color2 = GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor());
	ccColor4F particleColor = ccc4FFromccc3B(color2);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float y = CCRANDOM_0_1() * (winSize.height - 50.0f) + 50.0f;
	float x = CCRANDOM_0_1() * (winSize.width - 50.0f) + 50.0f;
	CCPoint pos = CCPoint(x, y);

	CCCircleWave* wave = CCCircleWave::create(10.0f, CCRANDOM_0_1() * 15.0f + 35.0f, 0.5f, true);
	wave->setLineWidth(4);
	wave->setColor(color);
	wave->setPosition(pos);
	addChild(wave, 10);

	CCParticleSystemQuad* particle = CCParticleSystemQuad::create("firework.plist");
	particle->setAutoRemoveOnFinish(true);
	addChild(particle, 13);
	particle->setPosition(pos);
	particle->setStartColor(particleColor);
	particle->setEndColor(particleColor);
}

// 0x19beb0
void PlayLayer::shakeCamera(float duration)
{
	m_shaking = true;
	m_shakeStrength = 3.0f;
	runAction(CCSequence::create(CCDelayTime::create(duration), CCCallFunc::create(this, callfunc_selector(PlayLayer::stopCameraShake)), nullptr));
}

// 1.3 @0x13a808
void PlayLayer::playGravityEffect(bool flipped)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* overlay = CCSprite::create("gravityOverlay.png");
	ccBlendFunc blendFunc = { GL_SRC_ALPHA, GL_ONE };
	overlay->setBlendFunc(blendFunc);
	overlay->setScaleX(winSize.width / overlay->getTextureRect().size.width);
	overlay->setScaleY(2.5f);

	float offset = overlay->getTextureRect().size.height * overlay->getScaleY() * 0.5f;
	CCPoint topPos = CCPoint(winSize.width * 0.5f, winSize.height + offset);
	CCPoint bottomPos = CCPoint(winSize.width * 0.5f, -offset);

	CCPoint startPos;
	CCPoint endPos;
	ccColor3B color;
	if (!flipped) {
		startPos = topPos;
		endPos = bottomPos;
		overlay->setFlipY(true);
		color = ccc3(0, 255, 255);
	}
	else {
		startPos = bottomPos;
		endPos = topPos;
		color = ccc3(255, 255, 0);
	}

	addChild(overlay, 0);
	overlay->setPosition(startPos);
	overlay->setColor(color);

	CCMoveTo* move = CCMoveTo::create(0.4f, endPos);
	overlay->runAction(CCSequence::create(move, CCCallFunc::create(overlay, callfunc_selector(CCNode::removeMeAndCleanup)), nullptr));
}

// 0x1a1260
void PlayLayer::showHint()
{
	m_showingHint = true;
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	float delayTime;
	float scale;
	const char* hintText;
	if (m_level->getLevelID() == 1) {
		scale = 0.7f;
		delayTime = 3.0f;
		hintText = "Tap to jump over the spikes";
	}
	else {
		scale = 0.6f;
		delayTime = 4.0f;
		hintText = "Tap while touching a ring to jump mid air";
	}

	CCLabelBMFont* label = CCLabelBMFont::create(hintText, "bigFont.fnt");
	label->setScale(scale);
	addChild(label, 3);
	label->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 60.0f));
	label->setOpacity(0);

	CCFadeIn* fadeIn = CCFadeIn::create(0.5f);
	CCDelayTime* delay = CCDelayTime::create(delayTime);
	CCFadeOut* fadeOut = CCFadeOut::create(0.5f);
	CCCallFunc* remove = CCCallFunc::create(label, callfunc_selector(CCNode::removeMeAndCleanup));
	label->runAction(CCSequence::create(fadeIn, delay, fadeOut, remove, nullptr));
}

// 0x1a4520
void PlayLayer::resume()
{
	if (!AppDelegate::get()->getPaused()) {
		return;
	}

	AppDelegate::get()->setPaused(false);
	onEnter();
	SimpleAudioEngine::sharedEngine()->resumeAllEffects();

	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode) {
		tryStartRecord();
	}

	if (m_practiceMode) {
		SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
		return;
	}

	if (m_player->getPosition().x > 0.0f) {
		if (SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
			// 1.3 literal 0x439bca41
			SimpleAudioEngine::sharedEngine()->setBackgroundMusicTime(m_player->getPosition().x / 311.580109f);
			SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
		}
		else {
			SimpleAudioEngine::sharedEngine()->playBackgroundMusic(LevelTools::getAudioFileName(m_level->getAudioTrack()), false);
		}
	}
}
