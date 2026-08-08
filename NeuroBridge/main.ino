#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "pins.h"
#include "display/display.h"
#include "buttons/buttons.h"
#include "menu/menu.h"
#include "emg/emg.h"
#include "tinyml/tinyml.h"
#include "calibration/calibration.h"
#include "motor/motor.h"
#include "imu/imu.h"
#include "ultrasonic/ultrasonic.h"
#include "battery/battery.h"
#include "buzzer/buzzer.h"
#include "storage/storage.h"
#include "diagnostics/diagnostics.h"
#include "safety/safety.h"

using namespace NeuroBridge;
Display display; Buttons buttons; Menu menu; Calibration calibration; Diagnostics diagnostics;
Emg emg; TinyMl tinyMl; MotorDriver motors; Imu imu; Ultrasonic ultrasonic; Battery battery; Buzzer buzzer; Storage storage; Safety safety;
RuntimeState state; Settings settings; CalibrationData calibrationData;
QueueHandle_t emgQueue, inferenceQueue, sensorQueue, motorQueue, buttonQueue;
TaskHandle_t safetyTaskHandle;

class RuntimeScreen : public Screen { public: void render(Display&d,const RuntimeState&s) override { d.line(0,s.aiActive?"AI CONTROL ACTIVE":"MANUAL CONTROL"); d.line(2,String("Gesture: ")+gestureName(s.gesture));d.line(3,String("Conf: ")+String(s.confidence*100,0)+"%");d.line(4,String("Batt: ")+String(s.sensors.batteryPercent,0)+"%");d.line(5,String("F ")+String(s.sensors.frontCm,0)+"cm");d.line(7,"HOLD SELECT: STOP");} } runtimeScreen;
class EmergencyScreen : public Screen { public: void render(Display&d,const RuntimeState&s) override {d.line(0,"! EMERGENCY !");d.line(2,"MOTORS STOPPED");d.line(4,s.sensors.frontCm<settings.obstacleCm?String("OBSTACLE ")+String(s.sensors.frontCm,0)+"cm":"SAFETY FAULT");d.line(7,"SELECT: HOME");} } emergencyScreen;
class SectionScreen : public Screen { public: void render(Display&d,const RuntimeState&s) override {const char*n[]={"HOME","START CONTROL","MANUAL CONTROL","CALIBRATION","DIAGNOSTICS","SETTINGS","DEVELOPER","ABOUT"};d.line(0,n[(uint8_t)s.mode]);if(s.mode==UiMode::ManualControl){d.line(2,"UP/DOWN: SPEED");d.line(4,"SELECT: STOP");}else if(s.mode==UiMode::Settings){d.line(2,String("BRIGHTNESS ")+settings.brightness);d.line(3,String("MOTOR SPEED ")+settings.motorSpeed);d.line(4,String("OBSTACLE ")+settings.obstacleCm+"cm");}else if(s.mode==UiMode::Developer){d.line(2,"EMG LIVE");d.line(3,String("ADC ")+s.sensors.emgRaw);d.line(5,"SELECT: HOME");}else if(s.mode==UiMode::About){d.line(2,"AI POWERED WHEELCHAIR");d.line(4,"VERSION 1.0");d.line(5,"BUILD 2026");}else d.line(3,"SELECT: HOME");} } sectionScreen;

void publishMotor(const MotorCommand&c){xQueueOverwrite(motorQueue,&c);}
void emgTask(void*){TickType_t last=xTaskGetTickCount();for(;;){EmgSample s=emg.sample();xQueueOverwrite(emgQueue,&s);vTaskDelayUntil(&last,pdMS_TO_TICKS(1000/kEmgRateHz));}}
void inferenceTask(void*){float window[kEmgWindowSamples]{};uint16_t n=0;EmgSample s;TickType_t last=xTaskGetTickCount();for(;;){if(xQueueReceive(emgQueue,&s,0)==pdTRUE){window[n++]=s.filtered;if(n>=kEmgWindowSamples){InferenceResult r=tinyMl.infer(window,n);xQueueOverwrite(inferenceQueue,&r);n=0;}}vTaskDelayUntil(&last,pdMS_TO_TICKS(1000/kInferenceRateHz));}}
void sensorTask(void*){SensorSnapshot s;TickType_t last=xTaskGetTickCount();for(;;){ultrasonic.update(s);imu.update(s);battery.update(s);s.emgRaw=emg.raw();s.emgEnvelope=emg.envelope();xQueueOverwrite(sensorQueue,&s);vTaskDelayUntil(&last,pdMS_TO_TICKS(1000/kSensorRateHz));}}
void motorTask(void*){MotorCommand c;for(;;){if(xQueueReceive(motorQueue,&c,pdMS_TO_TICKS(100))==pdTRUE)motors.apply(c);}}
void safetyTask(void*){for(;;){SafetyStatus x=safety.evaluate(state);if(x.emergency){state.aiActive=false;state.motors=MotorCommand(0,0,false,millis());publishMotor(state.motors);state.mode=UiMode::Emergency;}vTaskDelay(pdMS_TO_TICKS(1000/kSafetyRateHz));}}
void displayTask(void*){for(;;){if(state.mode==UiMode::Emergency)display.setScreen(&emergencyScreen);display.render(state);vTaskDelay(pdMS_TO_TICKS(1000/kDisplayRateHz));}}
void buttonTask(void*){ButtonEvent e;for(;;){if(buttons.poll(e))xQueueSend(buttonQueue,&e,0);vTaskDelay(pdMS_TO_TICKS(10));}}

