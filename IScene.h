#pragma once

// 前方宣言
class SceneManager;

class IScene {
public:
	virtual ~IScene() = default;
	virtual void Initialize() = 0;
	virtual void Update() = 0;
	virtual void Draw() = 0;

	// シーンマネージャーへのポインタを持っておくと切り替えが楽
	void SetManager(SceneManager* manager) { manager_ = manager; }

protected:
	SceneManager* manager_ = nullptr;
};