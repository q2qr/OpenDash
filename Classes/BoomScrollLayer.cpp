#include "BoomScrollLayer.h"
#include "ExtendedLayer.h"
USING_NS_CC;

// from what i can tell robtop just took CCScrollLayer's code and added more features to it
BoomScrollLayer::BoomScrollLayer()
{
	m_dotsArray = nullptr;
	m_animatingToPage = 0;
	m_touchStartX = 0.0f;
	m_touchSpeed = 0.0f;
	m_looped = false;
	m_dynamicDelegate = nullptr;
	m_pageSetup = nullptr;
	m_dynamicPages = false;
	m_scrollState = 0;
	m_stealingTouch = false;
	m_scrollTouch = nullptr;
	m_actualPages = nullptr;
	m_touchStartTime = 0.0;
	m_internalLayer = nullptr;
	m_scrollArea = CCRectZero;
	m_minTouchSpeed = 0.0f;
	m_touchSpeedFast = 0.0f;
	m_touchSpeedMid = 0.0f;
	m_delegate = nullptr;
	m_movingToPage = false;
	m_onlyShowOnePage = false;
	m_minimumTouchLengthToSlide = 0.0f;
	m_minimumTouchLengthToChangePage = 0.0f;
	m_marginOffset = 0.0f;
	m_stealTouches = false;
	m_showPagesIndicator = false;
	m_currentScreen = 0;
	m_pagesWidthOffset = 0.0f;
	m_pages = nullptr;
}

BoomScrollLayer::~BoomScrollLayer()
{
	CC_SAFE_RELEASE(m_pageSetup);
	CC_SAFE_RELEASE(m_actualPages);
	CC_SAFE_RELEASE(m_dotsArray);
	m_actualPages = nullptr;
}

BoomScrollLayer* BoomScrollLayer::create(cocos2d::CCArray* pages, int offset, bool looped)
{
	return create(pages, offset, looped, nullptr, nullptr);
}

BoomScrollLayer* BoomScrollLayer::create(cocos2d::CCArray* pages, int offset, bool looped, cocos2d::CCArray* pageSetup, DynamicScrollDelegate* delegate)
{
	BoomScrollLayer* ret = new BoomScrollLayer();
	if (ret && ret->init(pages, offset, looped, pageSetup, delegate)) {
		ret->autorelease();
		return ret;
	}

	CC_SAFE_DELETE(ret);
	return nullptr;
}

bool BoomScrollLayer::init(cocos2d::CCArray* pages, int offset, bool looped, cocos2d::CCArray* pageSetup, DynamicScrollDelegate* delegate)
{
	if (!CCLayer::init())
		return false;

	m_internalLayer = ExtendedLayer::create();
	this->addChild(m_internalLayer);

	setObjType(CCObjectType::BoomScrollLayer);
	setTouchEnabled(true);
	setStealTouches(true);
	setMinimumTouchLengthToSlide(40.0f);
	setMinimumTouchLengthToChangePage(100.0f);
	setMarginOffset(WIN_SIZE.width);
	setShowPagesIndicator(true);
	setPagesIndicatorPosition(ccp(getContentSize().width * 0.5f, 60.0f));
	setPagesIndicatorNormalColor(ccc4(150, 150, 150, 255));
	setPagesIndicatorSelectedColor(ccc4(255, 255, 255, 255));
	setScrollArea(CCRectMake(0.0f, 0.0f, WIN_SIZE.width, WIN_SIZE.height));

	m_actualPages = pages;
	m_currentScreen = 0;
	m_pagesWidthOffset = (float)offset;
	m_minTouchSpeed = 0.3f;
	m_touchSpeedMid = 0.4f;
	m_touchSpeedFast = 0.6f;
	pages->retain();

	CCSpriteBatchNode* dots = CCSpriteBatchNode::create("smallDot.png", 29);
	this->addChild(dots, 5);

	this->updatePages();

	m_looped = looped;
	if (looped)
		repositionPagesLooped();

	if (pageSetup)
		setupDynamicScrolling(pageSetup, delegate);

	m_dotsArray = CCArray::create();
	m_dotsArray->retain();

	for (int i = 0; i < getTotalPages(); ++i) {
		CCSprite* dot = CCSprite::create("smallDot.png");
		dots->addChild(dot);
		m_dotsArray->addObject(dot);
	}

	this->schedule(schedule_selector(BoomScrollLayer::updateDots), 0.1f);

	return true;
}

