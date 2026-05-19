#include "Enemy.h"
#include "GameScene.h"
#include "EnemyBullet.h"

void Enemy::Initialize(Vector3 pos, GameScene* gameScene) {
	model = std::unique_ptr<Model>(Model::CreateFromOBJ("cube"));

	worldTransform.Initialize();
	worldTransform.translation_ = pos;
	worldTransform.UpdateMatrix();

	HPTexture_ = TextureManager::GetInstance()->Load("Enemy_HpTest.png");
	for (int i = 0; i < maxHP; i++) {
		std::unique_ptr<Sprite> newSprite = std::unique_ptr<Sprite>(Sprite::Create(HPTexture_, {0, 0}));
		HPSprite_.push_back(std::move(newSprite));
	}

	gameScene_ = gameScene; // GameSceneを記憶

	HP = maxHP;

	basePositionY_ = worldTransform.translation_.y;
}

void Enemy::Update() {
	--hitCoolDown;

	frameCounter_ += 0.01f; // 数値を大きくすると速く動きます
	

	// sin関数を使ってY座標を更新
	worldTransform.translation_.y = basePositionY_ + std::sin(frameCounter_) * amplitude;
	
	if (--shootTimer_ <= 0) {
		shootTimer_ = 60; // 1秒に1回

		// 弾を生成 (例: Zマイナス方向に飛ばす)
		auto bullet = std::make_shared<EnemyBullet>();
		bullet->Initialize(worldTransform.translation_, {-0.5f, 0.0f, 0.0f});

		// GameSceneに弾を追加する関数（後述）を呼ぶ
		gameScene_->AddEnemyBullet(bullet);
	}





	worldTransform.UpdateMatrix();
}

void Enemy::Draw(const Camera& camera) { 
	model->Draw(worldTransform, camera);
}

void Enemy::OnCollision() {
	if (hitCoolDown > 0)
		return;

 	hitCoolDown = hitCoolTime;
	HP--;
}

void Enemy::DrawSprite() {
	Vector2 pos = {1200.0f, 20.0f}; // 開始座標

	for (int i = 0; i < HP; i++) {
		// 安全のため、vectorの範囲内であることを確認
		if (i < HPSprite_.size()) {
			HPSprite_[i]->SetPosition(pos);
			HPSprite_[i]->Draw();

			pos.x -= 70.0f;
		}
	}
}
