#pragma once

#include "engine/input/Input.h"

/// <summary>
/// 空戦ゲームで使用する入力アクション番号と標準割り当てを管理する。
/// ゲームロジックから物理キーやパッドボタンを分離し、将来の再割り当てに備える。
/// </summary>
class CombatInputActions final {
  public:
	void Initialize(Input &input);

	[[nodiscard]] InputActionId GetFlight() const { return flight_; }
	[[nodiscard]] InputActionId GetRoll() const { return roll_; }
	[[nodiscard]] InputActionId GetAccelerate() const { return accelerate_; }
	[[nodiscard]] InputActionId GetDecelerate() const { return decelerate_; }
	[[nodiscard]] InputActionId GetFirePrimary() const { return firePrimary_; }
	[[nodiscard]] InputActionId GetRestart() const { return restart_; }

  private:
	InputActionId flight_ = kInvalidInputActionId;
	InputActionId roll_ = kInvalidInputActionId;
	InputActionId accelerate_ = kInvalidInputActionId;
	InputActionId decelerate_ = kInvalidInputActionId;
	InputActionId firePrimary_ = kInvalidInputActionId;
	InputActionId restart_ = kInvalidInputActionId;
};
