/**
 * @file hungariananalyzer.cpp
 *
 * @brief Hungarian Notation Check
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#include "kdevhungariananalyzer.h"
#include "kdevhungarianvalidator.h"
#include <language/duchain/duchainlock.h>
#include <language/duchain/ducontext.h>
#include <language/duchain/duchain.h>
#include <interfaces/icore.h>
#include <interfaces/idocument.h>
#include <KTextEditor/Document>
#include <KTextEditor/View>
#include <KTextEditor/MovingRange>
#include <KTextEditor/Attribute>
#include <language/duchain/declaration.h>

HungarianAnalyzer::HungarianAnalyzer(KDevelop::IPlugin* plugin) : plugin(plugin){
}

/**
 * @brief ...
 *
 * @param ctx p_ctx:...
 * @param out p_out:...
 */
static void collectDeclarations(
  KDevelop::DUContext* ctx,
  QList<KDevelop::Declaration*>& out);

static void collectDeclarations(
  KDevelop::DUContext* ctx,
  QList<KDevelop::Declaration*>& out) {
  for ( auto* d : ctx->localDeclarations() ) {
    out << d;
  }
  for ( auto* child : ctx->childContexts() ) {
    collectDeclarations(child, out);
  }
}

void HungarianAnalyzer::analyze(KDevelop::IDocument* doc) {
  auto textDoc = doc->textDocument();
  if (!textDoc) return;
  KDevelop::IndexedString file(doc->url());
  KDevelop::DUChainReadLocker lock;
  KDevelop::TopDUContext* top = KDevelop::DUChain::self()->chainForDocument(file);
  if ( !top ) return;
  HungarianValidator validator;
  QList<KDevelop::Declaration*> decls;
  collectDeclarations(top, decls);
}
