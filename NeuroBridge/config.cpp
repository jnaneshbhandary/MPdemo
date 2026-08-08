#include "config.h"
namespace NeuroBridge { const char* gestureName(Gesture g) { switch(g) { case Gesture::Rest:return "REST"; case Gesture::OpenHand:return "OPEN"; case Gesture::LightFist:return "LIGHT FIST"; case Gesture::StrongFist:return "STRONG FIST"; default:return "UNKNOWN"; } } }
