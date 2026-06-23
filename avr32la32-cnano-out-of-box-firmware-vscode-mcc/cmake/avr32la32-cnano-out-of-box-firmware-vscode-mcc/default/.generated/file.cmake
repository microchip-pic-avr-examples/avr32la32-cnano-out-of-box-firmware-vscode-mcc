# The following variables contains the files used by the different stages of the build process.
set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_assemble)
set_source_files_properties(${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_assemblePreprocess "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/system/src/protected_io.S")
set_source_files_properties(${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_assemblePreprocess} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_assemblePreprocess})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/application.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/system/src/clock.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/system/src/config_bits.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/system/src/interrupt.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/system/src/pins.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/system/src/system.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/timer/src/rtc.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/timer/src/tcb0.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/touch/example/touch_example.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/touch/touch.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/uart/src/usart0.c")
set_source_files_properties(${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_link
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/touch/libraries/qtm_acq_avr32la_0x0059.X.a"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../config.mcc/mcc_generated_files/touch/libraries/qtm_touch_key_avr32la_0x0002.X.a")
set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_default_XC8_FILE_TYPE_objcopy_avr)
set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_image_name "default.elf")
set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_image_base_name "default")

# The output directory of the final image.
set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/avr32la32-cnano-out-of-box-firmware-vscode-mcc")

# The full path to the final image.
set(avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_full_path_to_image ${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_output_dir}/${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_image_name})

# Potential output file extensions
set(output_extensions
    .hex
    .hxl
    .mum
    .o
    .sdb
    .sym
    .cmf)
list(TRANSFORM output_extensions PREPEND "${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_output_dir}/${avr32la32_cnano_out_of_box_firmware_vscode_mcc_default_image_base_name}")
