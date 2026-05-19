#pragma once
#include "IScene.h"
#include <map>
#include <memory>
#include <string>

#include "GameScene.h"
#include "OverScene.h"
#include "TitleScene.h"
#include "CleaeScene.h"
class TitleScene;
class GameScene;
class OverScene;
class ClearScene;
class SceneManager {
public:
	void Update() {
		if (currentScene_)
			currentScene_->Update();
	}

	void Draw() {
		if (currentScene_)
			currentScene_->Draw();
	}

	void ChangeScene(const std::string& sceneName) {
		// 文字列でシーンを切り替える仕組み
		if (sceneName == "TITLE")
			currentScene_ = std::make_unique<TitleScene>();
		else if (sceneName == "GAME")
			currentScene_ = std::make_unique<GameScene>();
		else if (sceneName == "OVER")
			currentScene_ = std::make_unique<OverScene>();
		else if (sceneName == "CLEAR")
			currentScene_ = std::make_unique<ClearScene>();

		if (currentScene_) {
			currentScene_->SetManager(this);
			currentScene_->Initialize();
		}
	}

private:
	std::unique_ptr<IScene> currentScene_;
};