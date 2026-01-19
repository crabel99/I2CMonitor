#ifndef UNITY_CONFIG_H
#define UNITY_CONFIG_H

// Unity configuration for embedded testing
// This file provides platform-specific configurations for Unity test framework

// For SAMD, we need to use extern "C" declarations for compatibility
#ifdef __cplusplus
extern "C"
{
#endif

    // Forward declare the output functions for C compatibility
    void unity_output_char(char c);
    void unity_output_start(void);
    void unity_output_complete(void);

// Define Unity output macros (must be outside any conditional blocks)
#define UNITY_OUTPUT_CHAR(a) unity_output_char(a)
#define UNITY_OUTPUT_START() unity_output_start()
#define UNITY_OUTPUT_COMPLETE() unity_output_complete()

#ifdef __cplusplus
}
#endif

// Disable floating point support if needed (saves memory on embedded systems)
// #define UNITY_EXCLUDE_FLOAT
// #define UNITY_EXCLUDE_DOUBLE

// Enable support for 64-bit integers
#define UNITY_SUPPORT_64

// Pointer width for this platform (32-bit ARM)
#define UNITY_POINTER_WIDTH 32

#endif // UNITY_CONFIG_H
