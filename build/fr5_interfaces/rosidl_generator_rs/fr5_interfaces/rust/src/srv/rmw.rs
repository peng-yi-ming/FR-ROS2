#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



#[link(name = "fr5_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__fr5_interfaces__srv__MoveToPose_Request() -> *const std::ffi::c_void;
}

#[link(name = "fr5_interfaces__rosidl_generator_c")]
extern "C" {
    fn fr5_interfaces__srv__MoveToPose_Request__init(msg: *mut MoveToPose_Request) -> bool;
    fn fr5_interfaces__srv__MoveToPose_Request__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MoveToPose_Request>, size: usize) -> bool;
    fn fr5_interfaces__srv__MoveToPose_Request__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MoveToPose_Request>);
    fn fr5_interfaces__srv__MoveToPose_Request__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MoveToPose_Request>, out_seq: *mut rosidl_runtime_rs::Sequence<MoveToPose_Request>) -> bool;
}

// Corresponds to fr5_interfaces__srv__MoveToPose_Request
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !fr5_interfaces__srv__MoveToPose_Request__init(&mut msg as *mut _) {
        panic!("Call to fr5_interfaces__srv__MoveToPose_Request__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MoveToPose_Request {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { fr5_interfaces__srv__MoveToPose_Request__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { fr5_interfaces__srv__MoveToPose_Request__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { fr5_interfaces__srv__MoveToPose_Request__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MoveToPose_Request {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MoveToPose_Request where Self: Sized {
  const TYPE_NAME: &'static str = "fr5_interfaces/srv/MoveToPose_Request";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__fr5_interfaces__srv__MoveToPose_Request() }
  }
}


#[link(name = "fr5_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__fr5_interfaces__srv__MoveToPose_Response() -> *const std::ffi::c_void;
}

#[link(name = "fr5_interfaces__rosidl_generator_c")]
extern "C" {
    fn fr5_interfaces__srv__MoveToPose_Response__init(msg: *mut MoveToPose_Response) -> bool;
    fn fr5_interfaces__srv__MoveToPose_Response__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MoveToPose_Response>, size: usize) -> bool;
    fn fr5_interfaces__srv__MoveToPose_Response__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MoveToPose_Response>);
    fn fr5_interfaces__srv__MoveToPose_Response__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MoveToPose_Response>, out_seq: *mut rosidl_runtime_rs::Sequence<MoveToPose_Response>) -> bool;
}

// Corresponds to fr5_interfaces__srv__MoveToPose_Response
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MoveToPose_Response {

    // This member is not documented.
    #[allow(missing_docs)]
    pub success: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub message: rosidl_runtime_rs::String,

}



impl Default for MoveToPose_Response {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !fr5_interfaces__srv__MoveToPose_Response__init(&mut msg as *mut _) {
        panic!("Call to fr5_interfaces__srv__MoveToPose_Response__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MoveToPose_Response {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { fr5_interfaces__srv__MoveToPose_Response__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { fr5_interfaces__srv__MoveToPose_Response__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { fr5_interfaces__srv__MoveToPose_Response__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MoveToPose_Response {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MoveToPose_Response where Self: Sized {
  const TYPE_NAME: &'static str = "fr5_interfaces/srv/MoveToPose_Response";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__fr5_interfaces__srv__MoveToPose_Response() }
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


