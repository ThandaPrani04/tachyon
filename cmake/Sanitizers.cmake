# TACHYON_SANITIZER=address|undefined|thread adds the flags to everything we build
# (our code and GoogleTest), so the sanitizer sees every memory access.
if(TACHYON_SANITIZER STREQUAL "address")
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
elseif(TACHYON_SANITIZER STREQUAL "undefined")
    add_compile_options(-fsanitize=undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    add_link_options(-fsanitize=undefined)
elseif(TACHYON_SANITIZER STREQUAL "thread")
    add_compile_options(-fsanitize=thread -fno-omit-frame-pointer)
    add_link_options(-fsanitize=thread)
elseif(NOT TACHYON_SANITIZER STREQUAL "")
    message(FATAL_ERROR "Unknown TACHYON_SANITIZER: ${TACHYON_SANITIZER}")
endif()
