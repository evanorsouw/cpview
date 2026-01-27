
#ifndef _CODEGEN_H_
#define _CODEGEN_H_

#include <memory>
#include <string>
#include <vector>

namespace sim::codegen
{
   // Forward declarations
   struct Expr;
   struct Stmt;
   using ExprPtr = std::shared_ptr<Expr>;
   using StmtPtr = std::shared_ptr<Stmt>;

   // Helper to check if expression is a constant
   struct ConstExpr;
   inline ConstExpr* asConst(const ExprPtr& e);

   //=========================================================================
   // Expressions
   //=========================================================================

   struct Expr
   {
      virtual ~Expr() = default;
      virtual ExprPtr optimize() const = 0;
      virtual std::string toC() const = 0;
   };

   struct ConstExpr : Expr
   {
      int value;

      ConstExpr(int v) : value(v) {}

      ExprPtr optimize() const override
      {
         return std::make_shared<ConstExpr>(value);
      }

      std::string toC() const override
      {
         return std::to_string(value);
      }
   };

   struct GetExpr : Expr
   {
      int wireid;

      GetExpr(int id) : wireid(id) {}

      ExprPtr optimize() const override
      {
         if (wireid == 0) return std::make_shared<ConstExpr>(0);
         if (wireid == 1) return std::make_shared<ConstExpr>(1);
         return std::make_shared<GetExpr>(wireid);
      }

      std::string toC() const override
      {
         return "get(" + std::to_string(wireid) + ")";
      }
   };

   struct NotExpr : Expr
   {
      ExprPtr operand;

      NotExpr(ExprPtr op) : operand(op) {}

      ExprPtr optimize() const override
      {
         auto opt = operand->optimize();
         if (auto c = asConst(opt))
            return std::make_shared<ConstExpr>(1 - c->value);
         // Double negation elimination
         if (auto n = dynamic_cast<NotExpr*>(opt.get()))
            return n->operand;
         return std::make_shared<NotExpr>(opt);
      }

      std::string toC() const override
      {
         return "(1-" + operand->toC() + ")";
      }
   };

   struct AndExpr : Expr
   {
      std::vector<ExprPtr> operands;

      AndExpr(ExprPtr l, ExprPtr r) : operands{l, r} {}
      AndExpr(std::vector<ExprPtr> ops) : operands(std::move(ops)) {}

      ExprPtr optimize() const override
      {
         std::vector<ExprPtr> opts;
         for (const auto& op : operands)
         {
            auto opt = op->optimize();
            if (auto c = asConst(opt))
            {
               if (c->value == 0) return std::make_shared<ConstExpr>(0);
               // Skip constant 1s
               continue;
            }
            // Flatten nested ANDs
            if (auto a = dynamic_cast<AndExpr*>(opt.get()))
            {
               for (const auto& inner : a->operands)
                  opts.push_back(inner);
            }
            else
            {
               opts.push_back(opt);
            }
         }
         if (opts.empty()) return std::make_shared<ConstExpr>(1);
         if (opts.size() == 1) return opts[0];
         return std::make_shared<AndExpr>(opts);
      }

      std::string toC() const override
      {
         std::string result = "(";
         for (size_t i = 0; i < operands.size(); ++i)
         {
            if (i > 0) result += "&";
            result += operands[i]->toC();
         }
         return result + ")";
      }
   };

   struct OrExpr : Expr
   {
      std::vector<ExprPtr> operands;

      OrExpr(ExprPtr l, ExprPtr r) : operands{l, r} {}
      OrExpr(std::vector<ExprPtr> ops) : operands(std::move(ops)) {}

      ExprPtr optimize() const override
      {
         std::vector<ExprPtr> opts;
         for (const auto& op : operands)
         {
            auto opt = op->optimize();
            if (auto c = asConst(opt))
            {
               if (c->value == 1) return std::make_shared<ConstExpr>(1);
               // Skip constant 0s
               continue;
            }
            // Flatten nested ORs
            if (auto o = dynamic_cast<OrExpr*>(opt.get()))
            {
               for (const auto& inner : o->operands)
                  opts.push_back(inner);
            }
            else
            {
               opts.push_back(opt);
            }
         }
         if (opts.empty()) return std::make_shared<ConstExpr>(0);
         if (opts.size() == 1) return opts[0];
         return std::make_shared<OrExpr>(opts);
      }

