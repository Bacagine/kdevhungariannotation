/**
 * @file kdevhungariananalyzer.h
 *
 * @brief Hungarian Notation Analyzer
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#pragma once

#include <interfaces/iplugin.h>
#include <language/duchain/duchainlock.h>
#include <language/duchain/topducontext.h>
#include <language/editor/documentrange.h>

/**
 * @class HungarianAnalyzer
 * @brief Walks the DUChain of an open document, validates every variable and
 *        function declaration against Hungarian notation rules, and attaches
 *        Warning problems to the top-level context so KDevelop's problem
 *        reporter shows them inline.
 *
 * analyze() must be called from DUChain::updateReady — at that point the
 * top context is fully built and no extra lock is needed to access it.
 */
class HungarianAnalyzer {
public:
  explicit HungarianAnalyzer(KDevelop::IPlugin* plugin);

  /**
   * @brief Run analysis on an already-parsed context.
   *
   * Called from DUChain::updateReady.  The DUChain write-lock is NOT held
   * when this is called, but the context is guaranteed to be fully built.
   *
   * @param url        URL of the file that was (re-)parsed.
   * @param topContext The freshly built top-level DUChain context.
   */
  void analyze(const KDevelop::IndexedString& url,
               const KDevelop::ReferencedTopDUContext& topContext);

private:
  KDevelop::IPlugin* m_plugin;
};
