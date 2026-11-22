LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := cocos2dcpp_shared

LOCAL_MODULE_FILENAME := libcocos2dcpp

LOCAL_SRC_FILES := hellocpp/main.cpp \
                   ../../Classes/AdToolbox.cpp \
                   ../../Classes/AchievementBar.cpp \
                   ../../Classes/AchievementManager.cpp \
                   ../../Classes/AchievementNotifier.cpp \
                   ../../Classes/AchievementsLayer.cpp \
                   ../../Classes/AchievementCell.cpp \
                   ../../Classes/BoomListLayer.cpp \
                   ../../Classes/CCAlertCircle.cpp \
                   ../../Classes/CCCircleAlert.cpp \
                   ../../Classes/CCCircleWave.cpp \
                   ../../Classes/CCContentLayer.cpp \
                   ../../Classes/CCCountdown.cpp \
                   ../../Classes/CCCounterLabel.cpp \
                   ../../Classes/CCIndexPath.cpp \
                   ../../Classes/CCScrollLayerExt.cpp \
                   ../../Classes/CCTableView.cpp \
                   ../../Classes/CCTableViewCell.cpp \
                   ../../Classes/CustomListView.cpp \
                   ../../Classes/EditLevelLayer.cpp \
                   ../../Classes/GJComment.cpp \
                   ../../Classes/GJMapPack.cpp \
                   ../../Classes/GameCell.cpp \
                   ../../Classes/LevelFeatureLayer.cpp \
                   ../../Classes/LevelSearchLayer.cpp \
                   ../../Classes/ListCell.cpp \
                   ../../Classes/LoadingCircle.cpp \
                   ../../Classes/MoreGamesLayer.cpp \
                   ../../Classes/MoreSearchLayer.cpp \
                   ../../Classes/SearchButton.cpp \
                   ../../Classes/SlideInLayer.cpp \
                   ../../Classes/SongCell.cpp \
                   ../../Classes/StatsCell.cpp \
                   ../../Classes/StatsObject.cpp \
                   ../../Classes/SupportLayer.cpp \
                   ../../Classes/TutorialPopup.cpp \
                   ../../Classes/ObjectDecoder.cpp \
                   ../../Classes/AudioEffectsLayer.cpp \
                   ../../Classes/CCLightFlash.cpp \
                   ../../Classes/CCLightStrip.cpp \
                   ../../Classes/CCSpritePart.cpp \
                   ../../Classes/GameEffectsManager.cpp \
                   ../../Classes/GhostTrailEffect.cpp \
                   ../../Classes/SpeedObject.cpp \
                   ../../Classes/RingObject.cpp \
                   ../../Classes/CommentCell.cpp \
                   ../../Classes/DrawGridLayer.cpp \
                   ../../Classes/EditorPauseLayer.cpp \
                   ../../Classes/GJCommentListLayer.cpp \
                   ../../Classes/GJScoreCell.cpp \
                   ../../Classes/GJUserScore.cpp \
                   ../../Classes/InfoLayer.cpp \
                   ../../Classes/LeaderboardsLayer.cpp \
                   ../../Classes/MapPackCell.cpp \
                   ../../Classes/NumberInputLayer.cpp \
                   ../../Classes/SetIDLayer.cpp \
                   ../../Classes/ShareLevelLayer.cpp \
                   ../../Classes/ShareLevelSettingsLayer.cpp \
                   ../../Classes/UploadPopup.cpp \
                   ../../Classes/ButtonPage.cpp \
                   ../../Classes/CreateMenuItem.cpp \
                   ../../Classes/EditButtonBar.cpp \
                   ../../Classes/LevelCell.cpp \
                   ../../Classes/UndoObject.cpp \
                   ../../Classes/ColorPickerPopup.cpp \
                   ../../Classes/ColorSelectPopup.cpp \
                   ../../Classes/LevelSettingsLayer.cpp \
                   ../../Classes/SelectArtLayer.cpp \
                   ../../Classes/LikeItemLayer.cpp \
                   ../../Classes/RateLevelLayer.cpp \
                   ../../Classes/RateStarsLayer.cpp \
                   ../../Classes/ShareCommentLayer.cpp \
                   ../../Classes/CCAnimateFrameCache.cpp \
                   ../../Classes/CCAnimatedSprite.cpp \
                   ../../Classes/CCPartAnimSprite.cpp \
                   ../../Classes/ObjectManager.cpp \
                   ../../Classes/SpriteAnimationManager.cpp \
                   ../../Classes/SpriteDescription.cpp \
                   ../../Classes/BonusDropdown.cpp \
                   ../../Classes/GameStoreManager.cpp \
                   ../../Classes/PriceLabel.cpp \
                   ../../Classes/PromoInterstitial.cpp \
                   ../../Classes/StoreToolbox.cpp \
                   ../../Classes/JniToCpp.cpp \
                   ../../Classes/FileOperation.cpp \
                   ../../Classes/FileSaveManager.cpp \
                   ../../Classes/AppDelegate.cpp \
                   ../../Classes/BoomListView.cpp \
                   ../../Classes/BoomScrollLayer.cpp \
                   ../../Classes/ButtonSprite.cpp \
                   ../../Classes/RT_COCOS/CCBlockLayer.cpp \
                   ../../Classes/RT_COCOS/CCMenuItemSpriteExtra.cpp \
                   ../../Classes/RT_COCOS/CCMenuItemToggler.cpp \
                   ../../Classes/RT_COCOS/CCSpritePlus.cpp \
                   ../../Classes/RT_COCOS/CCTextInputNode.cpp \
                   ../../Classes/CheckpointObject.cpp \
                   ../../Classes/ColorAction.cpp \
                   ../../Classes/ColoredSection.cpp \
                   ../../Classes/CreatorLayer.cpp \
                   ../../Classes/EditorUI.cpp \
                   ../../Classes/EndLevelLayer.cpp \
                   ../../Classes/EndPortalObject.cpp \
                   ../../Classes/ExtendedLayer.cpp \
                   ../../Classes/FLAlertLayer.cpp \
                   ../../Classes/GameLevelManager.cpp \
                   ../../Classes/GameManager.cpp \
                   ../../Classes/GameObject.cpp \
                   ../../Classes/GameStatsManager.cpp \
                   ../../Classes/GameSoundManager.cpp \
                   ../../Classes/GameToolbox.cpp \
                   ../../Classes/GaragePage.cpp \
                   ../../Classes/GJDropDownLayer.cpp \
                   ../../Classes/GJGameLevel.cpp \
                   ../../Classes/GJGarageLayer.cpp \
                   ../../Classes/GJGroundLayer.cpp \
                   ../../Classes/GJListLayer.cpp \
                   ../../Classes/GJMoreGamesLayer.cpp \
                   ../../Classes/GJSearchObject.cpp \
                   ../../Classes/GManager.cpp \
                   ../../Classes/GooglePlayManager.cpp \
                   ../../Classes/LevelBrowserLayer.cpp \
                   ../../Classes/LevelEditorLayer.cpp \
                   ../../Classes/LevelInfoLayer.cpp \
                   ../../Classes/LevelPage.cpp \
                   ../../Classes/LevelSelectLayer.cpp \
                   ../../Classes/LevelSettingsObject.cpp \
                   ../../Classes/LevelTools.cpp \
                   ../../Classes/LoadingLayer.cpp \
                   ../../Classes/LocalLevelManager.cpp \
                   ../../Classes/MenuGameLayer.cpp \
                   ../../Classes/MenuLayer.cpp \
                   ../../Classes/MoreGamesManager.cpp \
                   ../../Classes/MultilineBitmapFont.cpp \
                   ../../Classes/MyLevelsLayer.cpp \
                   ../../Classes/ObjectToolbox.cpp \
                   ../../Classes/OptionsLayer.cpp \
                   ../../Classes/PauseLayer.cpp \
                   ../../Classes/PlatformToolbox.cpp \
                   ../../Classes/PlayerObject.cpp \
                   ../../Classes/PlayLayer.cpp \
                   ../../Classes/RetryLevelLayer.cpp \
                   ../../Classes/SavedLevelsLayer.cpp \
                   ../../Classes/SimplePlayer.cpp \
                   ../../Classes/Slider.cpp \
                   ../../Classes/SongInfoLayer.cpp \
                   ../../Classes/SongObject.cpp \
                   ../../Classes/SongsLayer.cpp \
                   ../../Classes/StatsLayer.cpp \
                   ../../Classes/TextArea.cpp \
                   ../../Classes/TutorialLayer.cpp \
                   ../../Classes/UILayer.cpp

LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../Classes

LOCAL_WHOLE_STATIC_LIBRARIES += cocos2dx_static
LOCAL_WHOLE_STATIC_LIBRARIES += cocosdenshion_static
LOCAL_WHOLE_STATIC_LIBRARIES += cocos_extension_static

include $(BUILD_SHARED_LIBRARY)

$(call import-module,cocos2dx)
$(call import-module,cocos2dx/platform/third_party/android/prebuilt/libcurl)
$(call import-module,CocosDenshion/android)
$(call import-module,extensions)