      std::string toC() const override
      {
         std::string result = "(";
         for (size_t i = 0; i < operands.size(); ++i)
         {
            if (i > 0) result += "|";
            result += operands[i]->toC();
         }
         return result + ")";
      }
   };

   struct XorExpr : Expr
   {
      std::vector<ExprPtr> operands;

      XorExpr(ExprPtr l, ExprPtr r) : operands{l, r} {}
      XorExpr(std::vector<ExprPtr> ops) : operands(std::move(ops)) {}

      ExprPtr optimize() const override
      {
         std::vector<ExprPtr> opts;
         int constXor = 0;
         for (const auto& op : operands)
         {
            auto opt = op->optimize();
            if (auto c = asConst(opt))
            {
               constXor ^= c->value;
               continue;
            }
            opts.push_back(opt);
         }
         if (opts.empty()) return std::make_shared<ConstExpr>(constXor);
         if (constXor == 1)
         {
            // XOR with 1 = NOT
            if (opts.size() == 1)
               return std::make_shared<NotExpr>(opts[0])->optimize();
         }
         if (opts.size() == 1 && constXor == 0) return opts[0];
         if (constXor == 1) opts.push_back(std::make_shared<ConstExpr>(1));
         return std::make_shared<XorExpr>(opts);
      }

      std::string toC() const override
      {
         std::string result = "(";
         for (size_t i = 0; i < operands.size(); ++i)
         {
            if (i > 0) result += "^";
            result += operands[i]->toC();
         }
         return result + ")";
      }
   };

   struct IsRisingExpr : Expr
   {
      int wireid;

      IsRisingExpr(int id) : wireid(id) {}

      ExprPtr optimize() const override
      {
         // Constant wires never have edges
         if (wireid == 0 || wireid == 1)
            return std::make_shared<ConstExpr>(0);
         return std::make_shared<IsRisingExpr>(wireid);
      }

      std::string toC() const override
      {
         return "isrising(" + std::to_string(wireid) + ")";
      }
   };

   struct IsFallingExpr : Expr
   {
      int wireid;

      IsFallingExpr(int id) : wireid(id) {}

      ExprPtr optimize() const override
      {
         if (wireid == 0 || wireid == 1)
            return std::make_shared<ConstExpr>(0);
         return std::make_shared<IsFallingExpr>(wireid);
      }

      std::string toC() const override
      {
         return "isfalling(" + std::to_string(wireid) + ")";
      }
   };

   //=========================================================================
   // Statements
   //=========================================================================

   struct Stmt
   {
      virtual ~Stmt() = default;
      virtual StmtPtr optimize() const = 0;
      virtual std::string toC(int indent) const = 0;
      virtual bool isEmpty() const { return false; }
   };

   struct SetStmt : Stmt
   {
      int wireid;
      ExprPtr value;

      SetStmt(int id, ExprPtr v) : wireid(id), value(v) {}

      StmtPtr optimize() const override
      {
         return std::make_shared<SetStmt>(wireid, value->optimize());
      }

      std::string toC(int indent) const override
      {
         return std::string(indent * 3, ' ') + "set(" + std::to_string(wireid) + "," + value->toC() + ");";
      }
   };

   struct RawStmt : Stmt
   {
      std::string code;

      RawStmt(const std::string& c) : code(c) {}

      StmtPtr optimize() const override
      {
         return std::make_shared<RawStmt>(code);
      }

      bool isEmpty() const override { return code.empty(); }

      std::string toC(int indent) const override
      {
         // Handle multi-line raw code with proper indentation
         std::string result;
         std::string pad(indent * 3, ' ');
         size_t pos = 0;
         size_t prev = 0;
         while ((pos = code.find('\n', prev)) != std::string::npos)
         {
            result += pad + code.substr(prev, pos - prev) + "\n";
            prev = pos + 1;
         }
         if (prev < code.size())
            result += pad + code.substr(prev);
         return result;
      }
   };

   // A collection of statements
   struct Block : Stmt
   {
      std::vector<StmtPtr> statements;

      Block() = default;
      Block(std::vector<StmtPtr> stmts) : statements(std::move(stmts)) {}

      void add(StmtPtr stmt)
      {
         if (stmt && !stmt->isEmpty())
            statements.push_back(stmt);
      }

      StmtPtr optimize() const override
      {
         auto result = std::make_shared<Block>();
         for (const auto& s : statements)
         {
            auto opt = s->optimize();
            if (!opt->isEmpty())
            {
               // Flatten nested blocks
               if (auto b = dynamic_cast<Block*>(opt.get()))
               {
                  for (const auto& inner : b->statements)
                     result->statements.push_back(inner);
               }
               else
               {
                  result->statements.push_back(opt);
               }
            }
         }
         return result;
      }

