#pragma once

/// @file
/// @brief The C ABI of native image codecs, image encoders and traits, version 1.
///
/// A codec library exports a function of type `ubq_image_decoder_v1_entry` (for the imgly codecs
/// `imgly_image_decoder_v1_<codec>`) that returns a pointer to a static `ubq_image_decoder_v1`.
/// Every function in it must be thread-safe and reentrant: the engine may call them concurrently
/// from its async service. The codec never applies EXIF orientation and never converts color.
/// An encoder library does the same with `ubq_image_encoder_v1` (`imgly_image_encoder_v1_<codec>`).

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Exports a C entry point of the engine with default visibility, as `UBQ_EXPORT` does for C++. The engine links
/// statically on Windows, so it expands to nothing there.
#if !defined(_WIN32) && !defined(__CYGWIN__) && defined(__GNUC__)
#define UBQ_C_EXPORT __attribute__((visibility("default")))
#else
#define UBQ_C_EXPORT
#endif

#define UBQ_IMAGE_CODEC_ABI 1

/// The layout of `ubq_raster.pixels`. The values are part of the ABI.
/// RGBA formats are interleaved R, G, B, A. 16-bit and float samples are native-endian.
/// F16/F32 samples are scene-linear and are not tone mapped.
enum ubq_pixel_format {
  UBQ_PX_RGBA8 = 0,
  UBQ_PX_RGBA16 = 1,
  UBQ_PX_RGBAF16 = 2,
  UBQ_PX_RGBAF32 = 3,
  UBQ_PX_CMYK8 = 4,
  UBQ_PX_CMYKA16 = 5
};

/// A borrowed byte range.
typedef struct ubq_bytes {
  const uint8_t* data;
  size_t len;
} ubq_bytes;

/// What `info` reports without decoding pixels.
/// `orientation` is the EXIF orientation 1-8 (1 = as stored). `icc` is empty for an untagged image.
typedef struct ubq_image_info {
  uint32_t width, height, page_count;
  uint8_t orientation;
  ubq_bytes icc;
} ubq_image_info;

/// A decoded raster. `format` is a `ubq_pixel_format`, `stride` is in bytes, and
/// `pixels_len >= stride * height`. `pixels` and `icc` stay valid until `release(owner)`.
typedef struct ubq_raster {
  uint32_t format, width, height, stride;
  uint8_t premultiplied;
  uint8_t* pixels;
  size_t pixels_len;
  ubq_bytes icc;
  void* owner;
} ubq_raster;

/// The last two are for encoders only. `UBQ_CODEC_INVALID_OPTIONS`: an unknown key, or a value of the wrong type or
/// range in `options_json`. `UBQ_CODEC_UNSUPPORTED_PIXEL_FORMAT`: the encoder cannot take the raster's format.
typedef enum {
  UBQ_CODEC_OK = 0,
  UBQ_CODEC_UNSUPPORTED = 1,
  UBQ_CODEC_CORRUPT = 2,
  UBQ_CODEC_TOO_LARGE = 3,
  UBQ_CODEC_INVALID_OPTIONS = 4,
  UBQ_CODEC_UNSUPPORTED_PIXEL_FORMAT = 5
} ubq_codec_status;

typedef struct ubq_image_decoder_v1 {
  /// Must equal `UBQ_IMAGE_CODEC_ABI`.
  uint32_t abi_version;
  /// The codec descriptor as JSON, in the shape of the TypeScript `ImageCodecDescriptor`.
  const char* descriptor_json;
  /// Reads the header of `in`. Memory behind `out->icc` belongs to `*owner`, freed with `release`.
  ubq_codec_status (*info)(ubq_bytes in, ubq_image_info* out, void** owner);
  /// Decodes page `page` so that its longest side is at most `max_edge` pixels.
  ubq_codec_status (*decode)(ubq_bytes in, uint32_t max_edge, uint32_t page, ubq_raster* out);
  /// Frees what `info` or `decode` allocated. Called once per non-null owner.
  void (*release)(void* owner);
  /// A thread-local message for the last failure on this thread, valid until the next call.
  const char* (*last_error)(void);
} ubq_image_decoder_v1;

/// The type of the symbol a codec library exports.
typedef const ubq_image_decoder_v1* (*ubq_image_decoder_v1_entry)(void);

#define UBQ_IMAGE_ENCODER_ABI 1

typedef struct ubq_image_encoder_v1 {
  /// Must equal `UBQ_IMAGE_ENCODER_ABI`.
  uint32_t abi_version;
  /// Unique id such as `imgly.tiff`.
  const char* id;
  /// Lowercase MIME types, each ended by a NUL, the list ended by an empty string: "image/tiff\0\0".
  const char* mime_types;
  /// Encodes the whole raster `in` (unpremultiplied) with the per-format options in `options_json`,
  /// a JSON object or empty for the defaults. The bytes behind `out` belong to `*owner`, freed with `release`.
  ubq_codec_status (*encode)(const ubq_raster* in, ubq_bytes options_json, ubq_bytes* out, void** owner);
  /// Frees what `encode` allocated. Called once per non-null owner.
  void (*release)(void* owner);
  /// A thread-local message for the last failure on this thread, valid until the next call. An options
  /// failure names the key.
  const char* (*last_error)(void);
  /// The file extension without the dot, such as `tif`.
  const char* extension;
  /// The option schema as JSON (key, type, range, default per option), or null for an encoder without options.
  const char* options_schema_json;
} ubq_image_encoder_v1;

/// The type of the symbol an encoder library exports.
typedef const ubq_image_encoder_v1* (*ubq_image_encoder_v1_entry)(void);

#define UBQ_TRAIT_ABI 1

/// An optional part of the SDK, such as the TIFF decoder. Each pointer may be null.
typedef struct ubq_trait_v1 {
  /// Must equal `UBQ_TRAIT_ABI`.
  uint32_t abi_version;
  /// The trait id, such as `image_tiff_decode`.
  const char* id;
  const ubq_image_decoder_v1* image_decoder;
  const ubq_image_encoder_v1* image_encoder;
} ubq_trait_v1;

/// Adds a trait that every engine created afterwards registers. Call it before the first engine is created: from a
/// static initializer, or on Android when the library loads. `trait` and everything it points to must stay valid for
/// the life of the process. Not thread-safe: call it from one thread, while no engine is created.
UBQ_C_EXPORT void ubq_add_default_trait(const ubq_trait_v1* trait);

#ifdef __cplusplus
}
#endif
