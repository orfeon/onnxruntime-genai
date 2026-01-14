/*
 * Copyright (c) Microsoft Corporation. All rights reserved. Licensed under the MIT License.
 */
package ai.onnxruntime.genai;

/** This class can load images from the given path or byte data and prepare them for processing. */
public class Images implements AutoCloseable {
  private long nativeHandle;

  /**
   * Construct an Images instance from a single image file path.
   *
   * @param imagePath The image file path.
   * @throws GenAIException If the call to the GenAI native API fails.
   */
  public Images(String imagePath) throws GenAIException {
    nativeHandle = loadImage(imagePath);
  }

  /**
   * Construct an Images instance from multiple image file paths.
   *
   * @param imagePaths The array of image file paths.
   * @throws GenAIException If the call to the GenAI native API fails.
   */
  public Images(String[] imagePaths) throws GenAIException {
    if (imagePaths == null || imagePaths.length == 0) {
      throw new IllegalArgumentException("imagePaths cannot be null or empty");
    }
    nativeHandle = loadImagesFromPaths(imagePaths);
  }

  /**
   * Private constructor for internal use with pre-created native handle.
   *
   * @param nativeHandle The native handle.
   */
  private Images(long nativeHandle) {
    this.nativeHandle = nativeHandle;
  }

  /**
   * Load an Images instance from a single image byte array.
   *
   * @param imageData The image data as a byte array.
   * @return A new Images instance.
   * @throws GenAIException If the call to the GenAI native API fails.
   */
  public static Images load(byte[] imageData) throws GenAIException {
    if (imageData == null || imageData.length == 0) {
      throw new IllegalArgumentException("imageData cannot be null or empty");
    }
    long handle = loadImageFromBuffer(imageData);
    return new Images(handle);
  }

  /**
   * Load an Images instance from multiple image byte arrays.
   *
   * @param imageDataArray The array of image data byte arrays.
   * @return A new Images instance.
   * @throws GenAIException If the call to the GenAI native API fails.
   */
  public static Images load(byte[][] imageDataArray) throws GenAIException {
    if (imageDataArray == null || imageDataArray.length == 0) {
      throw new IllegalArgumentException("imageDataArray cannot be null or empty");
    }
    for (int i = 0; i < imageDataArray.length; i++) {
      if (imageDataArray[i] == null || imageDataArray[i].length == 0) {
        throw new IllegalArgumentException("imageDataArray[" + i + "] cannot be null or empty");
      }
    }
    long handle = loadImagesFromBuffers(imageDataArray);
    return new Images(handle);
  }

  @Override
  public void close() {
    if (nativeHandle != 0) {
      destroyImages(nativeHandle);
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

  // Native methods for single image path (existing, renamed for clarity)
  private static native long loadImage(String imagePath) throws GenAIException;

  // Native method for multiple image paths
  private static native long loadImagesFromPaths(String[] imagePaths) throws GenAIException;

  // Native method for single image byte buffer
  private static native long loadImageFromBuffer(byte[] imageData) throws GenAIException;

  // Native method for multiple image byte buffers
  private static native long loadImagesFromBuffers(byte[][] imageDataArray) throws GenAIException;

  private static native void destroyImages(long imagesHandle);
}