void BoomScrollLayer::visit()
{
	CCNode::visit();
}

void BoomScrollLayer::registerWithTouchDispatcher()
{
	int prio = -138;
	if (CCDirector::sharedDirector()->getTouchDispatcher()->getForcePrio())
		prio = CCDirector::sharedDirector()->getTouchDispatcher()->getTargetPrio() - 1;

	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, prio, false);
}

// seconds, from gettimeofday (1.93; 1.8 used ftime)
static double getTouchTime()
{
	struct timeval t;
	gettimeofday(&t, nullptr);
	return (double)t.tv_sec + (double)((float)t.tv_usec * 1e-06f);
}

bool BoomScrollLayer::ccTouchBegan(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent)
{
	CCPoint touchPoint = pTouch->getLocationInView();
	touchPoint = CCDirector::sharedDirector()->convertToGL(touchPoint);

	if (!m_scrollArea.containsPoint(touchPoint) || m_scrollTouch)
		return false;

	m_scrollTouch = pTouch;
	double time = getTouchTime();
	m_scrollState = 0;
	m_touchStartX = touchPoint.x;
	m_touchStartTime = time;
	return true;
}

void BoomScrollLayer::ccTouchMoved(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent)
{
	if (m_scrollTouch != pTouch)
		return;

	CCPoint touchPoint = pTouch->getLocationInView();
	touchPoint = CCDirector::sharedDirector()->convertToGL(touchPoint);

	if (m_scrollState != 1 && fabsf(touchPoint.x - m_touchStartX) >= m_minimumTouchLengthToSlide) {
		m_internalLayer->stopActionByTag(2);
		m_movingToPage = false;
		m_scrollState = 1;
		m_touchStartX = touchPoint.x;

		if (m_stealTouches)
			cancelAndStoleTouch(pTouch, pEvent);

		if (m_delegate)
			m_delegate->scrollLayerScrollingStarted(this);
	}

	if (m_scrollState == 1) {
		float desiredX = (-m_currentScreen * (getContentSize().width - m_pagesWidthOffset)) + touchPoint.x - m_touchStartX;
		int page = pageNumberForPosition(ccp(desiredX, 0.0f));
		float offset = desiredX - positionForPageWithNumber(page).x;

		if ((page == 0 && offset > 0.0f) || (page == getTotalPages() - 1 && offset < 0.0f))
			offset -= m_marginOffset * offset / WIN_SIZE.width;
		else
			offset = 0.0f;

		m_internalLayer->setPosition(ccp(desiredX - offset, 0.0f));
	}
}

void BoomScrollLayer::ccTouchEnded(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent)
{
	if (m_scrollTouch != pTouch)
		return;

	m_scrollTouch = nullptr;

	CCPoint touchPoint = pTouch->getLocationInView();
	touchPoint = CCDirector::sharedDirector()->convertToGL(touchPoint);

	int selectedPage = m_currentScreen;
	float delta = touchPoint.x - m_touchStartX;
	double time = getTouchTime() - m_touchStartTime;

	if (time == 0.0)
		m_touchSpeed = 1.0f + m_touchSpeedFast;
	else
		m_touchSpeed = (float)((double)fabsf(delta) / time);

	if (fabsf(delta) >= m_minimumTouchLengthToChangePage
		|| (m_touchSpeed > m_minTouchSpeed && fabsf(delta) >= m_minimumTouchLengthToChangePage * 0.25f)) {
		selectedPage = pageNumberForPosition(m_internalLayer->getPosition());
		if (selectedPage == m_currentScreen) {
			if (delta < 0.0f && (m_looped || selectedPage < getTotalPages() - 1))
				selectedPage++;
			else if (delta > 0.0f && (m_looped || selectedPage > 0))
				selectedPage--;
		}
	}

	moveToPage(selectedPage);
}

