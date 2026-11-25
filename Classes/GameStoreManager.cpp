#include "GameStoreManager.h"
#include "StoreToolbox.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "AppDelegate.h"
#include "FLAlertLayer.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

static GameStoreManager* s_sharedGameStoreManager = NULL;

// inlined into sharedState (0x1745e0)
GameStoreManager::GameStoreManager()
{
	m_categories = NULL;
	m_storeData = NULL;
	m_unk0xf8 = NULL;
	m_shopItems = NULL;
}

// 0x1744d0
GameStoreManager::~GameStoreManager()
{
	s_sharedGameStoreManager = NULL;
	CC_SAFE_RELEASE(m_storeData);
	CC_SAFE_RELEASE(m_categories);
}

// 0x1745e0
GameStoreManager* GameStoreManager::sharedState()
{
	if (!s_sharedGameStoreManager) {
		s_sharedGameStoreManager = new GameStoreManager();
		s_sharedGameStoreManager->init();
	}
	return s_sharedGameStoreManager;
}

// 0x174490
bool GameStoreManager::init()
{
	CCLog("GameStoreManager loaded");
	m_saveFile = "CCGameStore.dat";
	return true;
}

// 0x174460
void GameStoreManager::setup()
{
	GManager::setup();
}

// 0x174350
void GameStoreManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("storeData", m_storeData);
}

// 0x1743c0
void GameStoreManager::dataLoaded(DS_Dictionary* dict)
{
	m_storeData = dict->getDictForKey("storeData");
	m_storeData->retain();
}

// 0x174390
void GameStoreManager::firstLoad()
{
	m_storeData = CCDictionary::create();
	m_storeData->retain();
}

// 0x1746b0
CCArray* GameStoreManager::getShopCategories()
{
	return CCArray::create(CCString::create("1"), CCString::create("2"), CCString::create("3"), CCString::create("4"), NULL);
}

// 0x174d60
void GameStoreManager::sortCategories()
{
	m_categories = CCDictionary::create();
	m_categories->retain();

	CCArray* categories = getShopCategories();
	for (unsigned int i = 0; i < categories->count(); i++) {
		const char* category = static_cast<CCString*>(categories->objectAtIndex(i))->getCString();
		m_categories->setObject(getCategory(category), category);
	}
}

// 0x174400 (local qsort comparator, unnamed in the binary)
static int shopKeyCompare(const void* a, const void* b)
{
	return strcmp((*(CCString**)a)->getCString(), (*(CCString**)b)->getCString());
}

// 0x174a80
CCArray* GameStoreManager::getCategory(char const* category)
{
	CCArray* items = CCArray::create();
	CCArray* keys = m_shopItems->allKeys();
	qsort(keys->data->arr, keys->data->num, sizeof(CCObject*), shopKeyCompare);

	for (unsigned int i = 0; i < keys->count(); i++) {
		CCDictionary* item = static_cast<CCDictionary*>(m_shopItems->objectForKey(static_cast<CCString*>(keys->objectAtIndex(i))->getCString()));
		// the binary reads "category" before the null check on item
		const char* itemCategory = static_cast<CCString*>(item->objectForKey("category"))->getCString();
		if (item && std::string(itemCategory) == std::string(category))
			items->addObject(item);
	}
	return items;
}

// 0x175240
CCArray* GameStoreManager::getAllItemsForCategory(char const* category)
{
	return static_cast<CCArray*>(m_categories->objectForKey(category));
}

// 0x1752f0
CCDictionary* GameStoreManager::dictForFeatureID(char const* featureID)
{
	return static_cast<CCDictionary*>(m_shopItems->objectForKey(featureID));
}

// 0x1753a0
int GameStoreManager::countForItem(char const* item)
{
	CCString* count = static_cast<CCString*>(m_storeData->objectForKey(item));
	if (count)
		return count->intValue();
	return 0;
}

// 0x175440
bool GameStoreManager::consumeItem(char const* item)
{
	int count = countForItem(item);
	if (count <= 0)
		return false;
	m_storeData->setObject(CCString::createWithFormat("%i", count - 1), item);
	return true;
}

// 0x175530
void GameStoreManager::setCount(int count, char const* item)
{
	m_storeData->setObject(CCString::createWithFormat("%i", count), item);
}

// 0x1755e0
void GameStoreManager::addCount(int amount, char const* item)
{
	setCount(countForItem(item) + amount, item);
}

// 0x175640
bool GameStoreManager::isFeatureUnlocked(char const* featureID)
{
	CCString* unlocked = static_cast<CCString*>(m_storeData->objectForKey(featureID));
	if (unlocked)
		return unlocked->boolValue();
	return false;
}

