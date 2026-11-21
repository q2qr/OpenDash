#ifndef __GeometryDash__GameStoreManager__
#define __GeometryDash__GameStoreManager__

#include "cocos2d.h"
#include "GManager.h"

// size 0x100 (GameStoreManager::sharedState 0x1745e0)
class GameStoreManager : public GManager {
public:
	GameStoreManager();
	virtual ~GameStoreManager();
	static GameStoreManager* sharedState();
	virtual bool init();
	virtual void setup();
	virtual void encodeDataTo(DS_Dictionary* dict);
	virtual void dataLoaded(DS_Dictionary* dict);
	virtual void firstLoad();

	cocos2d::CCArray* getShopCategories();
	void sortCategories();
	cocos2d::CCArray* getCategory(char const* category);
	cocos2d::CCArray* getAllItemsForCategory(char const* category);
	cocos2d::CCDictionary* dictForFeatureID(char const* featureID);

	int countForItem(char const* item);
	bool consumeItem(char const* item);
	void setCount(int count, char const* item);
	void addCount(int amount, char const* item);
	bool isFeatureUnlocked(char const* featureID);
	void unlockFeature(char const* featureID);
	void eventUnlockFeature(char const* featureID);

	bool isBillingSupported();
	void purchaseItem(char const* item);
	bool purchaseFeature(char const* featureID, int price);
	bool purchaseConsumable(char const* item, int price, int amount);
	void restorePurchases();
	void itemPurchased(char const* item);
	void itemPurchaseFailed(char const* item);
	void itemRefunded(char const* item);
	void displayItemRestore(bool premium, bool mysteryMachine);
	int boughtGold(int gold);
	void playBuySound();

	void claimItems(char const* url);
	void onClaimItemsCompleted(cocos2d::CCNode* sender, void* data);
	void displayGoldError();

	cocos2d::CCDictionary* m_categories; // 0xf0 (category -> CCArray of item dicts, built by sortCategories)
	cocos2d::CCDictionary* m_storeData; // 0xf4 (saved as "storeData")
	void* m_unk0xf8; // 0xf8 TODO: only zeroed by the inlined ctor in sharedState, never read; type unknown
	CC_SYNTHESIZE_READONLY(cocos2d::CCDictionary*, m_shopItems, ShopItems); // 0xfc (never assigned in 1.71 besides the ctor)
};

#endif /* defined(__GeometryDash__GameStoreManager__) */
