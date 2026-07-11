set(DASH_PLUGINS
    brightness/mocked
    brightness/official_rpi
    radio/rtl_sdr
    vehicle/test
)

FOREACH(plugin_path ${DASH_PLUGINS})
    get_filename_component(plugin_type ${plugin_path} DIRECTORY)
    get_filename_component(plugin ${plugin_path} NAME)

    file(GLOB_RECURSE plugin_src_files ${plugins_directory}/${plugin_path}/*.cpp)
    add_library(${plugin} SHARED ${plugin_src_files})
    dash_configure_target(${plugin})
    set_target_properties(${plugin} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/plugins/${plugin_type})
    target_include_directories(${plugin} PRIVATE
        ${include_directory}
    )
    target_include_directories(${plugin} SYSTEM PRIVATE
        ${Qt5Xml_INCLUDE_DIRS}
        ${Qt5WebSockets_INCLUDE_DIRS}
        ${Qt5SerialBus_INCLUDE_DIRS}
        ${Qt5Multimedia_INCLUDE_DIRS}
        ${Qt5MultimediaWidgets_INCLUDE_DIRS}
        ${Qt5Widgets_INCLUDE_DIRS}
        ${Qt5Bluetooth_INCLUDE_DIRS}
        ${Qt5DBus_INCLUDE_DIRS}
        ${Boost_INCLUDE_DIRS}
        ${LIBUSB_1_INCLUDE_DIRS}
        ${PROTOBUF_INCLUDE_DIR}
        ${OPENSSL_INCLUDE_DIR}
        ${RTAUDIO_INCLUDE_DIRS}
        ${AASDK_PROTO_INCLUDE_DIRS}
        ${AASDK_INCLUDE_DIRS}
        ${OPENAUTO_INCLUDE_DIRS}
        ${BCM_HOST_INCLUDE_DIRS}
        ${ILCLIENT_INCLUDE_DIRS}
        ${GST_INCLUDE_DIRS}
        ${QTGSTREAMER_INCLUDE_DIR}
    )
    target_link_libraries(${plugin}
        aasdk_proto
        aasdk
        openauto
        ${Qt5DBus_LIBRARIES}
        ${Boost_LIBRARIES}
        ${Qt5Xml_LIBRARIES}
        ${Qt5WebSockets_LIBRARIES}
        ${Qt5SerialBus_LIBRARIES}
        ${Qt5Multimedia_LIBRARIES}
        ${Qt5MultimediaWidgets_LIBRARIES}
        ${Qt5Bluetooth_LIBRARIES}
        KF5::BluezQt
        ${LIBUSB_1_LIBRARIES}
        ${PROTOBUF_LIBRARIES}
        ${BCM_HOST_LIBRARIES}
        ${ILCLIENT_LIBRARIES}
        ${WINSOCK2_LIBRARIES}
        ${RTAUDIO_LIBRARIES}
        ${GST_LIBRARIES}
        ${QTGLIB_LIBRARY}
        ${QTGLIB_LIBRARIES}
        ${QTGSTREAMER_LIBRARY}
        ${QTGSTREAMER_LIBRARIES}
        ${QTGSTREAMER_UI_LIBRARY}
        ${QTGSTREAMER_UI_LIBRARIES}
        ${Qt5QuickWidgets_LIBRARIES}
        ${QTGSTREAMER_QUICK_LIBRARIES}
        ${QTGSTREAMER_QUICK_LIBRARY}
    )
    install(TARGETS ${plugin} LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}/plugins/${plugin_type})
ENDFOREACH()
