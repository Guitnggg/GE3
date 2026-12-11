#include "tests/TestFramework.h"

#include "engine/effects/CameraShake.h"

#include <stdexcept>

TEST_CASE("CameraShake stops and clears offsets after its duration") {
	CameraShake shake;
	shake.Start(0.2f, 1.0f, 0.1f, 20.0f, 42u);
	TestFramework::Require(shake.IsPlaying(), "Camera shake did not start.");

	shake.Update(0.25f);
	TestFramework::Require(!shake.IsPlaying(), "Camera shake continued beyond its duration.");
	TestFramework::RequireEqual(shake.GetPositionOffset().x, 0.0f, "Position offset was not cleared.");
	TestFramework::RequireEqual(shake.GetRotationOffset().x, 0.0f, "Rotation offset was not cleared.");
}

TEST_CASE("CameraShake rejects invalid playback settings") {
	CameraShake shake;
	TestFramework::RequireThrows<std::invalid_argument>([&] { shake.Start(0.0f, 1.0f, 0.1f); },
	                                                   "Zero duration was accepted.");
	TestFramework::RequireThrows<std::invalid_argument>([&] { shake.Start(1.0f, -1.0f, 0.1f); },
	                                                   "Negative amplitude was accepted.");
}
