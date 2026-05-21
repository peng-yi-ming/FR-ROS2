// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from fr5_interfaces:srv/MoveToPose.idl
// generated code does not contain a copyright notice

#ifndef FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__TRAITS_HPP_
#define FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "fr5_interfaces/srv/detail/move_to_pose__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace fr5_interfaces
{

namespace srv
{

inline void to_flow_style_yaml(
  const MoveToPose_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: x
  {
    out << "x: ";
    rosidl_generator_traits::value_to_yaml(msg.x, out);
    out << ", ";
  }

  // member: y
  {
    out << "y: ";
    rosidl_generator_traits::value_to_yaml(msg.y, out);
    out << ", ";
  }

  // member: z
  {
    out << "z: ";
    rosidl_generator_traits::value_to_yaml(msg.z, out);
    out << ", ";
  }

  // member: roll
  {
    out << "roll: ";
    rosidl_generator_traits::value_to_yaml(msg.roll, out);
    out << ", ";
  }

  // member: pitch
  {
    out << "pitch: ";
    rosidl_generator_traits::value_to_yaml(msg.pitch, out);
    out << ", ";
  }

  // member: yaw
  {
    out << "yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw, out);
    out << ", ";
  }

  // member: duration
  {
    out << "duration: ";
    rosidl_generator_traits::value_to_yaml(msg.duration, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const MoveToPose_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "x: ";
    rosidl_generator_traits::value_to_yaml(msg.x, out);
    out << "\n";
  }

  // member: y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "y: ";
    rosidl_generator_traits::value_to_yaml(msg.y, out);
    out << "\n";
  }

  // member: z
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "z: ";
    rosidl_generator_traits::value_to_yaml(msg.z, out);
    out << "\n";
  }

  // member: roll
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "roll: ";
    rosidl_generator_traits::value_to_yaml(msg.roll, out);
    out << "\n";
  }

  // member: pitch
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pitch: ";
    rosidl_generator_traits::value_to_yaml(msg.pitch, out);
    out << "\n";
  }

  // member: yaw
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw, out);
    out << "\n";
  }

  // member: duration
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "duration: ";
    rosidl_generator_traits::value_to_yaml(msg.duration, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const MoveToPose_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace fr5_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use fr5_interfaces::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const fr5_interfaces::srv::MoveToPose_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  fr5_interfaces::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use fr5_interfaces::srv::to_yaml() instead")]]
inline std::string to_yaml(const fr5_interfaces::srv::MoveToPose_Request & msg)
{
  return fr5_interfaces::srv::to_yaml(msg);
}

template<>
inline const char * data_type<fr5_interfaces::srv::MoveToPose_Request>()
{
  return "fr5_interfaces::srv::MoveToPose_Request";
}

template<>
inline const char * name<fr5_interfaces::srv::MoveToPose_Request>()
{
  return "fr5_interfaces/srv/MoveToPose_Request";
}

template<>
struct has_fixed_size<fr5_interfaces::srv::MoveToPose_Request>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<fr5_interfaces::srv::MoveToPose_Request>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<fr5_interfaces::srv::MoveToPose_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace fr5_interfaces
{

namespace srv
{

inline void to_flow_style_yaml(
  const MoveToPose_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: success
  {
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << ", ";
  }

  // member: message
  {
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const MoveToPose_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: success
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << "\n";
  }

  // member: message
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const MoveToPose_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace fr5_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use fr5_interfaces::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const fr5_interfaces::srv::MoveToPose_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  fr5_interfaces::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use fr5_interfaces::srv::to_yaml() instead")]]
inline std::string to_yaml(const fr5_interfaces::srv::MoveToPose_Response & msg)
{
  return fr5_interfaces::srv::to_yaml(msg);
}

template<>
inline const char * data_type<fr5_interfaces::srv::MoveToPose_Response>()
{
  return "fr5_interfaces::srv::MoveToPose_Response";
}

template<>
inline const char * name<fr5_interfaces::srv::MoveToPose_Response>()
{
  return "fr5_interfaces/srv/MoveToPose_Response";
}

template<>
struct has_fixed_size<fr5_interfaces::srv::MoveToPose_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<fr5_interfaces::srv::MoveToPose_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<fr5_interfaces::srv::MoveToPose_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<fr5_interfaces::srv::MoveToPose>()
{
  return "fr5_interfaces::srv::MoveToPose";
}

template<>
inline const char * name<fr5_interfaces::srv::MoveToPose>()
{
  return "fr5_interfaces/srv/MoveToPose";
}

template<>
struct has_fixed_size<fr5_interfaces::srv::MoveToPose>
  : std::integral_constant<
    bool,
    has_fixed_size<fr5_interfaces::srv::MoveToPose_Request>::value &&
    has_fixed_size<fr5_interfaces::srv::MoveToPose_Response>::value
  >
{
};

template<>
struct has_bounded_size<fr5_interfaces::srv::MoveToPose>
  : std::integral_constant<
    bool,
    has_bounded_size<fr5_interfaces::srv::MoveToPose_Request>::value &&
    has_bounded_size<fr5_interfaces::srv::MoveToPose_Response>::value
  >
{
};

template<>
struct is_service<fr5_interfaces::srv::MoveToPose>
  : std::true_type
{
};

template<>
struct is_service_request<fr5_interfaces::srv::MoveToPose_Request>
  : std::true_type
{
};

template<>
struct is_service_response<fr5_interfaces::srv::MoveToPose_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__TRAITS_HPP_
