///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include <Langulus/PORI/Definition.hpp>
#include <Langulus/CT/DefineVerb.hpp>
#include <unordered_set>


namespace Langulus::PORI
{  
   ///                                                                        
   /// A verb definition                                                      
   class DefinitionVerb final : public Inner::Definition {
   protected:
      friend class Registry;
      friend class DefinitionData;
      friend struct Inner::MetaVerbNaked;
      template<unsigned> friend struct Inner::MetaVerbStructured_X8;

      // Verbs have antonyms, denoted via this 'negative' token         
      // For example, 'destroy' is the reverse of 'create'              
      // This is just syntax sugar - reverse token just does mass *= -1 
      ::std::string mNameOfReverse;

      // Verbs can be tokenized as operators - just syntax sugar        
      ::std::string mOperator;
      ::std::string mOperatorReverse;

      // Operators with stripped spaces around them                     
      Token mOperatorStripped;
      Token mOperatorReverseStripped;

      // Verb's reflected precedence                                    
      Real mPrecedence IF_SAFE(= 0);

      // A set of data types that are capable of doing the verb         
      using AbleList = ::std::unordered_set<DefinitionData const*>;
      AbleList mAble;

   public:
      using CTTI_ReflectAs = void;

      static constexpr Token InvalidName = "noverb";

      template<CT::Decayed>
      static auto Reflect(bool registered_by_type = false) -> DefinitionVerb const*;
      
      DefinitionVerb(Token const& cppname) noexcept
         : Definition {cppname} {}
   };

   /// Isolate an operator token                                              
   ///   @param token the operator                                            
   ///   @return the isolated operator token                                  
   constexpr Token IsolateOperator(Token const& token) noexcept {
      auto l = token.data();
      auto r = token.data() + token.size();
      while (l < r and *l <= 32)
         ++l;
      while (r > l and *(r - 1) <= 32)
         --r;
      return token.substr(l - token.data(), r - l);
   }
}