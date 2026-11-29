#pragma once
struct FusionAlmanac41TestResult { int mChecks; int mFailures; };
FusionAlmanac41TestResult RunFusionAlmanac41Tests(const char* catalogDirectory = nullptr);