void BoomScrollLayer::ccTouchCancelled(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent)
{
	if (!m_stealingTouch && m_scrollTouch == pTouch) {
		m_scrollTouch = nullptr;
		selectPage(m_currentScreen);
	}
}

void BoomScrollLayer::claimTouch(cocos2d::CCTouch* pTouch)
{
	CCTargetedTouchHandler* handler = (CCTargetedTouchHandler*)CCDirector::sharedDirector()->getTouchDispatcher()->findHandler(this);
	if (!handler->getClaimedTouches()->containsObject(pTouch))
		handler->getClaimedTouches()->addObject(pTouch);
}

void BoomScrollLayer::cancelAndStoleTouch(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent)
{
	CCSet* set = new CCSet();
	set->addObject(pTouch);
	set->autorelease();

	m_stealingTouch = true;
	CCDirector::sharedDirector()->getTouchDispatcher()->touchesCancelled(set, pEvent);
	m_stealingTouch = false;

	claimTouch(pTouch);
}

void BoomScrollLayer::updateDots(float dt)
{
	if (!m_dotsArray)
		return;

	int totalPages = getTotalPages();
	float indicatorX = m_pagesIndicatorPosition.x;
	int pageNum = pageNumberForPosition(m_internalLayer->getPosition());

	if (m_looped)
		pageNum = getRelativePageForNum(pageNum);

	for (int i = 0; i < totalPages; ++i) {
		if ((unsigned int)i < m_dotsArray->count()) {
			CCSprite* dot = (CCSprite*)m_dotsArray->objectAtIndex(i);
			dot->setPosition(ccp(indicatorX + (i - (totalPages - 1.0f) * 0.5f) * 16.0f, m_pagesIndicatorPosition.y));

			if (i == pageNum)
				dot->setColor(ccWHITE);
			else
				dot->setColor(ccGRAY);
			dot->setVisible(m_showPagesIndicator);
		}
	}
}

void BoomScrollLayer::updatePages()
{
	for (unsigned int i = 0; i < m_actualPages->count(); ++i) {
		CCLayer* page = (CCLayer*)m_actualPages->objectAtIndex(i);
		page->setAnchorPoint(ccp(0.0f, 0.0f));
		page->setContentSize(WIN_SIZE);
		page->setPosition(ccp(i * (getContentSize().width - getPagesWidthOffset()), 0.0f));

		if (!page->getParent())
			m_internalLayer->addChild(page);
	}
}

void BoomScrollLayer::togglePageIndicators(bool visible)
{
	if (!m_dotsArray)
		return;

	for (unsigned int i = 0; i < m_dotsArray->count(); ++i)
		((CCNode*)m_dotsArray->objectAtIndex(i))->setVisible(visible);
}

void BoomScrollLayer::quickUpdate()
{
	if (m_movingToPage) {
		m_movingToPage = false;
		m_internalLayer->stopActionByTag(2);
		m_internalLayer->setPosition(m_targetPos);
		moveToPageEnded();
	}
}

void BoomScrollLayer::moveToPage(int page)
{
	if (!m_looped && (page < 0 || page >= getTotalPages()))
		return;

	m_movingToPage = true;
	m_targetPos = positionForPageWithNumber(page);
	m_internalLayer->stopActionByTag(2);

	float speed;
	if (m_touchSpeed > m_touchSpeedFast)
		speed = 0.4f;
	else if (m_touchSpeed > m_touchSpeedMid)
		speed = 0.6f;
	else
		speed = 0.8f;

	m_touchSpeed = 0.0f;

	CCSequence* sequence = CCSequence::create(
		CCEaseElasticOut::create(CCMoveTo::create(speed * 1.2f, m_targetPos), 0.5f),
		CCCallFunc::create(this, callfunc_selector(BoomScrollLayer::moveToPageEnded)),
		nullptr);
	m_internalLayer->runAction(sequence);
	sequence->setTag(2);

	m_currentScreen = page;

	if (m_looped)
		repositionPagesLooped();
}

