#include "CleaeScene.h"
#include "SceneManager.h"

void ClearScene::Initialize() {
	textureHandle_ = TextureManager::Load("Clear.png");
	sprite_ = Sprite::Create(textureHandle_, {0, 0});
}

void ClearScene::Update() {
	// スペースキーでシーン切り替え
	if (Input::GetInstance()->TriggerKey(DIK_SPACE)) {
		// シーンマネージャーを通じてタイトルへ
		manager_->ChangeScene("TITLE");
	}
}

void ClearScene::Draw() {
	Sprite::PreDraw();
	sprite_->Draw();
	Sprite::PostDraw();
}