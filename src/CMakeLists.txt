set(kdevhungariannotation_SRCS
  kdevhungariannotation.cpp
  kdevhungarianvalidator.cpp
  kdevhungariananalyzer.cpp
)

ecm_qt_declare_logging_category(kdevhungariannotation_SRCS
  HEADER debug.h
  IDENTIFIER PLUGIN_KDEVHUNGARIANNOTATION
  CATEGORY_NAME "kdevelop.plugins.kdevhungariannotation"
  DESCRIPTION "KDevelop plugin: kdevhungariannotation"
  EXPORT KDEVHUNGARIANNOTATION
)

kdevplatform_add_plugin(kdevhungariannotation
  SOURCES ${kdevhungariannotation_SRCS}
)

target_link_libraries(kdevhungariannotation
  KDev::Interfaces
  KDev::Language
)