      bool isEmpty() const override { return statements.empty(); }

      std::string toC(int indent) const override
      {
         std::string result;
         for (const auto& s : statements)
            result += s->toC(indent) + "\n";
         return result;
      }
   };

   struct IfStmt : Stmt
   {
      ExprPtr condition;
      StmtPtr thenBranch;
      StmtPtr elseBranch;  // can be nullptr

      IfStmt(ExprPtr cond, StmtPtr thenB, StmtPtr elseB = nullptr)
         : condition(cond), thenBranch(thenB), elseBranch(elseB) {}

      StmtPtr optimize() const override
      {
         auto cond = condition->optimize();
         auto thenOpt = thenBranch ? thenBranch->optimize() : std::make_shared<Block>();
         auto elseOpt = elseBranch ? elseBranch->optimize() : nullptr;

         // If condition is constant, pick the right branch
         if (auto c = asConst(cond))
         {
            if (c->value == 1) return thenOpt;
            if (c->value == 0) return elseOpt ? elseOpt : std::make_shared<Block>();
         }

         // Check if branches are empty
         bool thenEmpty = !thenOpt || thenOpt->isEmpty();
         bool elseEmpty = !elseOpt || elseOpt->isEmpty();

         // If both branches empty, eliminate entire if
         if (thenEmpty && elseEmpty)
            return std::make_shared<Block>();

         // If then empty but else not, invert condition
         if (thenEmpty && !elseEmpty)
         {
            auto inv = std::make_shared<NotExpr>(cond)->optimize();
            return std::make_shared<IfStmt>(inv, elseOpt, nullptr);
         }

         return std::make_shared<IfStmt>(cond, thenOpt, elseEmpty ? nullptr : elseOpt);
      }

      std::string toC(int indent) const override
      {
         std::string pad(indent * 3, ' ');
         std::string result = pad + "if (" + condition->toC() + ")\n";
         result += pad + "{\n" + thenBranch->toC(indent + 1) + pad + "}\n";
         if (elseBranch && !elseBranch->isEmpty())
         {
            result += pad + "else\n";
            result += pad + "{\n" + elseBranch->toC(indent + 1) + pad + "}\n";
         }
         return result;
      }
   };

   //=========================================================================
   // Helper functions
   //=========================================================================

   inline ConstExpr* asConst(const ExprPtr& e)
   {
      return dynamic_cast<ConstExpr*>(e.get());
   }

   // Convenience factory functions
   inline ExprPtr cnst(int v) { return std::make_shared<ConstExpr>(v); }
   inline ExprPtr get(int wireid) { return std::make_shared<GetExpr>(wireid); }
   inline ExprPtr lnot(ExprPtr e) { return std::make_shared<NotExpr>(e); }
   inline ExprPtr land(ExprPtr a, ExprPtr b) { return std::make_shared<AndExpr>(a, b); }
   inline ExprPtr land(std::vector<ExprPtr> ops) { return std::make_shared<AndExpr>(ops); }
   inline ExprPtr lor(ExprPtr a, ExprPtr b) { return std::make_shared<OrExpr>(a, b); }
   inline ExprPtr lor(std::vector<ExprPtr> ops) { return std::make_shared<OrExpr>(ops); }
   inline ExprPtr lxor(ExprPtr a, ExprPtr b) { return std::make_shared<XorExpr>(a, b); }
   inline ExprPtr lxor(std::vector<ExprPtr> ops) { return std::make_shared<XorExpr>(ops); }
   inline ExprPtr rising(int wireid) { return std::make_shared<IsRisingExpr>(wireid); }
   inline ExprPtr falling(int wireid) { return std::make_shared<IsFallingExpr>(wireid); }

   inline StmtPtr set(int wireid, ExprPtr value) { return std::make_shared<SetStmt>(wireid, value); }
   inline StmtPtr raw(const std::string& code) { return std::make_shared<RawStmt>(code); }
   inline std::shared_ptr<Block> block() { return std::make_shared<Block>(); }
   inline StmtPtr ifstmt(ExprPtr cond, StmtPtr thenB, StmtPtr elseB = nullptr)
   {
      return std::make_shared<IfStmt>(cond, thenB, elseB);
   }

} // namespace sim::codegen

#endif
