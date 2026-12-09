"""The repo is this folder's parent. The engine is the cocos2d-x checkout the repo is cloned into (cocos2d-x/projects/GD),
or else a cocos2d-x folder next to the repo."""
import os

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENGINE = next((p for p in (os.path.join(REPO, '..', '..'), os.path.join(REPO, '..', 'cocos2d-x'))
               if os.path.isdir(os.path.join(p, 'cocos2dx'))), None)
