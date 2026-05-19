#pragma once
#include "IScene.h"
#include"KamataEngine.h"
#include "Stage.h"
#include "Player.h"
#include "Enemy.h"
//#include"Gauge.h"
//#include"Number.h"
#include "PlayerBullet.h"
#include "EnemyBullet.h"

class Player;
class GameScene : public IScene {
public:
	/// コンストクラタ
	/// </summary>
	GameScene();
	/// <summary>
	/// デストラクタ
	/// </summary>
	~GameScene();
	//初期化
	void Initialize();
	//更新
	void Update();

	//描画
	void Draw();

	void addEnemy(std::shared_ptr<Enemy> enemy) {
		if (enemy) {
			Enemies.push_back(enemy);
		}
	}

	void addPBullet(std::shared_ptr<PlayerBullet> pB) {
		if (pB) {
			PlayerBullets_.push_back(pB);
		}
	}
	// 既存のメンバに加えて
	void AddEnemyBullet(std::shared_ptr<EnemyBullet> pB) {
		if(pB){
			enemyBullets_.push_back(pB);
		}
	}

private:
	void CheckAllCollisions();

	// 敵追加用
	void CreateEnemy();

	// テクスチャハンドル
	uint32_t textureHandle_ = 0;

	//スプライト(背景)
	KamataEngine::Sprite* sprite_ = nullptr;

	//ステージ
	Stage* stage_ = nullptr;

	//プレイヤーの弾
	std::vector<std::shared_ptr<PlayerBullet>> PlayerBullets_;
	std::vector<std::shared_ptr<EnemyBullet>> enemyBullets_;

	// プレイヤーモデル
	KamataEngine::Model* model_ = nullptr;
	KamataEngine::Model* modelPlayer_ = nullptr;

	// プレイヤーの生成
	Player* player_ = nullptr;
	// 敵
	std::vector<std::shared_ptr<Enemy>> Enemies;


	// ビュープロジェクション生成
	KamataEngine::Camera* camera_;

	////ゲージ
	//Gauge* gauge_ = nullptr;

	////ナンバー
	//Number* number_ = nullptr;
};
