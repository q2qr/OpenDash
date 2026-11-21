#ifndef __GeometryDash__StoreToolbox__
#define __GeometryDash__StoreToolbox__

#include "cocos2d.h"

class StoreToolbox {
public:
	static void setupStore();
	static void doICheck();
	static void restorePurchases();
	static void purchaseItem(char const* item);
	static bool isBillingSupported();
};

#endif /* defined(__GeometryDash__StoreToolbox__) */
