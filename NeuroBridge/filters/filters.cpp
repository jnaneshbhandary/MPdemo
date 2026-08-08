#include "filters.h"
namespace NeuroBridge { float EmgFilter::update(float s){dc_ += 0.01f*(s-dc_); envelope_ += 0.12f*(fabsf(s-dc_)-envelope_); return envelope_;} void EmgFilter::reset(){dc_=envelope_=0;} }
