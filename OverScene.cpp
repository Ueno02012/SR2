#include "OverScene.h"
#include "SceneManager.h"

void OverScene::Initialize() {
	textureHandle_ = TextureManager::Load("Over.png");
	sprite_ = Sprite::Create(textureHandle_, {0, 0});
}

void OverScene::Update() {
	// スペースキーでシーン切り替え
	if (Input::GetInstance()->TriggerKey(DIK_SPACE)) {
		// シーンマネージャーを通じてタイトルへ
		manager_->ChangeScene("TITLE");
	}
}

void OverScene::Draw() {
	Sprite::PreDraw();
	sprite_->Draw();
	Sprite::PostDraw();
}