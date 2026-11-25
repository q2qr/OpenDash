#include "ObjectToolbox.h"
#include "GameLevelManager.h"
USING_NS_CC;

// thank you smjs for that reddit post: https://www.reddit.com/r/geometrydash/comments/s80t96/how_50_of_gd_is_duplicate_code/
#define CREATE_OBJ(filename, index) \
	key = CCString::createWithFormat("%i", index); \
	ObjectToolbox::m_objects->setObject(key, filename); \
	ObjectToolbox::m_keys->setObject(CCString::create(filename), index);

// the whole macro mess makes this function expand to around 2,800 lines in the end of it all
bool ObjectToolbox::init()
{
	m_objects = CCDictionary::create();
	m_objects->retain();

	m_keys = CCDictionary::create();
	m_keys->retain();

	CCString* key;
	// all 80 entries, in order, from the 1.3 ObjectToolbox::init @0x183158
#pragma region Objects
	CREATE_OBJ("square_01_001.png", 1);
	CREATE_OBJ("square_02_001.png", 2);
	CREATE_OBJ("square_03_001.png", 3);
	CREATE_OBJ("square_04_001.png", 4);
	CREATE_OBJ("square_05_001.png", 5);
	CREATE_OBJ("square_06_001.png", 6);
	CREATE_OBJ("square_07_001.png", 7);
	CREATE_OBJ("square_08_001.png", 83);
	CREATE_OBJ("spike_01_001.png", 8);
	CREATE_OBJ("spike_02_001.png", 39);
	CREATE_OBJ("portal_01_front_001.png", 10);
	CREATE_OBJ("portal_02_front_001.png", 11);
	CREATE_OBJ("portal_03_front_001.png", 12);
	CREATE_OBJ("portal_04_front_001.png", 13);
	CREATE_OBJ("portal_05_front_001.png", 45);
	CREATE_OBJ("portal_06_front_001.png", 46);
	CREATE_OBJ("portal_07_front_001.png", 47);
	CREATE_OBJ("pit_01_001.png", 9);
	CREATE_OBJ("d_spikes_01_001.png", 18);
	CREATE_OBJ("d_spikes_02_001.png", 19);
	CREATE_OBJ("d_spikes_03_001.png", 20);
	CREATE_OBJ("d_spikes_04_001.png", 21);
	CREATE_OBJ("rod_01_001.png", 15);
	CREATE_OBJ("rod_02_001.png", 16);
	CREATE_OBJ("rod_03_001.png", 17);
	CREATE_OBJ("edit_eeNoneBtn_001.png", 22);
	CREATE_OBJ("edit_eeFBBtn_001.png", 23);
	CREATE_OBJ("edit_eeFTBtn_001.png", 24);
	CREATE_OBJ("edit_eeFLBtn_001.png", 25);
	CREATE_OBJ("edit_eeFRBtn_001.png", 26);
	CREATE_OBJ("edit_eeSUBtn_001.png", 27);
	CREATE_OBJ("edit_eeSDBtn_001.png", 28);
	CREATE_OBJ("edit_eTintBGBtn_001.png", 29);
	CREATE_OBJ("edit_eTintGBtn_001.png", 30);
	CREATE_OBJ("edit_eStartPosBtn_001.png", 31);
	CREATE_OBJ("edit_eLevelEndBtn_001.png", 34);
	CREATE_OBJ("edit_eBGEOn_001.png", 42);
	CREATE_OBJ("edit_eBGEOff_001.png", 43);
	CREATE_OBJ("edit_eGhostEBtn_001.png", 32);
	CREATE_OBJ("edit_eGhostDBtn_001.png", 33);
	CREATE_OBJ("bump_01_001.png", 35);
	CREATE_OBJ("ring_01_001.png", 36);
	CREATE_OBJ("plank_01_001.png", 40);
	CREATE_OBJ("chain_01_001.png", 41);
	CREATE_OBJ("d_cloud_01_001.png", 48);
	CREATE_OBJ("d_cloud_02_001.png", 49);
	CREATE_OBJ("d_ball_01_001.png", 50);
	CREATE_OBJ("d_ball_02_001.png", 51);
	CREATE_OBJ("d_ball_03_001.png", 52);
	CREATE_OBJ("d_ball_04_001.png", 53);
	CREATE_OBJ("d_ball_05_001.png", 54);
	CREATE_OBJ("d_ball_06_001.png", 60);
	CREATE_OBJ("edit_eeFABtn_001.png", 55);
	CREATE_OBJ("edit_eeFALBtn_001.png", 56);
	CREATE_OBJ("edit_eeFARBtn_001.png", 57);
	CREATE_OBJ("edit_eeFRHBtn_001.png", 58);
	CREATE_OBJ("edit_eeFRHInvBtn_001.png", 59);
	CREATE_OBJ("pit_04_001.png", 61);
	CREATE_OBJ("square_b_01_001.png", 62);
	CREATE_OBJ("square_b_02_001.png", 63);
	CREATE_OBJ("square_b_03_001.png", 64);
	CREATE_OBJ("square_b_04_001.png", 65);
	CREATE_OBJ("square_b_05_001.png", 66);
	CREATE_OBJ("square_b_06_001.png", 68);
	CREATE_OBJ("gravbump_01_001.png", 67);
	CREATE_OBJ("gravring_01_001.png", 84);
	CREATE_OBJ("square_c_01_001.png", 69);
	CREATE_OBJ("square_c_02_001.png", 70);
	CREATE_OBJ("square_c_03_001.png", 71);
	CREATE_OBJ("square_c_04_001.png", 72);
	CREATE_OBJ("square_c_05_001.png", 73);
	CREATE_OBJ("square_c_06_001.png", 74);
	CREATE_OBJ("square_c_07_001.png", 75);
	CREATE_OBJ("square_d_01_001.png", 76);
	CREATE_OBJ("square_d_02_001.png", 77);
	CREATE_OBJ("square_d_03_001.png", 78);
	CREATE_OBJ("square_d_04_001.png", 79);
	CREATE_OBJ("square_d_05_001.png", 80);
	CREATE_OBJ("square_d_06_001.png", 81);
	CREATE_OBJ("square_d_07_001.png", 82);
#pragma endregion Objects
	return true;
}

