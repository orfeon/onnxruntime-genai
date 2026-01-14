/*
 * Copyright (c) Microsoft Corporation. All rights reserved.
 * Licensed under the MIT License.
 */
#include "ai_onnxruntime_genai_Images.h"

#include "ort_genai_c.h"
#include "utils.h"

using namespace Helpers;

/*
 * Class:     ai_onnxruntime_genai_Images
 * Method:    loadImage
 * Signature: (Ljava/lang/String;)J
 */
JNIEXPORT jlong JNICALL
Java_ai_onnxruntime_genai_Images_loadImage(JNIEnv* env, jclass clazz, jstring image_path) {
  CString path(env, image_path);

  OgaImages* images = nullptr;
  if (ThrowIfError(env, OgaLoadImage(path, &images))) {
    return 0;
  }

  return reinterpret_cast<jlong>(images);
}

/*
 * Class:     ai_onnxruntime_genai_Images
 * Method:    loadImagesFromPaths
 * Signature: ([Ljava/lang/String;)J
 */
JNIEXPORT jlong JNICALL
Java_ai_onnxruntime_genai_Images_loadImagesFromPaths(JNIEnv* env, jclass clazz, jobjectArray image_paths) {
  jsize length = env->GetArrayLength(image_paths);

  // Convert Java String[] to C string array
  const char** paths = new const char*[length];
  for (jsize i = 0; i < length; i++) {
    jstring path_jstring = reinterpret_cast<jstring>(env->GetObjectArrayElement(image_paths, i));
    const char* path_c_str = env->GetStringUTFChars(path_jstring, nullptr);
    paths[i] = strdup(path_c_str);
    env->ReleaseStringUTFChars(path_jstring, path_c_str);
    env->DeleteLocalRef(path_jstring);
  }

  // Create OgaStringArray from paths
  OgaStringArray* string_array = nullptr;
  OgaResult* result = OgaCreateStringArrayFromStrings(paths, static_cast<size_t>(length), &string_array);
  if (ThrowIfError(env, result)) {
    for (jsize i = 0; i < length; i++) {
      free((void*)paths[i]);
    }
    delete[] paths;
    return 0;
  }

  // Load images from paths
  OgaImages* images = nullptr;
  result = OgaLoadImages(string_array, &images);

  // Cleanup
  OgaDestroyStringArray(string_array);
  for (jsize i = 0; i < length; i++) {
    free((void*)paths[i]);
  }
  delete[] paths;

  if (ThrowIfError(env, result)) {
    return 0;
  }

  return reinterpret_cast<jlong>(images);
}

/*
 * Class:     ai_onnxruntime_genai_Images
 * Method:    loadImageFromBuffer
 * Signature: ([B)J
 */
JNIEXPORT jlong JNICALL
Java_ai_onnxruntime_genai_Images_loadImageFromBuffer(JNIEnv* env, jclass clazz, jbyteArray image_data) {
  jsize length = env->GetArrayLength(image_data);
  jbyte* data = env->GetByteArrayElements(image_data, nullptr);

  const void* image_data_ptr = reinterpret_cast<const void*>(data);
  size_t image_data_size = static_cast<size_t>(length);

  OgaImages* images = nullptr;
  OgaResult* result = OgaLoadImagesFromBuffers(&image_data_ptr, &image_data_size, 1, &images);

  env->ReleaseByteArrayElements(image_data, data, JNI_ABORT);

  if (ThrowIfError(env, result)) {
    return 0;
  }

  return reinterpret_cast<jlong>(images);
}

/*
 * Class:     ai_onnxruntime_genai_Images
 * Method:    loadImagesFromBuffers
 * Signature: ([[B)J
 */
JNIEXPORT jlong JNICALL
Java_ai_onnxruntime_genai_Images_loadImagesFromBuffers(JNIEnv* env, jclass clazz, jobjectArray image_data_array) {
  jsize count = env->GetArrayLength(image_data_array);

  // Allocate arrays for data pointers and sizes
  const void** data_ptrs = new const void*[count];
  size_t* data_sizes = new size_t[count];
  jbyteArray* byte_arrays = new jbyteArray[count];
  jbyte** byte_data = new jbyte*[count];

  // Get each byte array from the 2D array
  for (jsize i = 0; i < count; i++) {
    byte_arrays[i] = reinterpret_cast<jbyteArray>(env->GetObjectArrayElement(image_data_array, i));
    jsize length = env->GetArrayLength(byte_arrays[i]);
    byte_data[i] = env->GetByteArrayElements(byte_arrays[i], nullptr);
    data_ptrs[i] = reinterpret_cast<const void*>(byte_data[i]);
    data_sizes[i] = static_cast<size_t>(length);
  }

  // Load images from buffers
  OgaImages* images = nullptr;
  OgaResult* result = OgaLoadImagesFromBuffers(data_ptrs, data_sizes, static_cast<size_t>(count), &images);

  // Release all byte arrays
  for (jsize i = 0; i < count; i++) {
    env->ReleaseByteArrayElements(byte_arrays[i], byte_data[i], JNI_ABORT);
    env->DeleteLocalRef(byte_arrays[i]);
  }

  // Cleanup
  delete[] data_ptrs;
  delete[] data_sizes;
  delete[] byte_arrays;
  delete[] byte_data;

  if (ThrowIfError(env, result)) {
    return 0;
  }

  return reinterpret_cast<jlong>(images);
}

/*
 * Class:     ai_onnxruntime_genai_Images
 * Method:    destroyImages
 * Signature: (J)V
 */
JNIEXPORT void JNICALL
Java_ai_onnxruntime_genai_Images_destroyImages(JNIEnv* env, jclass clazz, jlong native_handle) {
  OgaDestroyImages(reinterpret_cast<OgaImages*>(native_handle));
}
