#include "application/actor/Fighter.h"

#include "engine/3D/camera/Camera.h"
#include "engine/3D/model/Model.h"
#include "engine/math/SpatialMath.h"
#include "engine/object/GameObject.h"

#include <algorithm>
#include <numbers>

using namespace SpatialMath;

//===============
// 初期化・リセット
//===============

// 機体で共有する3Dモデルと戦闘上の所属を設定する
void Fighter::Initialize(Object3dCommon *object3dCommon, TextureManager *textureManager,
                         const std::shared_ptr<Model> &model, Team team, const Vector4 &color) {
	object_.Initialize(object3dCommon, textureManager, model);
	object_.GetMaterialData()->color = color;
	team_ = team;
}

// 再戦時に飛行状態と耐久値を開始状態へ戻す
void Fighter::Reset(const Vector3 &position, float yaw, float speed) {
	GetGameObject().GetTransform().SetLocalPosition(position);
	yaw_ = yaw;
	pitch_ = roll_ = 0.0f;
	speed_ = speed;
	health_ = kMaximumHealth;
}

//===============
// 表示
//===============

// 飛行状態をモデルのTransformへ変換して更新する
void Fighter::UpdateVisual(const Camera &camera) {
	auto &transform = object_.GetTransform();
	transform.translate = GetPosition();
	transform.rotate = {-pitch_, yaw_ + std::numbers::pi_v<float>, roll_};
	transform.scale = {1.8f, 1.8f, 1.8f};
	object_.Update(camera);
}

// 撃墜済みの機体は描画しない
void Fighter::Draw() const {
	if (IsAlive()) {
		object_.Draw();
	}
}

//===============
// 戦闘・飛行状態
//===============

// 耐久値が0を下回らないようにダメージを適用する
void Fighter::ApplyDamage(const Damage &damage) {
	health_ = std::max(0, health_ - damage.amount);
}

Vector3 Fighter::GetPosition() const {
	return GetGameObject().GetTransform().GetWorldPosition();
}

void Fighter::SetPosition(const Vector3 &position) {
	GetGameObject().GetTransform().SetLocalPosition(position);
}

void Fighter::SetAttitude(float yaw, float pitch, float roll) {
	yaw_ = yaw;
	pitch_ = pitch;
	roll_ = roll;
}

void Fighter::SetSpeed(float speed) {
	speed_ = std::max(0.0f, speed);
}

void Fighter::SetHealth(int health) {
	health_ = std::clamp(health, 0, kMaximumHealth);
}

// ヨー角とピッチ角から、機体が向いている単位ベクトルを求める
Vector3 Fighter::GetForward() const {
	return DirectionFromYawPitch(yaw_, pitch_);
}
