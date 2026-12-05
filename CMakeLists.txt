add_library(
    nrf24l01_library 
    OBJECT
    Source/nrf24l01.c
)

target_include_directories(
    nrf24l01_library 
    
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/Include/
)

target_link_libraries(
    nrf24l01_library
    
    PRIVATE 
    cmsis_device
)