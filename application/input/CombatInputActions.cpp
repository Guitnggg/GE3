#include "application/input/CombatInputActions.h"

#include <Xinput.h>
#include <dinput.h>

namespace {
constexpr float kStickDeadZone = 0.12f;
}

void CombatInputActions::Initialize(Input &input) {
	// 操縦: 左スティックを主入力、WASDを代替入力として同じアクションへ割り当てる。
	const bool createFlight = input.FindAction("combat.flight") == kInvalidInputActionId;
	flight_ = input.AddAxis2DAction("combat.flight");
	if (createFlight) {
		input.BindLeftStick(flight_, kStickDeadZone);
		input.BindKeyboardAxis2D(flight_, DIK_W, DIK_S, DIK_A, DIK_D);
	}

	// ロール: 右スティックの左右、またはQ/Eで操作する。縦軸は現在使用しない。
	const bool createRoll = input.FindAction("combat.roll") == kInvalidInputActionId;
	roll_ = input.AddAxis2DAction("combat.roll");
	if (createRoll) {
		input.BindRightStick(roll_, kStickDeadZone);
		input.BindKeyboardAxis2D(roll_, 0, 0, DIK_Q, DIK_E);
	}

	const bool createAccelerate = input.FindAction("combat.accelerate") == kInvalidInputActionId;
	accelerate_ = input.AddButtonAction("combat.accelerate");
	if (createAccelerate) {
		input.BindPadButton(accelerate_, XINPUT_GAMEPAD_RIGHT_SHOULDER);
		input.BindKey(accelerate_, DIK_LSHIFT);
		input.BindMouseButton(accelerate_, 0);
	}

	const bool createDecelerate = input.FindAction("combat.decelerate") == kInvalidInputActionId;
	decelerate_ = input.AddButtonAction("combat.decelerate");
	if (createDecelerate) {
		input.BindPadButton(decelerate_, XINPUT_GAMEPAD_LEFT_SHOULDER);
		input.BindKey(decelerate_, DIK_LCONTROL);
		input.BindMouseButton(decelerate_, 1);
	}

	const bool createFire = input.FindAction("combat.fire_primary") == kInvalidInputActionId;
	firePrimary_ = input.AddButtonAction("combat.fire_primary");
	if (createFire) {
		input.BindPadButton(firePrimary_, XINPUT_GAMEPAD_A);
		input.BindKey(firePrimary_, DIK_SPACE);
	}

	const bool createRestart = input.FindAction("combat.restart") == kInvalidInputActionId;
	restart_ = input.AddButtonAction("combat.restart");
	if (createRestart) {
		input.BindPadButton(restart_, XINPUT_GAMEPAD_START);
		input.BindKey(restart_, DIK_R);
	}
}
