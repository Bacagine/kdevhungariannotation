/**
 * @file kdevhungariannotation.h
 *
 * @brief Hungarian Notation Check plugin for KDevelop
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#ifndef _KDEVHUNGARIANNOTATION_H_
#define _KDEVHUNGARIANNOTATION_H_

#include <interfaces/iplugin.h>
#include <language/duchain/topducontext.h>
#include <language/editor/documentrange.h>
#include "kdevhungariananalyzer.h"

#if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
  #include <KPluginMetaData>
#endif

/**
 * @class kdevhungariannotation
 * @brief Main plugin class.
 *
 * Connects to DUChain::updateReady, which fires after the background parser
 * finishes building the DUChain for a file.  At that point the declarations
 * are fully available and the HungarianAnalyzer can validate them.
 */
class kdevhungariannotation : public KDevelop::IPlugin {
  Q_OBJECT

public:
#if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
  kdevhungariannotation(QObject* parent,
                         const KPluginMetaData& metaData,
                         const QVariantList& args);
#else
  kdevhungariannotation(QObject* parent, const QVariantList& args);
#endif

private Q_SLOTS:
  /**
   * @brief Called by DUChain after the background parser finishes a file.
   *
   * This is the correct point to run analysis — the DUChain is fully built
   * and all declarations are available.
   */
  void vOnUpdateReady(const KDevelop::IndexedString& url,
                       const KDevelop::ReferencedTopDUContext& topContext);

private:
  HungarianAnalyzer m_analyzer;

  // MIME types we analyse
  static const QSet<QString> gstSupportedMimes;
};

#endif
