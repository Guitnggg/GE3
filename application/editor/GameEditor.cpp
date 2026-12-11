#include "application/editor/GameEditor.h"

#include "application/actor/Fighter.h"
#include "application/weapon/MissileSystem.h"
#include "engine/core/timing/Time.h"

#ifdef _DEBUG
#include "externals/imgui/imgui.h"

#include <algorithm>
#include <numbers>

namespace {
constexpr float kRadiansToDegrees = 180.0f / std::numbers::pi_v<float>;
constexpr float kDegreesToRadians = std::numbers::pi_v<float> / 180.0f;
}
#endif

bool GameEditor::Draw(Fighter &player, Fighter &enemy, MissileSystem &missiles, Time &time,
                      bool lockedOn, bool battleEnded) {
#ifndef _DEBUG
	(void)player;
	(void)enemy;
	(void)missiles;
	(void)time;
	(void)lockedOn;
	(void)battleEnded;
	return false;
#else
	bool resetRequested = false;
	const bool paused = time.GetTimeScale() == 0.0f;
	ImGui::SetNextWindowSize({420.0f, 650.0f}, ImGuiCond_FirstUseEver);
	if (ImGui::Begin("Game Editor", nullptr, ImGuiWindowFlags_MenuBar)) {
		if (ImGui::BeginMenuBar()) {
			if (ImGui::BeginMenu("Game")) {
				if (ImGui::MenuItem("Reset battle", "R")) {
					resetRequested = true;
				}
				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();
		}

		if (ImGui::CollapsingHeader("Play Controls", ImGuiTreeNodeFlags_DefaultOpen)) {
			if (ImGui::Button(paused ? "Resume" : "Pause")) {
				if (paused) {
					time.SetTimeScale(std::max(runningTimeScale_, 0.01f));
				} else {
					runningTimeScale_ = time.GetTimeScale();
					time.SetTimeScale(0.0f);
				}
			}
			ImGui::SameLine();
			if (ImGui::Button("Reset Battle")) {
				resetRequested = true;
			}

			float timeScale = paused ? runningTimeScale_ : time.GetTimeScale();
			if (ImGui::SliderFloat("Time Scale", &timeScale, 0.05f, 3.0f, "%.2fx")) {
				runningTimeScale_ = timeScale;
				if (!paused) {
					time.SetTimeScale(timeScale);
				}
			}
			ImGui::Text("Frame: %llu  Game time: %.2f s",
			            static_cast<unsigned long long>(time.GetFrameCount()), time.GetElapsedTime());
		}

		if (ImGui::CollapsingHeader("Battle Monitor", ImGuiTreeNodeFlags_DefaultOpen)) {
			ImGui::Text("State: %s", battleEnded ? "Finished" : (paused ? "Paused" : "Playing"));
			ImGui::TextColored(lockedOn ? ImVec4{1.0f, 0.3f, 0.2f, 1.0f}
			                            : ImVec4{0.65f, 0.65f, 0.65f, 1.0f},
			                   "Lock-on: %s", lockedOn ? "Active" : "None");
			ImGui::Text("Active missiles: %zu", missiles.GetActiveMissileCount());
			if (missiles.GetActiveMissileCount() > 0 && ImGui::Button("Clear Missiles")) {
				missiles.ClearMissiles();
			}
		}

		DrawFighterEditor("Player", player);
		DrawFighterEditor("Enemy", enemy);

		if (ImGui::CollapsingHeader("Help")) {
			ImGui::TextWrapped("Edit transforms while paused for precise placement. "
			                   "Values are live and are intentionally not saved to disk.");
		}
	}
	ImGui::End();
	return resetRequested;
#endif
}

void GameEditor::DrawFighterEditor(const char *label, Fighter &fighter) {
#ifdef _DEBUG
	if (!ImGui::CollapsingHeader(label, ImGuiTreeNodeFlags_DefaultOpen)) {
		return;
	}

	ImGui::PushID(label);
	Vector3 position = fighter.GetPosition();
	if (ImGui::DragFloat3("Position", &position.x, 0.5f, -4000.0f, 4000.0f, "%.1f")) {
		fighter.SetPosition(position);
	}

	float rotation[] = {fighter.GetPitch() * kRadiansToDegrees, fighter.GetYaw() * kRadiansToDegrees,
	                    fighter.GetRoll() * kRadiansToDegrees};
	if (ImGui::DragFloat3("Pitch / Yaw / Roll", rotation, 0.5f, -180.0f, 180.0f, "%.1f deg")) {
		fighter.SetAttitude(rotation[1] * kDegreesToRadians,
		                    rotation[0] * kDegreesToRadians,
		                    rotation[2] * kDegreesToRadians);
	}
	float speed = fighter.GetSpeed();
	if (ImGui::SliderFloat("Speed", &speed, 0.0f, 150.0f, "%.1f")) {
		fighter.SetSpeed(speed);
	}
	int health = fighter.GetHealth();
	if (ImGui::SliderInt("Health", &health, 0, Fighter::kMaximumHealth)) {
		fighter.SetHealth(health);
	}
	if (ImGui::Button("Repair")) {
		fighter.SetHealth(Fighter::kMaximumHealth);
	}
	ImGui::SameLine();
	if (ImGui::Button("Destroy")) {
		fighter.SetHealth(0);
	}
	ImGui::PopID();
#else
	(void)label;
	(void)fighter;
#endif
}
