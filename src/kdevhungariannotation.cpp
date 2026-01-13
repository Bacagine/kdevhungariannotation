/**
 * @file kdevhungariannotation.cpp
 *
 * @brief Hungarian Notation Check
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#include "kdevhungariannotation.h"
#include <debug.h>
#include <KPluginFactory>
#include <interfaces/icore.h>
#include <interfaces/idocumentcontroller.h>
#include <QMimeType>

K_PLUGIN_FACTORY_WITH_JSON(kdevhungariannotationFactory, "kdevhungariannotation.json", registerPlugin<kdevhungariannotation>(); )

kdevhungariannotation::kdevhungariannotation(QObject* parent, const KPluginMetaData& metaData, const QVariantList& args)
  : KDevelop::IPlugin(QStringLiteral("kdevhungariannotation"), parent, metaData), analyzer(this) {
  Q_UNUSED(args);
  auto* dc = KDevelop::ICore::self()->documentController();
  connect(dc, &KDevelop::IDocumentController::documentOpened, this, &kdevhungariannotation::vOnDocumentOpened);
  connect(dc, &KDevelop::IDocumentController::documentSaved, this, &kdevhungariannotation::vOnDocumentSaved);
}

/**
 * @var supportedMimes
 * @brief
 */
static const QSet<QString> supportedMimes = {
  QStringLiteral("text/x-csrc"),
  QStringLiteral("text/x-c++src"),
  QStringLiteral("text/x-chdr"),
  QStringLiteral("text/x-c++hdr")
};

void kdevhungariannotation::vOnDocumentOpened(KDevelop::IDocument* doc) {
  if ( !supportedMimes.contains(doc->mimeType().name()) ) return;
  this->analyzer.analyze(doc);
}

void kdevhungariannotation::vOnDocumentSaved(KDevelop::IDocument* doc) {
  if ( !supportedMimes.contains(doc->mimeType().name()) ) return;
  this->analyzer.analyze(doc);
}

// needed for QObject class created from K_PLUGIN_FACTORY_WITH_JSON
#include "kdevhungariannotation.moc"
#include "moc_kdevhungariannotation.cpp"
