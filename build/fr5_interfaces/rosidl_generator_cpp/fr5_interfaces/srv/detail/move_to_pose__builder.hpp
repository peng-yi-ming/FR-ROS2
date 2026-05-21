// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from fr5_interfaces:srv/MoveToPose.idl
// generated code does not contain a copyright notice

#ifndef FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__BUILDER_HPP_
#define FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "fr5_interfaces/srv/detail/move_to_pose__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace fr5_interfaces
{

namespace srv
{

namespace builder
{

class Init_MoveToPose_Request_duration
{
public:
  explicit Init_MoveToPose_Request_duration(::fr5_interfaces::srv::MoveToPose_Request & msg)
  : msg_(msg)
  {}
  ::fr5_interfaces::srv::MoveToPose_Request duration(::fr5_interfaces::srv::MoveToPose_Request::_duration_type arg)
  {
    msg_.duration = std::move(arg);
    return std::move(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Request msg_;
};

class Init_MoveToPose_Request_yaw
{
public:
  explicit Init_MoveToPose_Request_yaw(::fr5_interfaces::srv::MoveToPose_Request & msg)
  : msg_(msg)
  {}
  Init_MoveToPose_Request_duration yaw(::fr5_interfaces::srv::MoveToPose_Request::_yaw_type arg)
  {
    msg_.yaw = std::move(arg);
    return Init_MoveToPose_Request_duration(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Request msg_;
};

class Init_MoveToPose_Request_pitch
{
public:
  explicit Init_MoveToPose_Request_pitch(::fr5_interfaces::srv::MoveToPose_Request & msg)
  : msg_(msg)
  {}
  Init_MoveToPose_Request_yaw pitch(::fr5_interfaces::srv::MoveToPose_Request::_pitch_type arg)
  {
    msg_.pitch = std::move(arg);
    return Init_MoveToPose_Request_yaw(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Request msg_;
};

class Init_MoveToPose_Request_roll
{
public:
  explicit Init_MoveToPose_Request_roll(::fr5_interfaces::srv::MoveToPose_Request & msg)
  : msg_(msg)
  {}
  Init_MoveToPose_Request_pitch roll(::fr5_interfaces::srv::MoveToPose_Request::_roll_type arg)
  {
    msg_.roll = std::move(arg);
    return Init_MoveToPose_Request_pitch(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Request msg_;
};

class Init_MoveToPose_Request_z
{
public:
  explicit Init_MoveToPose_Request_z(::fr5_interfaces::srv::MoveToPose_Request & msg)
  : msg_(msg)
  {}
  Init_MoveToPose_Request_roll z(::fr5_interfaces::srv::MoveToPose_Request::_z_type arg)
  {
    msg_.z = std::move(arg);
    return Init_MoveToPose_Request_roll(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Request msg_;
};

class Init_MoveToPose_Request_y
{
public:
  explicit Init_MoveToPose_Request_y(::fr5_interfaces::srv::MoveToPose_Request & msg)
  : msg_(msg)
  {}
  Init_MoveToPose_Request_z y(::fr5_interfaces::srv::MoveToPose_Request::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_MoveToPose_Request_z(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Request msg_;
};

class Init_MoveToPose_Request_x
{
public:
  Init_MoveToPose_Request_x()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MoveToPose_Request_y x(::fr5_interfaces::srv::MoveToPose_Request::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_MoveToPose_Request_y(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::fr5_interfaces::srv::MoveToPose_Request>()
{
  return fr5_interfaces::srv::builder::Init_MoveToPose_Request_x();
}

}  // namespace fr5_interfaces


namespace fr5_interfaces
{

namespace srv
{

namespace builder
{

class Init_MoveToPose_Response_message
{
public:
  explicit Init_MoveToPose_Response_message(::fr5_interfaces::srv::MoveToPose_Response & msg)
  : msg_(msg)
  {}
  ::fr5_interfaces::srv::MoveToPose_Response message(::fr5_interfaces::srv::MoveToPose_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Response msg_;
};

class Init_MoveToPose_Response_success
{
public:
  Init_MoveToPose_Response_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MoveToPose_Response_message success(::fr5_interfaces::srv::MoveToPose_Response::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_MoveToPose_Response_message(msg_);
  }

private:
  ::fr5_interfaces::srv::MoveToPose_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::fr5_interfaces::srv::MoveToPose_Response>()
{
  return fr5_interfaces::srv::builder::Init_MoveToPose_Response_success();
}

}  // namespace fr5_interfaces

#endif  // FR5_INTERFACES__SRV__DETAIL__MOVE_TO_POSE__BUILDER_HPP_
