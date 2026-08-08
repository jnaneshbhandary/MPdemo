#pragma once
#include <Arduino.h>
#include <stdint.h>

namespace NeuroBridge {
enum class Gesture : uint8_t { Rest, OpenHand, LightFist, StrongFist, Unknown };
enum class UiMode : uint8_t { Home, StartControl, ManualControl, Calibration, Diagnostics, Settings, Developer, About, Emergency };
enum class ManualCommand : uint8_t { Stop, Forward, Reverse, Left, Right };

struct EmgSample { uint32_t timestampUs; int16_t raw; float filtered; };
struct InferenceResult { Gesture gesture=Gesture::Rest; float confidence=0.0f; uint32_t durationUs=0; bool valid=false; };
struct SensorSnapshot {
  float frontCm=400, leftCm=400, rightCm=400, batteryVolts=0, batteryPercent=0;
  float pitch=0, roll=0, yaw=0; int16_t emgRaw=0; float emgEnvelope=0; bool imuOk=false, ultrasonicOk=false, batteryOk=false;
};
struct MotorCommand { int16_t left; int16_t right; bool enabled; uint32_t timestamp; MotorCommand(int16_t l=0,int16_t r=0,bool e=false,uint32_t t=0):left(l),right(r),enabled(e),timestamp(t){} };
struct RuntimeState { UiMode mode=UiMode::Home; Gesture gesture=Gesture::Rest; float confidence=0; bool aiActive=false, ready=false; SensorSnapshot sensors; MotorCommand motors; uint32_t lastInference=0; };

constexpr uint32_t kEmgRateHz=200, kInferenceRateHz=20, kSensorRateHz=20, kMotorRateHz=50, kSafetyRateHz=100, kDisplayRateHz=15;
constexpr uint16_t kEmgWindowSamples=120;
constexpr float kDefaultObstacleCm=40.0f;
const char* gestureName(Gesture gesture);
}
