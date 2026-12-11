#include "application/controller/PlayerController.h"

#include "application/actor/Fighter.h"
#include "application/input/CombatInputActions.h"
#include "engine/input/Input.h"
#include "engine/math/SpatialMath.h"

#include <algorithm>
#include <cmath>

// 入力を機体の姿勢、速度、位置へ順番に反映する
void PlayerController::Update(Fighter &fighter, const Input &input, const CombatInputActions &actions,
                              float deltaTime) const {
	constexpr float turnSpeed = 1.15f;
	constexpr float maxRoll = 1.15f;
	constexpr float rollResponse = 8.0f;
	const Vector2 flight = input.GetActionAxis2D(actions.GetFlight());
	const Vector2 roll = input.GetActionAxis2D(actions.GetRoll());

	// 左スティックまたはWASDの二次元入力を機首方向へ反映する。
	fighter.yaw_ += flight.x * turnSpeed * deltaTime;
	fighter.pitch_ += flight.y * turnSpeed * 0.75f * deltaTime;

	// 入力値を目標角度として扱い、手を離したときは目標0度へ滑らかに戻す。
	const float targetRoll = roll.x * maxRoll;
	const float rollBlend = 1.0f - std::exp(-rollResponse * deltaTime);
	fighter.roll_ += (targetRoll - fighter.roll_) * rollBlend;
	fighter.pitch_ = std::clamp(fighter.pitch_, -1.15f, 1.15f);

	// コントローラー、キーボード、マウスの割り当てを共通アクションとして処理する。
	if (input.PushAction(actions.GetAccelerate())) {
		fighter.speed_ += 30.0f * deltaTime;
	}
	if (input.PushAction(actions.GetDecelerate())) {
		fighter.speed_ -= 30.0f * deltaTime;
	}
	fighter.speed_ = std::clamp(fighter.speed_, 25.0f, 95.0f);

	// 現在の機首方向へ前進し、試作空域の地面より下へ落ちないようにする。
	Vector3 position = SpatialMath::Add(
	    fighter.GetPosition(), SpatialMath::Scale(fighter.GetForward(), fighter.speed_ * deltaTime));
	position.y = std::max(position.y, 3.0f);
	fighter.SetPosition(position);
}
