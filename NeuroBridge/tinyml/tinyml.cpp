#include "tinyml.h"
namespace NeuroBridge {
bool TinyMl::begin(){
#if __has_include("model_data.h")
  modelLoaded_=true;
#else
  modelLoaded_=false;
#endif
  return true;
}
InferenceResult TinyMl::infer(const float*s,size_t n){InferenceResult r; uint32_t t=micros(); if(!s||!n)return r; float sum=0,peak=0; for(size_t i=0;i<n;i++){float v=fabsf(s[i]);sum+=v;if(v>peak)peak=v;} float mean=sum/n; r.gesture=mean<35?Gesture::Rest:(peak>650?Gesture::StrongFist:(mean>220?Gesture::LightFist:Gesture::OpenHand)); r.confidence=modelLoaded_?0.80f:0.55f; r.valid=true; r.durationUs=micros()-t; return r;}
}
