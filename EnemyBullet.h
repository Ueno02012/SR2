// EnemyBullet.h
#pragma once
#include "kamataEngine.h"
#include <memory>

using namespace KamataEngine;

class EnemyBullet {
public:
	void Initialize(const Vector3& pos, const Vector3& velocity);
	void Update();
	void Draw(const Camera& camera);

	bool IsDead() { return isDead_; }
	Vector3 GetWorldPosition() { return {worldTransform_.translation_.x, worldTransform_.translation_.y, worldTransform_.translation_.z}; }

	void OnCollision();


private:
	std::unique_ptr<Model> model_;
	WorldTransform worldTransform_;
	Vector3 velocity_;
	bool isDead_ = false;
	int32_t deathTimer_ = 120; // 2秒ほどで消える設定

	uint32_t ghostTh_;
};