void handleButton(const ButtonEvent&e){
  if(e.button==Button::Select&&e.held){state.aiActive=false;state.mode=UiMode::Home;state.motors=MotorCommand(0,0,false,millis());publishMotor(state.motors);menu.begin(display,state);return;}
  if(state.mode==UiMode::Home){menu.input(e,state);if(state.mode==UiMode::StartControl){display.setScreen(&runtimeScreen);state.ready=true;}else if(state.mode==UiMode::Calibration)calibration.begin(display,storage,state);else if(state.mode==UiMode::Diagnostics)diagnostics.begin(display,state);else if(state.mode!=UiMode::Home)display.setScreen(&sectionScreen);}
  else if(state.mode==UiMode::Calibration){calibration.input(e,state);if(state.mode==UiMode::Home){calibrationData=storage.loadCalibration();emg.setCalibration(calibrationData.offset,calibrationData.gain);menu.begin(display,state);}}
  else if(state.mode==UiMode::Diagnostics)diagnostics.input(e,state);
  else if(state.mode==UiMode::Emergency&&e.button==Button::Select&&e.pressed){state.mode=UiMode::Home;menu.begin(display,state);}
}
void setup(){
  Serial.begin(115200);display.begin();for(uint8_t p=0;p<=100;p+=10){display.splash(p);vTaskDelay(pdMS_TO_TICKS(40));}
  Wire.begin(Pins::kI2cSda,Pins::kI2cScl);storage.begin();settings=storage.loadSettings();calibrationData=storage.loadCalibration();
  buttons.begin();emg.begin();emg.setCalibration(calibrationData.offset,calibrationData.gain);tinyMl.begin();imu.begin();ultrasonic.begin();battery.begin();motors.begin();buzzer.begin();safety.begin(settings.obstacleCm);menu.begin(display,state);state.ready=true;
  emgQueue=xQueueCreate(1,sizeof(EmgSample));inferenceQueue=xQueueCreate(1,sizeof(InferenceResult));sensorQueue=xQueueCreate(1,sizeof(SensorSnapshot));motorQueue=xQueueCreate(1,sizeof(MotorCommand));buttonQueue=xQueueCreate(4,sizeof(ButtonEvent));
  xTaskCreatePinnedToCore(emgTask,"EMG",3072,nullptr,3,nullptr,1);xTaskCreatePinnedToCore(inferenceTask,"TinyML",4096,nullptr,2,nullptr,1);xTaskCreatePinnedToCore(sensorTask,"Sensors",3072,nullptr,2,nullptr,1);xTaskCreatePinnedToCore(motorTask,"Motors",2048,nullptr,4,nullptr,0);xTaskCreatePinnedToCore(safetyTask,"Safety",3072,nullptr,5,&safetyTaskHandle,0);xTaskCreatePinnedToCore(displayTask,"Display",4096,nullptr,1,nullptr,0);xTaskCreatePinnedToCore(buttonTask,"Buttons",2048,nullptr,2,nullptr,0);
}
void loop(){InferenceResult r;SensorSnapshot s;ButtonEvent e;if(xQueueReceive(inferenceQueue,&r,0)==pdTRUE){state.gesture=r.gesture;state.confidence=r.confidence;state.lastInference=millis();if(state.aiActive){MotorCommand c(0,0,true,millis());if(r.gesture==Gesture::OpenHand)c=MotorCommand(120,120,true,millis());else if(r.gesture==Gesture::LightFist)c=MotorCommand(-100,-100,true,millis());else if(r.gesture==Gesture::StrongFist)c=MotorCommand(150,-150,true,millis());state.motors=c;publishMotor(c);}}if(xQueueReceive(sensorQueue,&s,0)==pdTRUE)state.sensors=s;while(xQueueReceive(buttonQueue,&e,0)==pdTRUE)handleButton(e);buzzer.update();vTaskDelay(pdMS_TO_TICKS(2));}
