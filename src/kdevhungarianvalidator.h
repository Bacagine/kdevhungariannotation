/**
 * @file kdevhungarianvalidator.h
 *
 * @brief Hungarian Notation Validator
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#ifndef _HUNGARIAN_VALIDATION_H_
#define _HUNGARIAN_VALIDATION_H_

#include <QString>
#include <QList>
#include <language/duchain/types/abstracttype.h>

/**
 * @struct HungarianViolation
 * @brief Details about a Hungarian notation violation.
 */
struct HungarianViolation {
  QString varName;
  QString actualType;
  QString detectedPrefix;
  QString expectedPrefix;
  QString suggestion;
};

/**
 * @struct PrefixInfo
 * @brief The decomposed Hungarian prefix extracted from a name.
 *
 * Full prefix structure: [g][k][typeCompound]
 *
 *   g           → global scope
 *   k           → constant (const modifier on the variable)
 *   typeCompound → one of the type/compound prefixes below
 *
 * Type/compound prefixes (official table from Gustavo Bacagine's convention):
 *   pfn  - function pointer
 *   psz  - pointer to string  (p + sz)
 *   pst  - pointer to struct  (p + st)
 *   pun  - pointer to union   (p + un)
 *   ast  - array of struct    (a + st)
 *   aun  - array of union     (a + un)
 *   pf   - FILE pointer
 *   ach  - array of char      (a + ch)
 *   ai   - array of int       (a + i)
 *   af   - array of float     (a + f)
 *   ad   - array of double    (a + d)
 *   ab   - array of bool      (a + b)
 *   ae   - array of enum      (a + e)
 *   sz   - string / char[]
 *   st   - struct
 *   un   - union
 *   ch   - char
 *   b    - bool
 *   e    - enum
 *   i    - int (also accepted for long — see note)
 *   l    - long  [practical extension, used in bookroom]
 *   f    - float
 *   d    - double
 *   p    - pointer (generic)
 *   a    - array (generic)
 *   v    - void (functions only)
 */
struct PrefixInfo {
  bool    isGlobal    = false;
  bool    isConst     = false;
  QString typeCompound;   // empty if no recognized prefix was found
};

/**
 * @class HungarianValidator
 * @brief Validates identifiers against Gustavo Bacagine's Hungarian notation.
 */
class HungarianValidator {
public:
  HungarianValidator();

  /**
   * @brief Parse the layered prefix out of @p name.
   * Strips [g][k] modifiers and finds the longest matching type compound.
   */
  PrefixInfo extractPrefix(const QString& name) const;

  /**
   * @brief Return the expected type/compound prefix for the given type.
   * Does NOT include the g/k modifiers — those depend on the declaration context.
   *
   * @param type    The resolved abstract type.
   * @param isUnion True when the base StructureType is a union (not a struct).
   */
  QString prefixForType(const KDevelop::AbstractType::Ptr& type,
                        bool isUnion = false) const;

  /**
   * @brief Validate a variable/parameter name.
   *
   * @param name     Identifier to validate.
   * @param type     Resolved type from the DUChain.
   * @param isGlobal Whether the declaration is at global/namespace scope.
   * @param isConst  Whether the variable is declared const.
   * @param isUnion  Whether the base struct type is actually a union.
   * @param violation If non-null and invalid, filled with details.
   * @return true if the notation is correct.
   */
  bool validate(const QString& name,
                const KDevelop::AbstractType::Ptr& type,
                bool isGlobal,
                bool isConst,
                bool isUnion,
                HungarianViolation* violation = nullptr) const;

  /**
   * @brief Validate a function name against its return type.
   * Functions do not carry g/k modifiers — only the return-type prefix.
   */
  bool validateFunction(const QString& name,
                        const KDevelop::AbstractType::Ptr& retType,
                        bool retIsUnion,
                        HungarianViolation* violation = nullptr) const;

private:
  // Returns the longest matching type/compound prefix at the start of @p str,
  // requiring the character after the prefix to be uppercase, digit, or a
  // doubled single-char (loop counters: ii, jj, kk).
  QString findTypePrefix(const QString& str) const;

  QList<QString> m_typePrefixes;  // ordered longest-first (no g/k)
};

#endif
