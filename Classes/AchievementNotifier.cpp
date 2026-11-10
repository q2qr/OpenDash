#include "AchievementNotifier.h"
#include "GameSoundManager.h"
USING_NS_CC;

// inlined into sharedState @0x15b557
AchievementNotifier::AchievementNotifier()
{
	m_currentScene = nullptr;
	m_achArray = nullptr;
	m_currentAch = nullptr;
}

AchievementNotifier* AchievementNotifier::sharedState()
{
    static AchievementNotifier* pAchNotifier = NULL;
    if (!pAchNotifier)
    {
        pAchNotifier = new AchievementNotifier();
        pAchNotifier->init();
    }
    
    return pAchNotifier;
}

bool AchievementNotifier::init()
{
	m_achArray = CCArray::create();
	m_achArray->retain();
    return true;
}

// @0x15b6e0
void AchievementNotifier::notifyAchievement(char const* title, char const* description, char const* icon)
{
	m_achArray->addObject(AchievementBar::create(title, description, icon));
	if (!m_currentAch)
		showNextAchievement();
}

// @0x15b5d0
void AchievementNotifier::showNextAchievement()
{
	// file-static counter in the binary: each achievement shown back to back plays a little higher
	static int s_achievementsInRow = 0;
	if (!m_achArray->count())
	{
		s_achievementsInRow = 0;
		return;
	}
	GameSoundManager::sharedManager()->playEffect("achievement_01.ogg", s_achievementsInRow * 0.05f + 1.0f, 0.0f, 0.3f);
	s_achievementsInRow++;
	m_currentAch = static_cast<AchievementBar*>(m_achArray->objectAtIndex(0));
	m_currentAch->retain();
	m_achArray->removeObjectAtIndex(0, true);
	if (m_currentScene)
		m_currentAch->setTargetScene(m_currentScene);
	m_currentAch->show();
}

// @0x15b760
void AchievementNotifier::achievementDisplayFinished()
{
	m_currentAch->removeMeAndCleanup();
	if (m_currentAch)
		m_currentAch->release();
	m_currentAch = nullptr;
	showNextAchievement();
}

// @0x15b7c0
void AchievementNotifier::willSwitchToScene(CCScene* scene)
{
	m_currentScene = scene;
	if (m_currentAch && m_currentAch->getParent() != scene)
	{
		m_currentAch->retain();
		m_currentAch->removeFromParentAndCleanup(false);
		scene->addChild(m_currentAch, 105);
		m_currentAch->release();
	}
}
