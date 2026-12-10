#include "SimpleObject.h"
USING_NS_CC;

// @0x3dca00
SimpleObject::~SimpleObject() {
}

// @0x3dec90
SimpleObject* SimpleObject::create() {
	SimpleObject* obj = new SimpleObject();
	if (obj->init()) {
		obj->autorelease();
		return obj;
	}
	delete obj;
	return nullptr;
}

// @0x3dec80
bool SimpleObject::init() {
	return true;
}
