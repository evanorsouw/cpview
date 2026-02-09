
#ifndef _CODEGEN_H_
#define _CODEGEN_H_

#include <map>
#include <memory>
#include <string>
#include <sstream>
#include <vector>

namespace sim::codegen
{
   // Forward declarations
   struct node;
   using pnode = std::shared_ptr<node>;

   struct node
   {
      virtual ~node() = default;
      /* @brief generate C code for this node.
       * @param indent the indentation level
       * @returns C code string
       */
      virtual std::string toC(int indent = 0) const = 0;

      /* @brief optimize this node
       * @returns a new optimized pnode if possible, nullptr if there is nothing to optimize
       */
      virtual pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) = 0;

      static std::string tab(int indent) { return std::string(indent * 3, ' '); }

      std::vector<std::string> lines(int indent = 0) const
      {
         std::stringstream ss(toC());
         std::vector<std::string> lines;
         std::string line;
         while (std::getline(ss, line))
         {
            lines.push_back(tab(indent) + line);
         }
         return lines;
      }
   };

   /* @brief node that contains raw code that is not optimizable */
   struct rawnode : node
   {
      std::string code;
      rawnode(const std::string& c) : code(c) {}
      std::string toC(int indent) const override
      {
         std::string result;
         std::stringstream ss(code);
         int lines = 0;
         for (std::string line; std::getline(ss, line); )
         {
            lines++;
            result += tab(indent) + line + "\n";
         }
         if (lines == 1)
         {
            if (code.ends_with("\n"))
               return tab(indent) + code;
            return code;
         }
         return result;
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override { return nullptr; }
   };

   /* @brief a node representing a constant value */
   struct constnode : node
   {
      int value;
      constnode(int v) : value(v) {}
      std::string toC(int indent) const override
      {
         return tab(indent) + std::to_string(value);
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override { return nullptr; }
   };

   struct getnode : node
   {
      uint32_t wireid;
      getnode(uint32_t id) : wireid(id) {}
      std::string toC(int indent) const override
      {
         return tab(indent) + "get(" + std::to_string(wireid) + ")";
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         if (idremap.contains(wireid))
            wireid = idremap[wireid];
         if (wireid == 0 || wireid == 2)
            return std::make_shared<constnode>(0);
         if (wireid == 1)
            return std::make_shared<constnode>(1);
         if (idremap.contains(wireid))
            return std::make_shared<getnode>(idremap[wireid]);
         return nullptr;
      }
   };

   struct setnode : node
   {
      uint32_t wireid;
      pnode value;
      setnode(uint32_t id, pnode value) : wireid(id), value(value) {}
      std::string toC(int indent) const override
      {
         return tab(indent) + "set(" + std::to_string(wireid) + "," + value->toC() + ");";
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         auto newnode = value->optimize(conditional, idremap);
         if (newnode)
         {
            value = newnode;
         }
         auto copt = dynamic_cast<constnode*>(value.get());
         if (!conditional)
         {
            if (copt)
            {
               idremap[wireid] = copt->value;
               return std::make_shared<rawnode>("");
            }
            auto gopt = dynamic_cast<getnode*>(value.get());
            if (gopt)
            {
               idremap[wireid] = gopt->wireid;
               return std::make_shared<rawnode>("");
            }
         }
         return nullptr;
      }
   };

   struct notnode : node
   {
      pnode operand;
      notnode(pnode operand) : operand(operand) {}
      std::string toC(int indent) const override
      {
         return tab(indent) + "(1-" + operand->toC() + ")";
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         auto newnode = operand->optimize(conditional, idremap);
         if (newnode)
         {
            operand = newnode;
         }
         auto opt = dynamic_cast<constnode*>(operand.get());
         if (opt)
            return std::make_shared<constnode>(1 - opt->value);
         return nullptr;
      }
   };

   struct andnode : node
   {
      std::vector<pnode> operands;
      andnode(pnode left, pnode right) : operands{ left, right } {}
      andnode(std::vector<pnode> operands) : operands(std::move(operands)) {}
      std::string toC(int indent) const override
      {
         std::string result = "(";
         for (size_t i = 0; i < operands.size(); ++i)
         {
            if (i > 0) result += "&";
            result += operands[i]->toC();
         }
         return tab(indent) + result + ")";
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         std::vector<pnode> newOperands;
         for (const auto& op : operands)
         {
            auto newnode = op->optimize(conditional, idremap);
            if (!newnode)
            {
               newnode = op;
            }
            auto opt = dynamic_cast<constnode*>(newnode.get());
            if (opt && opt->value == 0)
               return std::make_shared<constnode>(0);
            if (opt && opt->value == 1)
               continue;
            newOperands.push_back(newnode);
         }
         if (newOperands.empty())
            return std::make_shared<constnode>(1);
         if (newOperands.size() == 1)
            return newOperands[0];
         if (newOperands.size() < operands.size())
            return std::make_shared<andnode>(newOperands);
         return nullptr;
      }
   };

   struct ornode : node
   {
      std::vector<pnode> operands;
      ornode(pnode left, pnode right) : operands{ left, right } {}
      ornode(std::vector<pnode> operands) : operands(std::move(operands)) {}
      std::string toC(int indent) const override
      {
         if (operands.size() == 0)
            return "0";
         std::string result = "(";
         for (size_t i = 0; i < operands.size(); ++i)
         {
            if (i > 0) result += "|";
            result += operands[i]->toC();
         }
         return tab(indent) + result + ")";
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         std::vector<pnode> newOperands;
         for (const auto& op : operands)
         {
            auto newnode = op->optimize(conditional, idremap);
            if (!newnode)
            {
               newnode = op;
            }
            auto opt = dynamic_cast<constnode*>(newnode.get());
            if (opt && opt->value == 1)
               return std::make_shared<constnode>(1);
            if (opt && opt->value == 0)
               continue;
            newOperands.push_back(newnode);
         }
         if (newOperands.empty())
            return std::make_shared<constnode>(0);
         if (newOperands.size() == 1)
            return newOperands[0];
         if (newOperands.size() < operands.size())
            return std::make_shared<ornode>(newOperands);
         return nullptr;
      }
   };

   struct xornode : node
   {
      std::vector<pnode> operands;
      xornode(pnode left, pnode right) : operands{ left, right } {}
      xornode(std::vector<pnode> operands) : operands(std::move(operands)) {}
      std::string toC(int indent) const override
      {
         std::string result = "(";
         for (size_t i = 0; i < operands.size(); ++i)
         {
            if (i > 0) result += "^";
            result += operands[i]->toC();
         }
         return tab(indent) + result + ")";
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         int constops = 0;
         std::vector<pnode> newOperands;
         for (const auto& op : operands)
         {
            auto newnode = op->optimize(conditional, idremap);
            if (!newnode)
            {
               newnode = op;
            }
            auto opt = dynamic_cast<constnode*>(newnode.get());
            if (opt)
            {
               constops ^= opt->value;
            }
            else
            {
               newOperands.push_back(newnode);
            }
         }
         if (constops)
         {
            newOperands.push_back(std::make_shared<constnode>(1));
         }
         if (newOperands.empty())
            return std::make_shared<constnode>(0);
         if (newOperands.size() == 1)
            return newOperands[0];
         if (newOperands.size() < operands.size())
            return std::make_shared<xornode>(newOperands);
         return nullptr;
      }
   };

   struct isrisingnode : node
   {
      uint32_t wireid;
      isrisingnode(uint32_t id) : wireid(id) {}
      std::string toC(int indent) const override
      {
         return tab(indent) + "isrising(" + std::to_string(wireid) + ")";
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         if (wireid < 3)
            return std::make_shared<constnode>(0);
         if (!conditional && idremap.contains(wireid))
            return std::make_shared<isrisingnode>(idremap[wireid]);
         return nullptr;
      }
   };

   struct isfallingnode : node
   {
      uint32_t wireid;
      isfallingnode(uint32_t id) : wireid(id) {}
      std::string toC(int indent) const override
      {
         return tab(indent) + "isfalling(" + std::to_string(wireid) + ")";
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         if (wireid < 3)
            return std::make_shared<constnode>(0);
         if (!conditional && idremap.contains(wireid))
            return std::make_shared<isfallingnode>(idremap[wireid]);
         return nullptr;
      }
   };

   /* @brief a collection of nodes grouped together */
   struct blocknode : node
   {
      std::vector<pnode> nodes;
      blocknode() = default;
      blocknode(std::vector<pnode> nodes) : nodes(std::move(nodes)) {}
      blocknode(std::initializer_list<pnode> nodes) : nodes(std::move(nodes)) {}
      void add(pnode node)
      {
         if (node)
         {
            nodes.push_back(node);
         }
      }
      std::string toC(int indent) const override
      {
         std::string result;
         for (const auto& n : nodes)
         {
            result += n->toC(indent);
            if (!result.empty() && result[result.size() - 1] != '\n')
               result += "\n";
         }
         return result;
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         std::vector<pnode> newnodes;
         auto optimized = false;
         for (size_t i = 0; i < nodes.size(); ++i)
         {
            auto newnode = nodes[i]->optimize(conditional, idremap);
            optimized |= newnode != nullptr;
            newnodes.push_back(newnode ? newnode : nodes[i]);
         }
         return optimized ? std::make_shared<blocknode>(newnodes) : nullptr;
      }
   };

   /* @brief a node that interprets a set of wires as a vector and converts
    * it to a variable assignment
    */
   struct getvaluenode : node
   {
      std::string varname;
      std::vector<uint32_t> wireids;
      getvaluenode(const std::string& varname, const std::vector<uint32_t>& wireids)
         : varname(varname), wireids(wireids) {
      }
      getvaluenode(const std::string& varname, uint32_t wireid)
         : varname(varname) {
         wireids.push_back(wireid);
      }
      std::string toC(int indent) const override
      {
         std::string rettype;
         if (wireids.size() <= 32)
            rettype = "uint32_t";
         else if (wireids.size() <= 64)
            rettype = "uint64_t";
         else
            rettype = "uint128_t";

         std::string mask = "1" + std::string(wireids.size() - 1, '0');
         std::string initvalue;
         std::string body;
         for (size_t i = wireids.size(); i-- > 0; )
         {
            initvalue += (wireids[i] == 1) ? '1' : '0';
            if (wireids[i] > 2)
            {
               body += tab(indent) + "if (get(" + std::to_string(wireids[i]) + ")) " + varname + " |= 0b" + mask + ";\n";
            }
            mask = "0" + mask.substr(0, wireids.size() - 1);
         }
         return tab(indent) + rettype + " " + varname + " = 0b" + initvalue + ";\n" + body;
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         auto optimized = false;
         std::vector<uint32_t> newwireids;
         for (size_t i = 0; i < wireids.size(); ++i)
         {
            auto id = wireids[i];
            if (idremap.contains(wireids[i]))
            {
               optimized = true;
               id = idremap[id];
            }
            newwireids.push_back(id);
         }
         return optimized ? std::make_shared<getvaluenode>(varname, newwireids) : nullptr;
      }
   };

   /* @brief a node that converts a variable value into a set of wire assignments
    */
   struct setvaluenode : node
   {
      std::string varname;
      std::vector<uint32_t> wireids;
      setvaluenode(const std::string& varname, std::vector<uint32_t> wireids) : varname(varname), wireids(wireids) {}
      std::string toC(int indent) const override
      {
         std::string mask = "1" + std::string(wireids.size() - 1, '0');
         std::string initvalue;
         std::string body;
         for (size_t i = wireids.size(); i-- > 0; )
         {
            if (wireids[i] > 2)
            {
               body += tab(indent) + "set(" + std::to_string(wireids[i]) + ",(" + varname + " & 0b" + mask + ")?1:0);\n";
            }
            mask = "0" + mask.substr(0, wireids.size() - 1);
         }
         return body;
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         auto optimized = false;
         std::vector<uint32_t> newwireids;
         for (size_t i = 0; i < wireids.size(); ++i)
         {
            auto id = wireids[i];
            if (idremap.contains(wireids[i]))
            {
               optimized = true;
               id = idremap[id];
            }
            newwireids.push_back(id);
         }
         return optimized ? std::make_shared<setvaluenode>(varname, newwireids) : nullptr;
      }
   };

   struct ifnode : node
   {
      pnode condition;
      pnode thenBranch;
      pnode elseBranch;  // can be nullptr
      ifnode(pnode cond, pnode thenB, pnode elseB = nullptr)
         : condition(cond), thenBranch(thenB), elseBranch(elseB) {
      }
      std::string toC(int indent) const override
      {
         auto result = tab(indent) + "if (" + condition->toC(0) + ")";
         if (thenBranch->lines().size() == 1 && (!elseBranch || elseBranch->lines().size() == 1))
         {
            result += " " + thenBranch->lines()[0];
            if (elseBranch)
            {
               result += " else " + elseBranch->lines()[0];
            }
            return result + "\n";
         }
         result += "\n" + tab(indent) + "{\n" + thenBranch->toC(indent + 1) + tab(indent) + "}\n";
         if (elseBranch)
         {
            result += tab(indent) + "else\n";
            result += tab(indent) + "{\n" + elseBranch->toC(indent + 1) + tab(indent) + "}\n";
         }
         return result;
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         codegen::pnode opt = condition->optimize(conditional, idremap);
         if (opt)
         {
            condition = opt;
         }
         auto pcond = dynamic_cast<constnode*>(condition.get());
         if (pcond && pcond->value == 1)
         {
            opt = thenBranch->optimize(false, idremap);
            if (opt)
               return thenBranch;
            return thenBranch;
         }
         if (pcond && pcond->value == 0)
         {
            if (!elseBranch)
               return std::make_shared<rawnode>("");
            opt = elseBranch->optimize(false, idremap);
            if (opt)
               return opt;
            return elseBranch;
         }
         opt = thenBranch->optimize(true, idremap);
         if (opt)
         {
            thenBranch = opt;
         }
         if (elseBranch)
         {
            opt = elseBranch->optimize(true, idremap);
            if (opt)
            {
               if (opt->toC() == "")
               {
                  elseBranch = std::make_shared<rawnode>("");
               }
               else
               {
                  elseBranch = opt;
               }
            }
         }
         return nullptr;
      }
   };

   struct switchnode : node
   {
      std::string varname;
      std::map<int, pnode> cases;
      switchnode(const std::string& varname, std::map<int, pnode> cases)
         : varname(varname), cases(cases) {
      }
      std::string toC(int indent) const override
      {
         std::string body = tab(indent) + "switch (" + varname + ")\n{\n";
         // check if cases are identical
         std::map<std::string, std::vector<int>> casecodes;
         for (auto& kv : cases)
         {
            casecodes[kv.second->toC(indent + 1)].push_back(kv.first);
         }
         std::map<int, std::pair<std::string, std::vector<int>>> sortedcasecodes;
         for (auto kv : casecodes)
         {
            sortedcasecodes[kv.second.front()] = kv;
         }
         for (auto kv : sortedcasecodes)
         {
            for (auto idx : kv.second.second)
            {
               body += tab(indent) + "case " + std::to_string(idx) + ":\n";
            }
            body += kv.second.first;
            body += tab(indent + 1) + "break;\n";
         }
         body += tab(indent) + "}";
         return body;
      }
      pnode optimize(bool conditional, std::map<uint32_t, uint32_t>& idremap) override
      {
         std::map<int, pnode> newcases;
         auto optimized = false;
         for (auto& kv : cases)
         {
            auto opt = kv.second->optimize(true, idremap);
            optimized |= opt != nullptr;
            if (!opt)
            {
               opt = kv.second;
            }
            newcases[kv.first] = opt;
         }
         return optimized ? std::make_shared<switchnode>(varname, newcases) : nullptr;
      }
   };

   /* @brief node that is added to the one-time initialization*/
   struct initnode : rawnode
   {
      initnode(const std::string& c) : rawnode(c)
      {
      }
   };

   /* @brief node that is added to the reusable code,
    * e.g. shared variables and functions
    */
   struct staticnode : rawnode
   {
      staticnode(const std::string& c) : rawnode(c) {}
   };

   inline std::map<uint32_t, uint32_t> optimizeIRCode(std::vector<std::pair<bool, pnode>>& nodes)
   {
      std::map<uint32_t, uint32_t> idremap;
      bool optimized;
      do
      {
         optimized = false;
         for (size_t i = 0; i < nodes.size(); ++i)
         {
            auto conditional = nodes[i].first;
            if (!nodes[i].second) continue;
            auto newnode = nodes[i].second->optimize(conditional, idremap);
            if (newnode)
            {
               nodes[i].second = newnode;
               optimized = true;
            }
         }
      } while (optimized);
      return idremap;
   }

} // namespace sim::codegen

#endif
