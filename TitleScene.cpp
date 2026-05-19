#include "TitleScene.h"
#include "SceneManager.h"

void TitleScene::Initialize() {
	textureHandle_ = TextureManager::Load("Title.png");
	sprite_ = Sprite::Create(textureHandle_, {0, 0});
}

void TitleScene::Update() {
	// スペースキーでシーン切り替え
	if (Input::GetInstance()->TriggerKey(DIK_SPACE)) {
		// シーンマネージャーを通じてGameSceneへ
		manager_->ChangeScene("GAME");
	}

	
}

void TitleScene::Draw() {
	Sprite::PreDraw();
	sprite_->Draw();
	Sprite::PostDraw();
}