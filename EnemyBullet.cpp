// EnemyBullet.cpp
#include "EnemyBullet.h"

void EnemyBullet::Initialize(const Vector3& pos, const Vector3& velocity) {
	model_ = std::unique_ptr<Model>(Model::CreateFromOBJ("cube")); // 弾のモデル
	worldTransform_.Initialize();
	worldTransform_.translation_ = pos;
	velocity_ = velocity;
	ghostTh_ = TextureManager::Load("Ghost.dds");
}

void EnemyBullet::Update() {
	worldTransform_.translation_.x += velocity_.x;
	worldTransform_.translation_.y += velocity_.y;
	worldTransform_.translation_.z += velocity_.z;

	worldTransform_.UpdateMatrix();

	if (--deathTimer_ <= 0) {
		isDead_ = true;
	}
}

void EnemyBullet::Draw(const Camera& camera) { model_->Draw(worldTransform_, camera,ghostTh_); }

void EnemyBullet::OnCollision() { isDead_ = true; }