// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from fr5_interfaces:srv/MoveToPose.idl
// generated code does not contain a copyright notice

#ifndef FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__STRUCT_H_
#define FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in srv/MoveToPose in the package fr5_interfaces.
typedef struct fr5_interfaces__srv__MoveToPose_Request
{
  /// mm，或像素 u (用于 /move_to_pixel)
  double x;
  /// mm，或像素 v
  double y;
  /// mm，默认使用标定平面高度
  double z;
  /// deg，默认 180 (夹爪垂直向下)
  double roll;
  /// deg，默认 0
  double pitch;
  /// deg，默认 0
  double yaw;
  /// 运动时间 秒，默认 2.0
  double duration;
} fr5_interfaces__srv__MoveToPose_Request;

// Struct for a sequence of fr5_interfaces__srv__MoveToPose_Request.
typedef struct fr5_interfaces__srv__MoveToPose_Request__Sequence
{
  fr5_interfaces__srv__MoveToPose_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} fr5_interfaces__srv__MoveToPose_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'message'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/MoveToPose in the package fr5_interfaces.
typedef struct fr5_interfaces__srv__MoveToPose_Response
{
  bool success;
  rosidl_runtime_c__String message;
} fr5_interfaces__srv__MoveToPose_Response;

// Struct for a sequence of fr5_interfaces__srv__MoveToPose_Response.
typedef struct fr5_interfaces__srv__MoveToPose_Response__Sequence
{
  fr5_interfaces__srv__MoveToPose_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} fr5_interfaces__srv__MoveToPose_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__STRUCT_H_
