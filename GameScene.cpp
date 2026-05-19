#include "GameScene.h"
#include <cmath> // sin関数に必要
#include "SceneManager.h"
using namespace KamataEngine;
using namespace MathUtility;

GameScene::GameScene() {}

GameScene::~GameScene() {
	// デストラクタ
	delete sprite_;
	/*delete stage_;
	delete camera_;*/
}

void GameScene::Initialize() {

	//ファイル名を指定してテクスチャを読み込む
	textureHandle_ = TextureManager::Load("Title.png");
	textureHandle_ = TextureManager::Load("Stage.png");
	// スプライトインスタンスの生成
	sprite_ = Sprite::Create(textureHandle_, {0, 0});//タイトル

	//ステージ背景
	stage_ = new Stage();
	stage_->Initialize(textureHandle_);
	

	// カメラ生成・初期化
	camera_ = new Camera();
	camera_->Initialize();

	//プレイヤーの生成
	player_ = new Player();
	player_->Initialize(this);

	CreateEnemy();

	////ゲージ
	//gauge_ = new Gauge();
	//gauge_->Initialize();

	////数値
	//number_ = new Number();
	//number_->Initialize();
}

// メンバー変数に追加
int frameCount = 0;

 

void GameScene::Update() {
	
	//Playerの更新
	player_->Update();
	player_->Shoot();

	if (player_->IsDead()) {
		manager_->ChangeScene("OVER");
		return;
	}

	for (std::shared_ptr<Enemy>& enemy : Enemies) {
		enemy->Update();
		if (enemy->CheckHp() <= 0) {
			manager_->ChangeScene("CLEAR");
			return;
		}
	}
	
	for (std::shared_ptr<PlayerBullet>& bullet : PlayerBullets_) {
		bullet->Update();
	}

	for (auto& bullet : enemyBullets_) {
		bullet->Update();
	}

	CheckAllCollisions();

	enemyBullets_.erase(
		std::remove_if(enemyBullets_.begin(), enemyBullets_.end(),
			[](const std::shared_ptr<EnemyBullet>& b) { return b->IsDead(); }),
		enemyBullets_.end());
	PlayerBullets_.erase(
		std::remove_if(PlayerBullets_.begin(), PlayerBullets_.end(),
			[](const std::shared_ptr<PlayerBullet>& b) { return b->IsDead(); }), 
		PlayerBullets_.end());

	frameCount++;

	// sin波で上下に揺れるY座標を作る（±10ピクセル範囲で動かす）
	float y = 10 * sin(frameCount * 0.05f);

	// スプライトの位置を更新
	sprite_->SetPosition({0.0f, y});

	stage_->Update();
	
	//gauge_->Update();

	//number_->Update();
}

void GameScene::Draw() 
{
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();
	Sprite::PreDraw();

	// スプライトインスタンスの描画処理
	sprite_->Draw();

	stage_->Draw();
	

	// スプライト描画後処理(背景)
	Sprite::PostDraw();
	dxCommon->ClearDepthBuffer();
	// 3Dモデル描画前処理
	Model::PreDraw();

	//プレイヤーの描画
	player_->Draw(*camera_);

	for (std::shared_ptr<Enemy>& enemy : Enemies) {
		enemy->Draw(*camera_);
	}
	
	for (std::shared_ptr<PlayerBullet>& bullet : PlayerBullets_) {
		bullet->Draw(*camera_);
	}

	for (auto& bullet : enemyBullets_) {
		bullet->Draw(*camera_);
	}

	// 3Dモデル描画後処理
	Model::PostDraw();

	// スプライト描画前処理(2D近景)
	Sprite::PreDraw();
	for (std::shared_ptr<Enemy>& enemy : Enemies) {
		enemy->DrawSprite();
	}
	player_->DrawSprite();
	////ゲージ
	//gauge_->Draw();

	//// 数値
	//number_->Draw();

	// スプライト描画後処理(背景)
	Sprite::PostDraw();
}

void GameScene::CheckAllCollisions() {
	float bRadius = 0.5f;
	float eRadius = 1.0f;
	float pRadius = 1.0f;
	// --- 1. プレイヤーの弾 × 敵 ---
	for (auto& bullet : PlayerBullets_) {
		for (auto& enemy : Enemies) {
			float distSq = LengthSq2D(bullet->GetWorldPosition(), enemy->GetWorldPosition());
			float collisionDist = bRadius + eRadius;

			if (distSq <= (collisionDist * collisionDist)) {
				// 当たった！
				bullet->OnCollision(); // bulletにIsDeadを立てる関数を作っておく
				enemy->OnCollision();  // enemyにダメージを与えるなど
			}
		}
	}

	// --- 2. 敵の弾 × プレイヤー ---
	for (auto& eb : enemyBullets_) {
		float distSq = LengthSq2D(eb->GetWorldPosition(), player_->GetWorldPosition());
		float collisionDist = bRadius + pRadius;

		if (distSq <= (collisionDist * collisionDist)) {
			// 当たった！
			eb->OnCollision();
			player_->OnCollision(); // プレイヤーのHPを減らすなど
		}
	}
}

void GameScene::CreateEnemy() {
	std::shared_ptr<Enemy> newEnemy = std::make_shared<Enemy>();
	newEnemy->Initialize({10.0f, 0.0f, 0.0f}, this);
	addEnemy(newEnemy); // 安全に所有権がコピーされる
}