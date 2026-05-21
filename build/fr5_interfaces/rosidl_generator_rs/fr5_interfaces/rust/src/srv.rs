#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};




// Corresponds to fr5_interfaces__srv__MoveToPose_Request

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MoveToPose_Request {
    /// mm，或像素 u (用于 /move_to_pixel)
    pub x: f64,

    /// mm，或像素 v
    pub y: f64,

    /// mm，默认使用标定平面高度
    pub z: f64,

    /// deg，默认 180 (夹爪垂直向下)
    pub roll: f64,

    /// deg，默认 0
    pub pitch: f64,

    /// deg，默认 0
    pub yaw: f64,

    /// 运动时间 秒，默认 2.0
    pub duration: f64,

}



impl Default for MoveToPose_Request {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::MoveToPose_Request::default())
  }
}

impl rosidl_runtime_rs::Message for MoveToPose_Request {
  type RmwMsg = super::srv::rmw::MoveToPose_Request;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        x: msg.x,
        y: msg.y,
        z: msg.z,
        roll: msg.roll,
        pitch: msg.pitch,
        yaw: msg.yaw,
        duration: msg.duration,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      x: msg.x,
      y: msg.y,
      z: msg.z,
      roll: msg.roll,
      pitch: msg.pitch,
      yaw: msg.yaw,
      duration: msg.duration,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      x: msg.x,
      y: msg.y,
      z: msg.z,
      roll: msg.roll,
      pitch: msg.pitch,
      yaw: msg.yaw,
      duration: msg.duration,
    }
  }
}


// Corresponds to fr5_interfaces__srv__MoveToPose_Response

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MoveToPose_Response {

    // This member is not documented.
    #[allow(missing_docs)]
    pub success: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub message: std::string::String,

}



impl Default for MoveToPose_Response {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::MoveToPose_Response::default())
  }
}

impl rosidl_runtime_rs::Message for MoveToPose_Response {
  type RmwMsg = super::srv::rmw::MoveToPose_Response;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        success: msg.success,
        message: msg.message.as_str().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      success: msg.success,
        message: msg.message.as_str().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      success: msg.success,
      message: msg.message.to_string(),
    }
  }
}






#[link(name = "fr5_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_service_type_support_handle__fr5_interfaces__srv__MoveToPose() -> *const std::ffi::c_void;
}

// Corresponds to fr5_interfaces__srv__MoveToPose
#[allow(missing_docs, non_camel_case_types)]
pub struct MoveToPose;

impl rosidl_runtime_rs::Service for MoveToPose {
    type Request = MoveToPose_Request;
    type Response = MoveToPose_Response;

    fn get_type_support() -> *const std::ffi::c_void {
        // SAFETY: No preconditions for this function.
        unsafe { rosidl_typesupport_c__get_service_type_support_handle__fr5_interfaces__srv__MoveToPose() }
    }
}


