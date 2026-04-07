function(set_project_warnings target warnings_as_errors)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
    if(warnings_as_errors)
      target_compile_options(${target} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${target} PRIVATE
      -Wall
      -Wextra
      -Wpedantic
      -Wconversion
      -Wsign-conversion
      -Wshadow
      -Wnon-virtual-dtor
      -Wold-style-cast
      -Woverloaded-virtual
      -Wnull-dereference
      -Wdouble-promotion
      -Wformat=2
    )
    if(warnings_as_errors)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()
