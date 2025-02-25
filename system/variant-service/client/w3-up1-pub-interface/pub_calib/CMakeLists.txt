yaaa_add_interface(
  NAME CalibrationPub.interfaces
  CPP_INCLUDE_DIRS include
    ../pub_degrade/include/calibration
    ../pub_degrade/include/common
    ../pub_ara_com_gw/include/ara_com_gw
    ../pub_sensor_abst/include
  LINK_LIBRARIES vfc::vfc
)
