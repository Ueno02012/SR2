#include "GameScene.h"
#include "SceneManager.h"
#include "KamataEngine.h"
//#include "Player.h"
#include <Windows.h>
// グローバル関数
using namespace KamataEngine;

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	////エンジンの初期化
	KamataEngine::Initialize(L"LE3D");

	// DirectXCommonインスタンスの取得
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();

	SceneManager* sceneManager = new SceneManager();
	sceneManager->ChangeScene("TITLE"); // 最初にタイトルをセット

	// ゲームシーンのインスタンス生成
	GameScene* gameScene = new GameScene();
	// ゲームシーンの初期化
	gameScene->Initialize();

	// メインループ
	while (true) {
		// エンジンの更新
		if (KamataEngine::Update()) {
			break;
		}
		// ゲームシーンの更新
		sceneManager->Update();

		// 描画開始
		dxCommon->PreDraw();
		
		// 描画処理
		sceneManager->Draw();

		// 描画終了
		dxCommon->PostDraw();
	}

	// ゲームシーンの開放
	delete gameScene;

	// nullptrの代入
	gameScene = nullptr;

	// エンジンの終了処理
	KamataEngine::Finalize();

	return 0;
}
