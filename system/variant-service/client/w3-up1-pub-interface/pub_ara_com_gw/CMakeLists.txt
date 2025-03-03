yaaa_add_interface(
  NAME AraComGwPub.interfaces
  CPP_INCLUDE_DIRS include
    include/fct_fusion
    ../pub_degrade/include/common
    ../pub_degrade/include/calibration
    ../pub_camera/camere_provider/include
  LINK_LIBRARIES vfc::vfc
)
