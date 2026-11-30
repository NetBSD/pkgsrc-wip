$NetBSD$

../dng_sdk/source/dng_resample.cpp: In member function 'void dng_resample_weights::Initialize(real64, const dng_resample_function&, dng_memory_allocator&)':
../dng_sdk/source/dng_resample.cpp:167:14: error: 'isfinite' was not declared in this scope; did you mean 'std::isfinite'?
  167 |         if (!isfinite (scale))
      |              ^~~~~~~~
      |              std::isfinite

--- dng_sdk/source/dng_resample.cpp.orig	2026-11-30 16:18:13.180763619 +0000
+++ dng_sdk/source/dng_resample.cpp
@@ -162,7 +162,7 @@ void dng_resample_weights::Initialize (real64 scale,
 	
 	// Ensure scale is positive and finite.
 
-	if (!isfinite (scale))
+	if (!std::isfinite (scale))
 		{
 
 		ThrowProgramError ("scale not finite");
