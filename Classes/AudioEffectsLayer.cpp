#include "AudioEffectsLayer.h"
#include "GameManager.h"
#include "PlayLayer.h"
USING_NS_CC;

AudioEffectsLayer::AudioEffectsLayer()
{
	m_batchNode = NULL;
	m_audioArray = NULL;
	m_remainingArray = NULL;
	m_audioTime = 0;
	m_targetScale = 0;
	m_goingDown = false;
	m_audioScale = 0;
	m_rainActive = false;
}

AudioEffectsLayer::~AudioEffectsLayer()
{
	CC_SAFE_RELEASE(m_audioArray);
	CC_SAFE_RELEASE(m_remainingArray);
}

AudioEffectsLayer* AudioEffectsLayer::create(std::string audioString)
{
	AudioEffectsLayer* pRet = new AudioEffectsLayer();
	if (pRet && pRet->init(audioString)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool AudioEffectsLayer::init(std::string audioString)
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 0)))
		return false;

	// split on ';' (inlined in the binary; empty tokens are kept unless at the very end)
	std::string str = audioString.c_str();
	CCArray* values = CCArray::create();
	size_t start = 0;
	size_t pos = str.find(";", 0, 1);
	while (true) {
		std::string token = str.substr(start, pos - start);
		if (!token.empty() || start != str.length())
			values->addObject(CCString::create(token));
		if (pos == std::string::npos)
			break;
		start = pos + 1;
		pos = str.find(";", start, 1);
	}

	m_audioArray = values;
	m_audioArray->retain();
	this->resetAudioVars();

	CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet.png");
	// 1.3 binary: cocos2d-x 2.0.1 CCSpriteBatchNode::create(CCTexture2D*, unsigned int)
	m_batchNode = CCSpriteBatchNode::createWithTexture(texture, 29);
	this->addChild(m_batchNode);
	ccBlendFunc blendFunc = { GL_SRC_ALPHA, GL_ONE };
	m_batchNode->setBlendFunc(blendFunc);

	// 1.3 fetches the win size here and never uses it
	CCDirector::sharedDirector()->getWinSize();
	m_audioScale = 0.1f;
	return true;
}

void AudioEffectsLayer::audioStep(float dt)
{
	m_audioTime += dt;
	if (!m_remainingArray || !m_remainingArray->count())
		return;

	float time = static_cast<CCString*>(m_remainingArray->objectAtIndex(0))->floatValue();
	if (m_audioTime > time) {
		float value = static_cast<CCString*>(m_remainingArray->objectAtIndex(1))->floatValue();
		m_remainingArray->removeObjectAtIndex(0, true);
		m_remainingArray->removeObjectAtIndex(0, true);
		if (!GameManager::sharedState()->getPlayLayer()->getPracticeMode())
			this->triggerEffect(value);
	}
}

void AudioEffectsLayer::resetAudioVars()
{
	if (m_remainingArray) {
		m_remainingArray->removeAllObjects();
		m_remainingArray->release();
		m_remainingArray = NULL;
	}
	// 1.3 binary: cocos2d-x 2.0.1 CCArray::create(CCArray*)
	m_remainingArray = CCArray::createWithArray(m_audioArray);
	m_remainingArray->retain();
	m_audioTime = 0.0f;
}

// 1.3 @0x170c80
void AudioEffectsLayer::triggerEffect(float value)
{
	// 1.3 fetches the win size here and never uses it
	CCDirector::sharedDirector()->getWinSize();

	if (value == 1.0f)
		value = 4.0f;
	else if (value == 0.9f)
		value = 3.0f;
	else if (value == 0.8f)
		value = 2.5f;

	float target = value * 0.2f + m_audioScale;
	if (!(target < 1.1f))
		target = 1.1f;
	if (!m_goingDown && !(target >= m_targetScale))
		return;

	m_targetScale = target;
	m_goingDown = false;
	this->stopActionByTag(0);

	CCActionTween* up = CCActionTween::create(0.05f, "audioScale", m_audioScale, target);
	CCActionTween* down = CCActionTween::create(0.2f, "audioScale", target, 0.1f);
	CCSequence* seq = CCSequence::create(up, down,
		CCCallFunc::create(this, callfunc_selector(AudioEffectsLayer::goingDown)), NULL);
	seq->setTag(0);
	this->runAction(seq);
}

void AudioEffectsLayer::goingDown()
{
	m_goingDown = true;
}

void AudioEffectsLayer::updateTweenAction(float value, const char* key)
{
	if (std::string(key) == std::string("audioScale"))
		m_audioScale = value;
}

void AudioEffectsLayer::draw()
{
}

CCSprite* AudioEffectsLayer::getBGSquare()
{
	int idx = static_cast<int>(roundf(CCRANDOM_0_1() * 14.0f));
	CCPoint pos;
	float size;
	switch (idx) {
	case 0: pos = CCPoint(60.0f, 60.0f); size = 120.0f; break;
	case 1: pos = CCPoint(170.0f, 40.0f); size = 80.0f; break;
	case 2: pos = CCPoint(280.0f, 60.0f); size = 120.0f; break;
	case 3: pos = CCPoint(430.0f, 77.0f); size = 150.0f; break;
	case 4: pos = CCPoint(25.0f, 150.0f); size = 50.0f; break;
	case 5: pos = CCPoint(90.0f, 150.0f); size = 50.0f; break;
	case 6: pos = CCPoint(170.0f, 380.0f); size = 80.0f; break;
	case 7: pos = CCPoint(280.0f, 177.0f); size = 110.0f; break;
	case 8: pos = CCPoint(360.0f, 186.0f); size = 30.0f; break;
	case 9: pos = CCPoint(360.0f, 230.0f); size = 30.0f; break;
	case 10: pos = CCPoint(446.0f, 230.0f); size = 118.0f; break;
	case 11: pos = CCPoint(40.0f, 234.0f); size = 82.0f; break;
	case 12: pos = CCPoint(150.0f, 250.0f); size = 117.0f; break;
	case 13: pos = CCPoint(300.0f, 325.0f); size = 153.0f; break;
	// the binary's size table holds 0 for this case
	case 14: pos = CCPoint(0.0f, 177.0f); size = 0.0f; break;
	default: pos = CCPoint(0.0f, 0.0f); size = 10.0f; break;
	}

	CCSprite* square = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	square->setPosition(pos);
	square->setScale(size / square->getTextureRect().size.width);
	return square;
}
