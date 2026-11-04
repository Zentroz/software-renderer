workspace "Software Renderer"
   configurations { "Debug", "Release" }

project "Renderer"
   kind "WindowedApp"
   language "C++"
   cppdialect "C++20"
   targetdir "bin/%{cfg.buildcfg}"

   files { "**.h", "**.cpp" }

   includedirs {
      "src",
      "externals/include"
   }
   libdirs{
      "externals/lib"
   }
   links{
      "glm"
   }

   filter "configurations:Debug"
      defines { "DEBUG" }
      symbols "On"

   filter "configurations:Release"
      defines { "NDEBUG" }
      optimize "On"