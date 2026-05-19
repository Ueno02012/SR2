#pragma once

#include <KamataEngine.h>

using namespace KamataEngine;

class PlayerBullet 
{
public:
	void Initialize(Vector3 pos);

	void Update();
	
	void Draw(const KamataEngine::Camera& camera);

	Vector3 GetWorldPosition() { return {worldtransform_.translation_.x, worldtransform_.translation_.y, worldtransform_.translation_.z}; }

	bool IsDead() { return isDead_; }

	void OnCollision();

private:
	std::unique_ptr<Model> model_;//ユニークポインターやシャードポインタにすると、デリートしなくて良い
	WorldTransform worldtransform_;

	Vector3 move_;
	int deathTimer_ = 120;
	bool isDead_;
};
