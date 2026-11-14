cmake_minimum_required(VERSION 3.16)

project(kdevhungariannotation)

# ---------------------------------------------------------------------------
# Qt / KF version detection
# Try Qt6/KF6 first (Slackware 16.0), then fall back to Qt5/KF5 (Slackware 15.0)
# ---------------------------------------------------------------------------

find_package(Qt6 QUIET COMPONENTS Core)
if(Qt6_FOUND)
  set(QT_MAJOR_VERSION 6)
  set(KF_MIN_VERSION "6.0.0")
  set(KDEVPLATFORM_MIN_VERSION "6.0")
  message(STATUS "Building with Qt6 / KF6")
else()
  find_package(Qt5 5.15 QUIET COMPONENTS Core)
  if(Qt5_FOUND)
    set(QT_MAJOR_VERSION 5)
    set(KF_MIN_VERSION "5.90.0")
    set(KDEVPLATFORM_MIN_VERSION "5.0")
    message(STATUS "Building with Qt5 / KF5")
  else()
    message(FATAL_ERROR
      "Neither Qt5 (>= 5.15) nor Qt6 was found.\n"
      "For KDE 4 / Qt4 support use CMakeLists.kde4.txt instead.")
  endif()
endif()

# ---------------------------------------------------------------------------
find_package(ECM ${KF_MIN_VERSION} REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)
include(ECMQtDeclareLoggingCategory)
include(FeatureSummary)

if(QT_MAJOR_VERSION EQUAL 6)
  find_package(KF6 ${KF_MIN_VERSION} REQUIRED COMPONENTS I18n)
  find_package(KDevPlatform ${KDEVPLATFORM_MIN_VERSION} REQUIRED)
else()
  find_package(KF5 ${KF_MIN_VERSION} REQUIRED COMPONENTS I18n)
  find_package(KDevPlatform ${KDEVPLATFORM_MIN_VERSION} REQUIRED)
endif()

# ---------------------------------------------------------------------------
add_subdirectory(src)

ecm_qt_install_logging_categories(
  EXPORT KDEVHUNGARIANNOTATION
  FILE kdevhungariannotation.categories
  DESTINATION "${KDE_INSTALL_LOGGINGCATEGORIESDIR}"
)

feature_summary(WHAT ALL FATAL_ON_MISSING_REQUIRED_PACKAGES)
