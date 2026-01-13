/**
 * @file kdevhungariannotation.h
 *
 * @brief Hungarian Notation Check
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#ifndef _KDEVHUNGARIANNOTATION_H_
#define _KDEVHUNGARIANNOTATION_H_

#include <interfaces/iplugin.h>
#include "kdevhungariananalyzer.h"

/**
 * @class kdevhungariannotation
 * @brief Main class of the plugin
 */
class kdevhungariannotation : public KDevelop::IPlugin {
  Q_OBJECT

public:
  /**
   * @brief KPluginFactory-based plugin wants constructor with this signature
   *
   * @param parent p_parent:...
   * @param metaData p_metaData:...
   * @param args p_args:...
   */
  kdevhungariannotation(QObject* parent, const KPluginMetaData& metaData, const QVariantList& args);

private Q_SLOTS:
  /**
   * @brief Action on document opened
   * @param doc pointer to document
   */
  void vOnDocumentOpened(KDevelop::IDocument* doc);

  /**
   * @brief Action on document saved
   * @param doc pointer to document
   */
  void vOnDocumentSaved(KDevelop::IDocument* doc);

private:

  /**
   * @var analyzer
   * @brief Hungarian Notation Analyzer
   */
  HungarianAnalyzer analyzer;
};

#endif // KDEVHUNGARIANNOTATION_H
