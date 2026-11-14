/**
 * @file kdevhungariannotation.cpp
 *
 * @brief Hungarian Notation Check plugin for KDevelop
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#include "kdevhungariannotation.h"
#include <debug.h>
#include <interfaces/icore.h>
#include <interfaces/idocumentcontroller.h>
#include <interfaces/idocument.h>
#include <language/duchain/duchain.h>
#include <QMimeType>

#if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
  #include <KPluginFactory>
  K_PLUGIN_FACTORY_WITH_JSON(kdevhungariannotationFactory,
                              "kdevhungariannotation.json",
                              registerPlugin<kdevhungariannotation>(); )
#else
  #include <kpluginfactory.h>
  #include <kaboutdata.h>
  K_PLUGIN_FACTORY(kdevhungariannotationFactory,
                   registerPlugin<kdevhungariannotation>(); )
  K_EXPORT_PLUGIN(kdevhungariannotationFactory(
    KAboutData("kdevhungariannotation", "kdevhungariannotation",
               ki18n("Hungarian Notation"), "0.1",
               ki18n("Checks Hungarian notation in C/C++ files"))
  ))
#endif

// ---------------------------------------------------------------------------

const QSet<QString> kdevhungariannotation::gstSupportedMimes = {
  QStringLiteral("text/x-csrc"),
  QStringLiteral("text/x-c++src"),
  QStringLiteral("text/x-chdr"),
  QStringLiteral("text/x-c++hdr")
};

// ---------------------------------------------------------------------------

#if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
kdevhungariannotation::kdevhungariannotation(QObject* parent,
                                               const KPluginMetaData& metaData,
                                               const QVariantList& args)
  : KDevelop::IPlugin(QStringLiteral("kdevhungariannotation"), parent),
    m_analyzer(this)
#else
kdevhungariannotation::kdevhungariannotation(QObject* parent,
                                               const QVariantList& args)
  : KDevelop::IPlugin(KComponentData("kdevhungariannotation"), parent),
    m_analyzer(this)
#endif
{
#if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
  Q_UNUSED(metaData)
#endif
  Q_UNUSED(args)

  // Connect to DUChain::updateReady, which fires AFTER the background parser
  // has finished building the DUChain for a file.  Using documentOpened or
  // documentSaved fires too early — the DUChain is empty at that point.
  connect(KDevelop::DUChain::self(), &KDevelop::DUChain::updateReady,
          this, &kdevhungariannotation::vOnUpdateReady);

  qCDebug(PLUGIN_KDEVHUNGARIANNOTATION) << "Hungarian Notation plugin loaded";
}

void kdevhungariannotation::vOnUpdateReady(
  const KDevelop::IndexedString& url,
  const KDevelop::ReferencedTopDUContext& topContext) {

  // Filter: only C/C++ files
  KDevelop::IDocument* doc =
    KDevelop::ICore::self()->documentController()->documentForUrl(url.toUrl());
  if (!doc) return;
  if (!gstSupportedMimes.contains(doc->mimeType().name())) return;

  m_analyzer.analyze(url, topContext);
}

// needed for QObject class created from K_PLUGIN_FACTORY_WITH_JSON
#include "kdevhungariannotation.moc"
#include "moc_kdevhungariannotation.cpp"
