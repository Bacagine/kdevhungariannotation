/**
 * @file kdevhungariananalyzer.cpp
 *
 * @brief Hungarian Notation Analyzer
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#include "kdevhungariananalyzer.h"
#include "kdevhungarianvalidator.h"
#include <debug.h>

#include <language/duchain/duchainlock.h>
#include <language/duchain/ducontext.h>
#include <language/duchain/duchain.h>
#include <language/duchain/declaration.h>
#include <language/duchain/functiondeclaration.h>
#include <language/duchain/classdeclaration.h>
#include <language/duchain/problem.h>
#include <language/editor/documentrange.h>
#include <language/duchain/types/functiontype.h>
#include <language/duchain/types/pointertype.h>
#include <language/duchain/types/arraytype.h>
#include <language/duchain/types/structuretype.h>
#include <language/duchain/types/enumerationtype.h>

// ---------------------------------------------------------------------------

static void collectDeclarations(KDevelop::DUContext* ctx,
                                 const KDevelop::IndexedString& file,
                                 QList<KDevelop::Declaration*>& out) {
  for (auto* d : ctx->localDeclarations()) {
    if (d->url() == file) out << d;
  }
  for (auto* child : ctx->childContexts()) {
    collectDeclarations(child, file, out);
  }
}

// ---------------------------------------------------------------------------

static bool isUnionType(const KDevelop::AbstractType::Ptr& type,
                         KDevelop::TopDUContext* top) {
  KDevelop::AbstractType::Ptr base = type;

  {
    KDevelop::PointerType::Ptr p = KDevelop::PointerType::Ptr::dynamicCast(base);
    if (p) base = p->baseType();
  }
  {
    KDevelop::ArrayType::Ptr a = KDevelop::ArrayType::Ptr::dynamicCast(base);
    if (a) base = a->elementType();
  }

  KDevelop::StructureType::Ptr st = KDevelop::StructureType::Ptr::dynamicCast(base);
  if (!st) return false;

  KDevelop::Declaration* typeDecl = st->declaration(top);
  auto* cd = dynamic_cast<KDevelop::ClassDeclaration*>(typeDecl);
  return cd && cd->classType() == KDevelop::ClassDeclarationData::Union;
}

// ---------------------------------------------------------------------------

HungarianAnalyzer::HungarianAnalyzer(KDevelop::IPlugin* plugin)
  : m_plugin(plugin) {
}

void HungarianAnalyzer::analyze(const KDevelop::IndexedString& url,
                                 const KDevelop::ReferencedTopDUContext& topContext) {
  if (!topContext) return;

  KDevelop::TopDUContext* top = topContext.data();

  QList<KDevelop::Declaration*> decls;
  QList<KDevelop::ProblemPointer> problems;

  {
    KDevelop::DUChainReadLocker lock;

    collectDeclarations(top, url, decls);

    HungarianValidator validator;

    for (auto* decl : decls) {
      if (decl->kind() == KDevelop::Declaration::Type) continue;
      if (decl->kind() == KDevelop::Declaration::Alias) continue;
      if (decl->kind() == KDevelop::Declaration::Namespace) continue;
      if (decl->kind() == KDevelop::Declaration::NamespaceAlias) continue;
      if (decl->identifier().isEmpty()) continue;

      QString name = decl->identifier().toString();
      if (name.isEmpty()) continue;

      auto type = decl->abstractType();
      bool isFunc = (dynamic_cast<KDevelop::FunctionDeclaration*>(decl) != nullptr);

      HungarianViolation violation;
      bool valid = true;

      if (isFunc) {
        auto* fd = static_cast<KDevelop::FunctionDeclaration*>(decl);
        KDevelop::FunctionType::Ptr funcType =
          KDevelop::FunctionType::Ptr::dynamicCast(fd->abstractType());
        if (funcType) {
          auto retType = funcType->returnType();
          bool retIsUnion = isUnionType(retType, top);
          valid = validator.validateFunction(name, retType, retIsUnion, &violation);
        }
      } else {
        KDevelop::DUContext::ContextType ctxType =
          decl->context() ? decl->context()->type() : KDevelop::DUContext::Other;
        bool isGlobal = (ctxType == KDevelop::DUContext::Global ||
                         ctxType == KDevelop::DUContext::Namespace);
        bool isConst  = type && (type->modifiers() & KDevelop::AbstractType::ConstModifier);
        bool isUnion  = isUnionType(type, top);
        valid = validator.validate(name, type, isGlobal, isConst, isUnion, &violation);
      }

      if (!valid) {
        auto problem = KDevelop::ProblemPointer(new KDevelop::Problem());
        problem->setSeverity(KDevelop::IProblem::Warning);
        problem->setSource(KDevelop::IProblem::Plugin);

        QString msg;
        if (violation.detectedPrefix.isEmpty()) {
          msg = QStringLiteral(
            "Hungarian notation: '%1' has no recognized prefix; "
            "expected '%2' for type '%3'. Suggestion: '%4'")
              .arg(name, violation.expectedPrefix,
                   violation.actualType, violation.suggestion);
        } else {
          msg = QStringLiteral(
            "Hungarian notation: '%1' uses prefix '%2' but "
            "type '%3' requires prefix '%4'. Suggestion: '%5'")
              .arg(name, violation.detectedPrefix, violation.actualType,
                   violation.expectedPrefix, violation.suggestion);
        }

        problem->setDescription(msg);
        problem->setExplanation(
          QStringLiteral(
            "Hungarian notation prefix mismatch.\n"
            "Detected prefix : %1\n"
            "Expected prefix : %2\n"
            "Variable type   : %3\n"
            "Suggested name  : %4")
            .arg(violation.detectedPrefix.isEmpty()
                   ? QStringLiteral("(none)") : violation.detectedPrefix,
                 violation.expectedPrefix,
                 violation.actualType,
                 violation.suggestion));

        problem->setFinalLocation(
          KDevelop::DocumentRange(url, decl->range().castToSimpleRange()));

        problems << problem;

        qCDebug(PLUGIN_KDEVHUNGARIANNOTATION)
          << "Violation:" << name
          << "expected prefix" << violation.expectedPrefix
          << "type" << violation.actualType;
      }
    }
  }  // read lock released here

  // Attach the problems to the context (requires write lock)
  {
    KDevelop::DUChainWriteLocker lock;
    KDevelop::TopDUContext* ctx = topContext.data();
    if (ctx) ctx->setProblems(problems);
  }
}