void BoomScrollLayer::instantMoveToPage(int page)
{
	if (!m_looped && (page < 0 || page >= getTotalPages()))
		return;

	m_internalLayer->stopActionByTag(2);
	m_movingToPage = false;
	m_internalLayer->setPosition(positionForPageWithNumber(page));
	m_currentScreen = page;

	if (m_looped)
		repositionPagesLooped();

	moveToPageEnded();
}

void BoomScrollLayer::moveToPageEnded()
{
	if (m_animatingToPage != m_currentScreen && m_delegate)
		m_delegate->scrollLayerScrolledToPage(this, m_currentScreen);

	m_internalLayer->stopActionByTag(2);
	int page = pageNumberForPosition(m_internalLayer->getPosition());
	m_currentScreen = page;
	m_animatingToPage = page;
	updateDots(0.0f);
}

void BoomScrollLayer::selectPage(int page)
{
	if (page < 0 || page >= getTotalPages())
		return;

	m_internalLayer->setPosition(positionForPageWithNumber(page));
	m_animatingToPage = m_currentScreen;
	m_currentScreen = page;
}

void BoomScrollLayer::setupDynamicScrolling(cocos2d::CCArray* setup, DynamicScrollDelegate* delegate)
{
	m_dynamicDelegate = delegate;
	if (m_pageSetup)
		m_pageSetup->release();

	m_pageSetup = setup;
	setup->retain();
	m_dynamicPages = true;

	((CCNode*)m_actualPages->lastObject())->setPosition(getRelativePosForPage(-1));
	((CCNode*)m_actualPages->objectAtIndex(0))->setPosition(getRelativePosForPage(0));
	((CCNode*)m_actualPages->objectAtIndex(1))->setPosition(getRelativePosForPage(1));

	m_dynamicDelegate->updatePageWithObject(m_actualPages->lastObject(), m_pageSetup->lastObject());
	m_dynamicDelegate->updatePageWithObject(m_actualPages->objectAtIndex(0), m_pageSetup->objectAtIndex(0));
	m_dynamicDelegate->updatePageWithObject(m_actualPages->objectAtIndex(1), m_pageSetup->objectAtIndex(1));

	if (m_pageSetup->count() <= 2) {
		m_dynamicPages = false;
		m_looped = false;

		while (m_actualPages->count() > setup->count()) {
			CCNode* last = (CCNode*)m_actualPages->lastObject();
			m_actualPages->removeLastObject(true);
			last->removeMeAndCleanup();
		}
	}
}

void BoomScrollLayer::setDotScale(float scale)
{
	for (unsigned int i = 0; i < m_dotsArray->count(); ++i)
		((CCNode*)m_dotsArray->objectAtIndex(i))->setScale(scale);
}

CCPoint BoomScrollLayer::positionForPageWithNumber(int page)
{
	return ccp((float)-page * (getContentSize().width - m_pagesWidthOffset), 0.0f);
}

CCPoint BoomScrollLayer::getRelativePosForPage(int page)
{
	return ccp((float)page * (getContentSize().width - m_pagesWidthOffset), 0.0f);
}

