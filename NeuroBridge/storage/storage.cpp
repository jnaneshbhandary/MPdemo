#include "storage.h"
namespace NeuroBridge {
bool Storage::begin(){return prefs_.begin("neurobridge",false);}
Settings Storage::loadSettings(){Settings s; s.brightness=prefs_.getUChar("bright",s.brightness); s.motorSpeed=prefs_.getUChar("speed",s.motorSpeed); s.sensitivity=prefs_.getUChar("sens",s.sensitivity); s.obstacleCm=prefs_.getUShort("obstacle",s.obstacleCm); s.buzzer=prefs_.getBool("buzzer",s.buzzer); return s;}
CalibrationData Storage::loadCalibration(){CalibrationData c; c.offset=prefs_.getFloat("offset",c.offset); c.gain=prefs_.getFloat("gain",c.gain); c.baseline=prefs_.getFloat("baseline",c.baseline); c.noise=prefs_.getFloat("noise",c.noise); c.valid=prefs_.getBool("calvalid",false); return c;}
bool Storage::saveSettings(const Settings&s){return prefs_.putUChar("bright",s.brightness)&&prefs_.putUChar("speed",s.motorSpeed)&&prefs_.putUChar("sens",s.sensitivity)&&prefs_.putUShort("obstacle",s.obstacleCm)&&prefs_.putBool("buzzer",s.buzzer);}
bool Storage::saveCalibration(const CalibrationData&c){return prefs_.putFloat("offset",c.offset)&&prefs_.putFloat("gain",c.gain)&&prefs_.putFloat("baseline",c.baseline)&&prefs_.putFloat("noise",c.noise)&&prefs_.putBool("calvalid",c.valid);}
void Storage::resetCalibration(){prefs_.remove("offset");prefs_.remove("gain");prefs_.remove("baseline");prefs_.remove("noise");prefs_.remove("calvalid");}
void Storage::factoryReset(){prefs_.clear();}
}
