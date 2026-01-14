/*
 * Copyright (c) Microsoft Corporation. All rights reserved.
 * Licensed under the MIT License.
 */
#include "ai_onnxruntime_genai_Audios.h"

#include "ort_genai_c.h"
#include "utils.h"

using namespace Helpers;

/*
 * Class:     ai_onnxruntime_genai_Audios
 * Method:    loadAudio
 * Signature: (Ljava/lang/String;)J
 */
JNIEXPORT jlong JNICALL
Java_ai_onnxruntime_genai_Audios_loadAudio(JNIEnv* env, jclass clazz, jstring audio_path) {
  CString path(env, audio_path);

  OgaAudios* audios = nullptr;
  if (ThrowIfError(env, OgaLoadAudio(path, &audios))) {
    return 0;
  }

  return reinterpret_cast<jlong>(audios);
}

/*
 * Class:     ai_onnxruntime_genai_Audios
 * Method:    loadAudiosFromPaths
 * Signature: ([Ljava/lang/String;)J
 */
JNIEXPORT jlong JNICALL
Java_ai_onnxruntime_genai_Audios_loadAudiosFromPaths(JNIEnv* env, jclass clazz, jobjectArray audio_paths) {
  jsize length = env->GetArrayLength(audio_paths);

  // Convert Java String[] to C string array
  const char** paths = new const char*[length];
  for (jsize i = 0; i < length; i++) {
    jstring path_jstring = reinterpret_cast<jstring>(env->GetObjectArrayElement(audio_paths, i));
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

  // Load audios from paths
  OgaAudios* audios = nullptr;
  result = OgaLoadAudios(string_array, &audios);

  // Cleanup
  OgaDestroyStringArray(string_array);
  for (jsize i = 0; i < length; i++) {
    free((void*)paths[i]);
  }
  delete[] paths;

  if (ThrowIfError(env, result)) {
    return 0;
  }

  return reinterpret_cast<jlong>(audios);
}

/*
 * Class:     ai_onnxruntime_genai_Audios
 * Method:    loadAudioFromBuffer
 * Signature: ([B)J
 */
JNIEXPORT jlong JNICALL
Java_ai_onnxruntime_genai_Audios_loadAudioFromBuffer(JNIEnv* env, jclass clazz, jbyteArray audio_data) {
  jsize length = env->GetArrayLength(audio_data);
  jbyte* data = env->GetByteArrayElements(audio_data, nullptr);

  const void* audio_data_ptr = reinterpret_cast<const void*>(data);
  size_t audio_data_size = static_cast<size_t>(length);

  OgaAudios* audios = nullptr;
  OgaResult* result = OgaLoadAudiosFromBuffers(&audio_data_ptr, &audio_data_size, 1, &audios);

  env->ReleaseByteArrayElements(audio_data, data, JNI_ABORT);

  if (ThrowIfError(env, result)) {
    return 0;
  }

  return reinterpret_cast<jlong>(audios);
}

/*
 * Class:     ai_onnxruntime_genai_Audios
 * Method:    loadAudiosFromBuffers
 * Signature: ([[B)J
 */
JNIEXPORT jlong JNICALL
Java_ai_onnxruntime_genai_Audios_loadAudiosFromBuffers(JNIEnv* env, jclass clazz, jobjectArray audio_data_array) {
  jsize count = env->GetArrayLength(audio_data_array);

  // Allocate arrays for data pointers and sizes
  const void** data_ptrs = new const void*[count];
  size_t* data_sizes = new size_t[count];
  jbyteArray* byte_arrays = new jbyteArray[count];
  jbyte** byte_data = new jbyte*[count];

  // Get each byte array from the 2D array
  for (jsize i = 0; i < count; i++) {
    byte_arrays[i] = reinterpret_cast<jbyteArray>(env->GetObjectArrayElement(audio_data_array, i));
    jsize length = env->GetArrayLength(byte_arrays[i]);
    byte_data[i] = env->GetByteArrayElements(byte_arrays[i], nullptr);
    data_ptrs[i] = reinterpret_cast<const void*>(byte_data[i]);
    data_sizes[i] = static_cast<size_t>(length);
  }

  // Load audios from buffers
  OgaAudios* audios = nullptr;
  OgaResult* result = OgaLoadAudiosFromBuffers(data_ptrs, data_sizes, static_cast<size_t>(count), &audios);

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

  return reinterpret_cast<jlong>(audios);
}

/*
 * Class:     ai_onnxruntime_genai_Audios
 * Method:    destroyAudios
 * Signature: (J)V
 */
JNIEXPORT void JNICALL
Java_ai_onnxruntime_genai_Audios_destroyAudios(JNIEnv* env, jclass clazz, jlong native_handle) {
  OgaDestroyAudios(reinterpret_cast<OgaAudios*>(native_handle));
}
