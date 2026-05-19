#include "Player.h"
//#include <input/Input.h>
#include <cassert>
using namespace KamataEngine;
using namespace MathUtility;
Player::Player() 
{

}

Player::~Player() 
{
	delete model_;
}

//初期化
void Player::Initialize(GameScene* gameScene) 
{
	//モデル
	model_ = Model::CreateFromOBJ("player", true);
	
	// ワールド変換の初期化
	worldTransform_.Initialize();
	worldTransform_.translation_ = startPos; // 初期配置

	//プレイヤーの弾の初期化
	x_ = 300;
	y_ = 400;

	gameScene_ = gameScene;

	HP = maxHP;

	HPTexture_ = TextureManager::GetInstance()->Load("Enemy_HpTest.png");
	for (int i = 0; i < maxHP; i++) {
		std::unique_ptr<Sprite> newSprite = std::unique_ptr<Sprite>(Sprite::Create(HPTexture_, {0, 0}));
		HPSprite_.push_back(std::move(newSprite));
	}
}

// 更新
void Player::Update() 
{
	const float speed = 1.0f;
	--hitCoolDown;

	// 入力取得
	Input* input = Input::GetInstance();

	if (input->PushKey(DIK_W)) {
		worldTransform_.translation_.y += speed;
	}
	if (input->PushKey(DIK_S)) {
		worldTransform_.translation_.y -= speed;
	}
	if (input->PushKey(DIK_A)) {
		worldTransform_.translation_.x -= speed;
	}
	if (input->PushKey(DIK_D)) {
		worldTransform_.translation_.x += speed;
	}

	worldTransform_.scale_ = {5.0f, 5.0f, 5.0f};
	worldTransform_.rotation_ = {0, 90, 0};
	// ワールド変換を更新
	worldTransform_.UpdateMatrix();
}

//描画
void Player::Draw(const Camera& camera) {
	 model_->Draw(worldTransform_, camera);
	
}

void Player::DrawSprite() {
	Vector2 pos = {20.0f, 20.0f}; // 開始座標

	for (int i = 0; i < HP; i++) {
		// 安全のため、vectorの範囲内であることを確認
		if (i < HPSprite_.size()) {
			HPSprite_[i]->SetPosition(pos);
			HPSprite_[i]->Draw();

			pos.x += 70.0f;
		}
	}
}

//プレイヤーの弾
void Player::Shoot() 
{
	// SPACE キーで弾を撃つ
	if (Input::GetInstance()->TriggerKey(DIK_SPACE))
	{
		std::shared_ptr<PlayerBullet> newBullet = std::make_shared<PlayerBullet>();
		newBullet->Initialize(worldTransform_.translation_);
		gameScene_->addPBullet(newBullet);
		//bullets_.push_back(newBullet);
	}

	// 弾更新
	
}

void Player::OnCollision() { 
	if (hitCoolDown > 0)
		return;

	hitCoolDown = hitCoolTime;
	HP--;

	if (HP <= 0) {
		isDead = true;
	}
}