// 1.3 @0x186bdc (the ctor is inlined here)
ObjectToolbox* ObjectToolbox::sharedState()
{
	static ObjectToolbox* pObjectToolbox = NULL;
	if (!pObjectToolbox)
	{
		pObjectToolbox = new ObjectToolbox();
		pObjectToolbox->init();
	}

	return pObjectToolbox;
}

ObjectToolbox::ObjectToolbox()
{
	m_objects = NULL;
	m_keys = NULL;
}

// 1.3 @0x182d80
ObjectToolbox::~ObjectToolbox()
{
	CC_SAFE_RELEASE(m_objects);
	CC_SAFE_RELEASE(m_keys);
}

// 1.3 @0x182f18 (the comma split is inlined splitToCCArray)
CCDictionary* ObjectToolbox::stringSetupToDict(std::string str)
{
	CCDictionary* dict = CCDictionary::create();
	CCArray* arr = splitToCCArray(str, ",");

	for (unsigned int i = 0; i < arr->count(); i += 2)
	{
		if (arr->count() < i + 2) return NULL;
		const char* key = static_cast<CCString*>(arr->objectAtIndex(i))->getCString();
		dict->setObject(arr->objectAtIndex(i + 1), std::string(key));
	}

	return dict;
}

// 1.3 @0x182d64
char const* ObjectToolbox::keyToFrame(char const* key)
{
	return m_keys->valueForKey(atoi(key))->getCString();
}

// 1.3 @0x182eb8
char const* ObjectToolbox::frameToKey(char const* frame)
{
	const char* key = m_objects->valueForKey(std::string(frame))->getCString();
	return key ? key : frame;
}

// 1.3 @0x182d60
float ObjectToolbox::gridNodeSizeForKey(int key)
{
	return 0.0f;
}
