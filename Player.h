#pragma once
#include"KamataEngine.h"
#include "PlayerBullet.h"
#include "GameScene.h"

//Vector3とかMatrix4x4でエラーが出たらkamataEngineの#includeとusing namespaceが必要。
using namespace KamataEngine;

class GameScene;
class Player 
{
public:
	//コンストラクタ
	Player();

	//デストラクタ
	~Player();

	//初期化
	void Initialize(GameScene* gameScene);
	// 更新
	void Update();
	// 描画
	void Draw(const Camera& camera);

	void DrawSprite();

	void Shoot();

	Vector3 GetWorldPosition() { return {worldTransform_.translation_.x, worldTransform_.translation_.y, worldTransform_.translation_.z}; }

	void OnCollision();

	bool IsDead() { return isDead; }

private:
	
	WorldTransform worldTransform_;
	Model* model_ = nullptr;

	GameScene* gameScene_;

	std::vector<std::unique_ptr<Sprite>> HPSprite_;
	uint32_t HPTexture_;

	//プレイヤーの弾
	float x_, y_;

	float rad = 1.0f;

	int HP;
	static inline const int maxHP = 3;
	bool isDead =false;

	int hitCoolDown;
	static inline const int hitCoolTime = 60;
	
	Vector3 startPos = {0.0f, 0.0f, 0.0f};
};
