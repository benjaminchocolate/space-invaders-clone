local vs = _ACTION and _ACTION:startswith "vs"

-- Each scope (workspace, filter, project) sits in a do ... end block. It changes
-- nothing for premake, but it lets stylua keep the indentation that shows scope.

workspace "space-invaders-clone"
do
  location(vs and "vs" or "build")
  configurations { "Debug", "Release" }
  if vs then
    platforms { "x64" }
  end
  startproject "game"
  targetdir "bin/%{cfg.buildcfg}"
  objdir "obj/%{prj.name}"

  filter "platforms:x64"
  do
    architecture "x86_64"
  end
  filter "configurations:Debug"
  do
    symbols "On"
    runtime "Debug"
  end
  filter "configurations:Release"
  do
    optimize "Speed"
    runtime "Release"
    defines "NDEBUG"
  end
  filter {}
end

if vs then
  project "raylib"
  do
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
end

local function app()
  kind "ConsoleApp"
  language "C++"
  cppdialect "C++23"
  warnings "Extra"
  debugdir "."
  includedirs { "include" }
  if vs then
    externalincludedirs { "vendor/raylib/src", "vendor/raylib-cpp/include" }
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
do
  app()
  files { "src/**.cpp", "include/**.h", "README.org" }
  vpaths {
    ["Header Files"] = "include/**.h",
    ["Source Files"] = "src/**.cpp",
    ["Resource Files"] = "README.org",
  }
end

project "tests"
do
  app()
  files { "tests/**.cpp", "tests/**.h", "src/**.cpp", "include/**.h" }
  removefiles { "src/main.cpp" }
end
