#pragma once
#include <KamataEngine.h>


using namespace KamataEngine;
class GameScene; // 前方宣言

class Enemy {
public:
	void Initialize(Vector3 pos, GameScene* gameScene);
	void Update();
	void Draw(const Camera& camera);
	Vector3 GetWorldPosition() { return {worldTransform.translation_.x, worldTransform.translation_.y, worldTransform.translation_.z}; }

	void OnCollision();

	void DrawSprite();

	int CheckHp() { return HP;}

private:
	std::unique_ptr<Model> model;
	WorldTransform worldTransform;

	std::vector<std::unique_ptr<Sprite>> HPSprite_;
	uint32_t HPTexture_;

	GameScene* gameScene_ = nullptr;
	int32_t shootTimer_ = 60; // 発射間隔
	float rad = 1.0f; // 半径

	int HP;
	static inline const int maxHP = 3;

	int hitCoolDown;
	static inline const int hitCoolTime = 60;

	float frameCounter_ = 0.0f;
	float basePositionY_ = 0.0f;
	float amplitude = 20.0f; // 動く幅（上下に2.0ずつ）
};
