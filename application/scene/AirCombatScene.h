#pragma once

#include "application/actor/Fighter.h"
#include "application/camera/CombatCamera.h"
#include "application/combat/LockOnSystem.h"
#include "application/controller/EnemyController.h"
#include "application/controller/PlayerController.h"
#include "application/editor/GameEditor.h"
#include "application/input/CombatInputActions.h"
#include "application/ui/CombatHud.h"
#include "application/weapon/MissileSystem.h"
#include "engine/scene/Scene.h"

#include <memory>

class Model;
class GameObject;

/// <summary>
/// 1対1の空戦に必要な機体、武器、カメラ、HUDを統括するゲームシーン
/// </summary>
class AirCombatScene final : public Scene {
  protected:
	/// <summary>
	/// 空戦で使用する各システムとアセットを初期化する
	/// </summary>
	void OnInitialize() override;

	/// <summary>
	/// 入力、AI、戦闘、カメラを1フレーム分更新する
	/// </summary>
	void OnUpdate() override;

	/// <summary>
	/// 機体、ミサイル、演出、HUDを描画する
	/// </summary>
	void OnDraw() override;

  private:
	/// <summary>
	/// 両機と戦闘システムを開始状態へ戻す
	/// </summary>
	void ResetBattle();

	/// <summary>
	/// シミュレーション結果を各3Dモデルへ反映する
	/// </summary>
	void UpdateVisuals();

	/// <summary>
	/// ミサイル更新前後の耐久値から、最も重要なカメラシェイクを再生する。
	/// </summary>
	void UpdateDamageShake(int previousPlayerHealth, int previousEnemyHealth);

	// ===== 機体 =====

	std::shared_ptr<Model> fighterModel_; // 両機で共有する戦闘機モデル
	GameObject *playerObject_ = nullptr; // Sceneが所有するプレイヤー機のGameObject
	GameObject *enemyObject_ = nullptr;  // Sceneが所有する敵機のGameObject
	Fighter *player_ = nullptr;          // playerObject_が所有する機体Component
	Fighter *enemy_ = nullptr;           // enemyObject_が所有する機体Component

	// ===== 操作・戦闘システム =====

	PlayerController playerController_;
	EnemyController enemyController_;
	LockOnSystem lockOnSystem_;
	MissileSystem missiles_;
	CombatInputActions inputActions_;

	// ===== 表示システム =====

	CombatCamera camera_;
	CombatHud hud_;
	GameEditor editor_; // Debugビルドでゲーム全体を実行中編集する統合ツール

	// ===== シーン状態 =====

	bool lockedOn_ = false;    // 敵機をロックオンしているか
	bool battleEnded_ = false; // どちらかの機体が撃墜されたか
};
