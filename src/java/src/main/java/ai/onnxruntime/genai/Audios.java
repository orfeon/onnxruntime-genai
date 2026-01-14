/*
 * Copyright (c) Microsoft Corporation. All rights reserved. Licensed under the MIT License.
 */
package ai.onnxruntime.genai;

/** This class can load audios from the given path or byte data and prepare them for processing. */
public class Audios implements AutoCloseable {
  private long nativeHandle;

  /**
   * Construct an Audios instance from a single audio file path.
   *
   * @param audioPath The audio file path.
   * @throws GenAIException If the call to the GenAI native API fails.
   */
  public Audios(String audioPath) throws GenAIException {
    nativeHandle = loadAudio(audioPath);
  }

  /**
   * Construct an Audios instance from multiple audio file paths.
   *
   * @param audioPaths The array of audio file paths.
   * @throws GenAIException If the call to the GenAI native API fails.
   */
  public Audios(String[] audioPaths) throws GenAIException {
    if (audioPaths == null || audioPaths.length == 0) {
      throw new IllegalArgumentException("audioPaths cannot be null or empty");
    }
    nativeHandle = loadAudiosFromPaths(audioPaths);
  }

  /**
   * Private constructor for internal use with pre-created native handle.
   *
   * @param nativeHandle The native handle.
   */
  private Audios(long nativeHandle) {
    this.nativeHandle = nativeHandle;
  }

  /**
   * Load an Audios instance from a single audio byte array.
   *
   * @param audioData The audio data as a byte array.
   * @return A new Audios instance.
   * @throws GenAIException If the call to the GenAI native API fails.
   */
  public static Audios load(byte[] audioData) throws GenAIException {
    if (audioData == null || audioData.length == 0) {
      throw new IllegalArgumentException("audioData cannot be null or empty");
    }
    long handle = loadAudioFromBuffer(audioData);
    return new Audios(handle);
  }

  /**
   * Load an Audios instance from multiple audio byte arrays.
   *
   * @param audioDataArray The array of audio data byte arrays.
   * @return A new Audios instance.
   * @throws GenAIException If the call to the GenAI native API fails.
   */
  public static Audios load(byte[][] audioDataArray) throws GenAIException {
    if (audioDataArray == null || audioDataArray.length == 0) {
      throw new IllegalArgumentException("audioDataArray cannot be null or empty");
    }
    for (int i = 0; i < audioDataArray.length; i++) {
      if (audioDataArray[i] == null || audioDataArray[i].length == 0) {
        throw new IllegalArgumentException("audioDataArray[" + i + "] cannot be null or empty");
      }
    }
    long handle = loadAudiosFromBuffers(audioDataArray);
    return new Audios(handle);
  }

  @Override
  public void close() {
    if (nativeHandle != 0) {
      destroyAudios(nativeHandle);
      nativeHandle = 0;
    }
  }

  long nativeHandle() {
    return nativeHandle;
  }

  static {
    try {
      GenAI.init();
    } catch (Exception e) {
      throw new RuntimeException("Failed to load onnxruntime-genai native libraries", e);
    }
  }

  // Native method for single audio path
  private static native long loadAudio(String audioPath) throws GenAIException;

  // Native method for multiple audio paths
  private static native long loadAudiosFromPaths(String[] audioPaths) throws GenAIException;

  // Native method for single audio byte buffer
  private static native long loadAudioFromBuffer(byte[] audioData) throws GenAIException;

  // Native method for multiple audio byte buffers
  private static native long loadAudiosFromBuffers(byte[][] audioDataArray) throws GenAIException;

  private static native void destroyAudios(long audiosHandle);
}
