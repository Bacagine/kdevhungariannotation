set(kdevhungariannotation_SRCS
  kdevhungariannotation.cpp
  kdevhungarianvalidator.cpp
  kdevhungariananalyzer.cpp
)

ecm_qt_declare_logging_category(kdevhungariannotation_SRCS
  HEADER debug.h
  IDENTIFIER PLUGIN_KDEVHUNGARIANNOTATION
  CATEGORY_NAME "kdevelop.plugins.kdevhungariannotation"
  DESCRIPTION "KDevelop plugin: Hungarian Notation checker"
  EXPORT KDEVHUNGARIANNOTATION
)

kdevplatform_add_plugin(kdevhungariannotation
  SOURCES ${kdevhungariannotation_SRCS}
)

if(QT_MAJOR_VERSION EQUAL 6)
  target_link_libraries(kdevhungariannotation
    KDev::Interfaces
    KDev::Language
    KF6::I18n
  )
else()
  target_link_libraries(kdevhungariannotation
    KDev::Interfaces
    KDev::Language
    KF5::I18n
  )
endif()
