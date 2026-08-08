#include "emg.h"
#include "pins.h"
namespace NeuroBridge { bool Emg::begin(){analogReadResolution(12); pinMode(Pins::kEmgAdc,INPUT); return true;} void Emg::setCalibration(float o,float g){offset_=o;gain_=g;} EmgSample Emg::sample(){lastRaw_=analogRead(Pins::kEmgAdc);lastEnvelope_=filter_.update((lastRaw_-offset_)*gain_);return {micros(),lastRaw_,lastEnvelope_};} }
