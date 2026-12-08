local vs = _ACTION and _ACTION:startswith("vs")

workspace "untitled-shooter"
  location(vs and "vs" or "build")
  configurations { "Debug", "Release" }
  if vs then platforms { "x64" } end
  startproject "game"
  targetdir "bin/%{cfg.buildcfg}"
  objdir "obj/%{prj.name}"

  filter "platforms:x64"
    architecture "x86_64"
  filter "configurations:Debug"
    symbols "On"
    runtime "Debug"
  filter "configurations:Release"
    optimize "Speed"
    runtime "Release"
    defines "NDEBUG"
  filter {}

if vs then
  project "raylib"
    kind "StaticLib"
    language "C"
    warnings "Off"
    files { "vendor/raylib/src/r*.c", "vendor/raylib/src/r*.h" }
    includedirs { "vendor/raylib/src", "vendor/raylib/src/external/glfw/include" }
    defines {
      "PLATFORM_DESKTOP",
      "GRAPHICS_API_OPENGL_33",
      "_CRT_SECURE_NO_WARNINGS",
      "_CRT_NONSTDC_NO_DEPRECATE",
    }
end

local function app()
  kind "ConsoleApp"
  language "C++"
  cppdialect "C++23"
  warnings "Extra"
  debugdir "."
  includedirs { "include" }
  if vs then
    externalincludedirs { "vendor/raylib/src" }
    -- raylib.lib must be linked before user32.lib, since both define
    -- CloseWindow. A project link would put it last, so name the file.
    dependson { "raylib" }
    libdirs { "bin/%{cfg.buildcfg}" }
    links { "raylib.lib", "winmm", "gdi32", "opengl32", "user32", "shell32" }
  else
    links { "raylib" }
  end
end

project "game"
  app()
  files { "src/**.cpp", "include/**.h", "README.org" }
  vpaths {
    ["Header Files"] = "include/**.h",
    ["Source Files"] = "src/**.cpp",
    ["Resource Files"] = "README.org",
  }

project "tests"
  app()
  files { "tests/**.cpp", "tests/**.h", "src/**.cpp", "include/**.h" }
  removefiles { "src/main.cpp" }