void BoomScrollLayer::repositionPagesLooped()
{
	int curPage = getRelativePageForNum(m_currentScreen);
	int prevPage = getRelativePageForNum(m_currentScreen - 1);
	int nextPage = getRelativePageForNum(m_currentScreen + 1);

	int prevIdx = prevPage;
	int nextIdx = nextPage;

	if (m_dynamicPages) {
		getPage(m_currentScreen)->setPosition(getRelativePosForPage(m_currentScreen));
		prevIdx = m_currentScreen - 1;
		nextIdx = m_currentScreen + 1;
	}

	getPage(prevIdx)->setPosition(getRelativePosForPage(m_currentScreen - 1));
	getPage(nextIdx)->setPosition(getRelativePosForPage(m_currentScreen + 1));

	for (unsigned int i = 0; i < m_actualPages->count(); ++i)
		((CCNode*)m_actualPages->objectAtIndex(i))->setVisible(false);

	CCLayer* cur;
	CCLayer* prev;
	CCLayer* next;
	if (m_dynamicPages) {
		cur = getPage(m_currentScreen);
		prev = getPage(m_currentScreen - 1);
		next = getPage(m_currentScreen + 1);
		m_dynamicDelegate->updatePageWithObject(cur, m_pageSetup->objectAtIndex(curPage));
		m_dynamicDelegate->updatePageWithObject(prev, m_pageSetup->objectAtIndex(prevPage));
		m_dynamicDelegate->updatePageWithObject(next, m_pageSetup->objectAtIndex(nextPage));
	} else {
		cur = getPage(curPage);
		prev = getPage(prevIdx);
		next = getPage(nextIdx);
	}

	cur->setVisible(true);
	prev->setVisible(!m_onlyShowOnePage);
	next->setVisible(!m_onlyShowOnePage);

}

void BoomScrollLayer::setPagesIndicatorPosition(CCPoint position)
{
	m_pagesIndicatorPosition = position;
	updateDots(0.0f);
}

int BoomScrollLayer::getTotalPages()
{
	if (m_dynamicPages)
		return m_pageSetup->count();

	return m_actualPages->count();
}

// the binary ignores pos and always reads the internal layer's position
int BoomScrollLayer::pageNumberForPosition(CCPoint pos)
{
	float pageFloat = -m_internalLayer->getPosition().x / (getContentSize().width - m_pagesWidthOffset);
	int pageNumber = (int)ceilf(pageFloat);
	if ((float)pageNumber - pageFloat >= 0.5f)
		pageNumber--;

	if (!m_looped) {
		pageNumber = MAX(0, pageNumber);
		pageNumber = MIN(getTotalPages() - 1, pageNumber);
	}

	return pageNumber;
}

int BoomScrollLayer::getRelativePageForNum(int page)
{
	int pages = getTotalPages();
	if (page > 0)
		return page % pages;

	while (page < 0)
		page += pages;

	return page;
}

CCLayer* BoomScrollLayer::getPage(int page)
{
	if (m_dynamicPages) {
		int totalPgs = m_actualPages->count();
		if (page > 0)
			page %= totalPgs;
		else
			while (page < 0)
				page += totalPgs;
	}

	return (CCLayer*)m_actualPages->objectAtIndex(page);
}

// Dynamic Pages Control

void BoomScrollLayer::addPage(CCLayer* aPage)
{
	addPage(aPage, m_actualPages->count());
}

void BoomScrollLayer::addPage(CCLayer* aPage, int pageNumber)
{
	if ((unsigned int)pageNumber > m_actualPages->count())
		pageNumber = m_actualPages->count();
	pageNumber = MAX(pageNumber, 0);

	m_actualPages->insertObject(aPage, pageNumber);

	updatePages();
	moveToPage(m_currentScreen);
}

void BoomScrollLayer::removePage(CCLayer* aPage)
{
	m_actualPages->removeObject(aPage, true);
	this->removeChild(aPage, true);

	updatePages();

	m_animatingToPage = m_currentScreen;
	if ((unsigned int)m_currentScreen > m_actualPages->count() - 1)
		m_currentScreen = m_actualPages->count() - 1;

	moveToPage(m_currentScreen);
}

void BoomScrollLayer::removePageWithNumber(int page)
{
	if (page >= 0 && (unsigned int)page < m_actualPages->count())
		removePage((CCLayer*)m_actualPages->objectAtIndex(page));
}
