#pragma once
class Plant;
namespace LawnFusion {
bool AssignNativeSourcePuffPlace41(Plant*,bool existing=false); // Actual SetPuffTransform; placement/OnMove callers own the native reset first.
}
