// TitleScene.h
#pragma once
#include "IScene.h"
#include <KamataEngine.h>

using namespace KamataEngine;

class TitleScene : public IScene {
public:
	void Initialize() override;
	void Update() override;
	void Draw() override;

private:
	uint32_t textureHandle_ = 0;
	Sprite* sprite_ = nullptr;
};