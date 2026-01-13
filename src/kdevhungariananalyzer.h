/**
 * @file hungariananalyzer.h
 *
 * @brief Hungarian Notation Check
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#pragma once

#include <interfaces/iplugin.h>
#include <interfaces/iproject.h>
#include <interfaces/idocument.h>

/**
 * @class HungarianAnalyzer
 * @brief Hungarian Notation Analyzer
 */
class HungarianAnalyzer {
public:

  /**
   * @brief Contructor
   * @param plugin ...
   */
  explicit HungarianAnalyzer(KDevelop::IPlugin* plugin);

  /**
   * @brief analyze the document variables notation
   *
   * @param doc pointer to document
   */
  void analyze(KDevelop::IDocument* doc);

private:

  /**
   * @var plugin
   * @brief ...
   */
  KDevelop::IPlugin* plugin;
};