// 0x175740
void GameStoreManager::unlockFeature(char const* featureID)
{
	if (isFeatureUnlocked(featureID))
		return;
	m_storeData->setObject(CCString::createWithFormat("%i", 1), featureID);
	eventUnlockFeature(featureID);
}

// 0x175710
void GameStoreManager::eventUnlockFeature(char const* featureID)
{
	GameManager::sharedState()->eventUnlockFeature(featureID);
}

// 0x175a90
bool GameStoreManager::isBillingSupported()
{
	return StoreToolbox::isBillingSupported();
}

// 0x175830
void GameStoreManager::purchaseItem(char const* item)
{
	if (AppDelegate::get()->getIsIOS())
		AppDelegate::get()->showLoadingCircle(true, true, true);
	StoreToolbox::purchaseItem(item);
}

// 0x1756e0
bool GameStoreManager::purchaseFeature(char const* featureID, int price)
{
	// always returns false in the binary
	if (isFeatureUnlocked(featureID))
		CCLog("Feature is already unlocked!");
	return false;
}

// 0x1748f0 (always returns false in the binary)
bool GameStoreManager::purchaseConsumable(char const* item, int price, int amount)
{
	return false;
}

// 0x1748d0
void GameStoreManager::restorePurchases()
{
	StoreToolbox::restorePurchases();
}

// 0x175860 (called from Java_com_customRobTop_JniToCpp_itemPurchased)
void GameStoreManager::itemPurchased(char const* item)
{
	AppDelegate::get()->hideLoadingCircle();
	CCLog("IAP GStore Item Purchased: %s", item);
	unlockFeature(item);
	GameManager::sharedState()->itemPurchased(item);
}

// 0x175920 (called from Java_com_customRobTop_JniToCpp_itemPurchaseFailed)
void GameStoreManager::itemPurchaseFailed(char const* item)
{
	AppDelegate::get()->hideLoadingCircle();
	CCLog("IAP GStore Failed: %s", item);
}

// 0x175950 (called from Java_com_customRobTop_JniToCpp_itemRefunded)
void GameStoreManager::itemRefunded(char const* item)
{
	AppDelegate::get()->hideLoadingCircle();
	m_storeData->removeObjectForKey(item);
}

// 0x174910
void GameStoreManager::displayItemRestore(bool premium, bool mysteryMachine)
{
	std::string items = "";
	if (premium) {
		if (mysteryMachine)
			items = "<cg>Premium</c> & <cg>Mystery Machine</c>";
		else
			items = "<cg>Premium</c>";
	}
	else if (mysteryMachine) {
		items = "<cg>Mystery Machine</c>";
	}

	FLAlertLayer::create(NULL, "Items Restored!", CCString::createWithFormat("You have unlocked %s!", items.c_str())->getCString(), "OK", NULL)->show();
}

// 0x175a60 (lookup table at 0x5fade4)
int GameStoreManager::boughtGold(int gold)
{
	switch (gold) {
	case 1: return 3000;
	case 2: return 7500;
	case 3: return 14000;
	case 4: return 35000;
	case 5: return 140000;
	default: return -1;
	}
}

// 0x174900 (empty in the binary)
void GameStoreManager::playBuySound()
{
}

// 0x175cb0
void GameStoreManager::claimItems(char const* url)
{
	if (!GameToolbox::doWeHaveInternet())
		return;

	AppDelegate::get()->showLoadingCircle(true, true, true);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(url);
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameStoreManager::onClaimItemsCompleted));

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("udid=%s&secret=%s", PlatformToolbox::getUniqueUserID().c_str(), secret)->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag("POST test");
	CCHttpClient::getInstance()->send(request);
	request->release();
}

// 0x174ec0
void GameStoreManager::onClaimItemsCompleted(CCNode* sender, void* data)
{
	AppDelegate::get()->hideLoadingCircle();

	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	if (!response) {
		displayGoldError();
		return;
	}

	char statusString[64] = {};
	sprintf(statusString, "HTTP Status Code: %d, tag = %s", response->getResponseCode(), response->getHttpRequest()->getTag());

	if (!response->isSucceed()) {
		displayGoldError();
		return;
	}

	std::vector<char>* buffer = response->getResponseData();
	std::string responseStr(buffer->begin(), buffer->end());
	if (responseStr.length() == 0 || responseStr == std::string("-1")) {
		displayGoldError();
		return;
	}

	GameManager::sharedState()->claimItemsResponse(responseStr);
}

// 0x174e60
void GameStoreManager::displayGoldError()
{
	AppDelegate::get()->hideLoadingCircle();
	FLAlertLayer::create(NULL, "Nothing Found", "No issue for this device has been registered!", "OK", NULL)->show();
}
