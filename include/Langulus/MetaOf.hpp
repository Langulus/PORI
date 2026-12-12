///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include <Langulus/CT/Retype.hpp>

#include "MetaData.hpp"
#include "MetaTag.hpp"
#include "MetaConst.hpp"
#include "MetaVerb.hpp"


namespace Langulus
{
   /// Data definition retrieval.                                             
   /// Some types, like tags/verbs for example, can be represented both as    
   /// DMeta and TMeta/VMeta, and this is useful to state a clear intent.     
   ///   @tparam T type to get data definition from                           
   ///   @return the definition                                               
   /*template<class T>
   DMeta MetaDataOf() {
      if constexpr (::std::is_void_v<T>)
         return {};
      else
         return PORI::DefinitionData::Reflect<CT::ReflectedAs<Deref<T>>>();
   }*/

   /// Tag definition retrieval.                                              
   /// Some types, like tags for example, can be represented both as DMeta    
   /// and TMeta, and this is useful to state a clear intent.                 
   ///   @tparam T type to get tag definition from                            
   ///   @return the definition                                               
   /*template<class T>
   TMeta MetaTagOf() {
      return PORI::DefinitionTag::Reflect<Decay<T>>();
   }*/

   /// Verb definition retrieval.                                             
   /// Some types, like verbs for example, can be represented both as DMeta   
   /// and VMeta, and this is useful to state a clear intent.                 
   ///   @tparam T type to get verb definition from                           
   ///   @return the definition                                               
   /*template<class T>
   VMeta MetaVerbOf() {
      return PORI::DefinitionVerb::Reflect<Decay<T>>();
   }*/

   /// Constant definition retrieval                                          
   ///   @tparam E constant to get definition from                            
   ///   @return the definition                                               
   /*template<auto E>
   CMeta MetaConstOf() {
      using T = decltype(E);
      using CONSTANTS = NamedValuesOf<T>;
      if constexpr (not CT::Void<CONSTANTS>) {
         // Reflecting named values                                     
         auto result = ForEachConstOr(CONSTANTS{}, []<class C>{
            if constexpr (C::Constant == E)
               return PORI::DefinitionConst::Reflect<T, C>();
            else
               return No {};
         });
         if constexpr (CT::Supported<decltype(result)>)
            return result;
         else
            return {};
      }
      return {};
   }*/

   /// Get the meta definition of a type, deducing whether it's a data, verb, 
   /// or tag. Note: anything can be data, so meta-data is given only if      
   /// not evaluated to be a tag or verb, which might not be desired. Use one 
   /// of the alternatives above to explicitly state your intent.             
   ///   @tparam T type to get meta definition of                             
   ///   @return the meta definition of the provided type                     
   template<class T>
   auto MetaOf() {
      using DT = Decay<T>;
      if constexpr (CT::DefineTag<DT>)
         return MetaTagOf<DT>();
      else if constexpr (CT::DefineVerb<DT>)
         return MetaVerbOf<DT>();
      else
         return MetaDataOf<T>();
   }

/*#if LANGULUS_FEATURE(MANAGED_REFLECTION)
   /// Convenience literals for getting meta definitions from token...        
   LANGULUS(INLINED)
   DMeta operator ""_dmeta(const char* token, size_t size) noexcept {
      return PORI::Registry::GetMetaDataByToken(Token {token, size});
   }

   LANGULUS(INLINED)
   TMeta operator ""_tmeta(const char* token, size_t size) noexcept {
      return PORI::Registry::GetMetaTagByToken(Token {token, size});
   }

   LANGULUS(INLINED)
   CMeta operator ""_cmeta(const char* token, size_t size) noexcept {
      return PORI::Registry::GetMetaConstByToken(Token {token, size});
   }

   LANGULUS(INLINED)
   VMeta operator ""_vmeta(const char* token, size_t size) noexcept {
      return PORI::Registry::GetMetaVerbByToken(Token {token, size});
   }
   
   /// ... as well as getting them manually                                   
   LANGULUS(INLINED)
   DMeta MetaDataOf(Token const& token) noexcept {
      return PORI::Registry::GetMetaDataByToken(token);
   }

   LANGULUS(INLINED)
   TMeta MetaTagOf(Token const& token) noexcept {
      return PORI::Registry::GetMetaTagByToken(token);
   }

   LANGULUS(INLINED)
   VMeta MetaVerbOf(Token const& token) noexcept {
      return PORI::Registry::GetMetaVerbByToken(token);
   }

   LANGULUS(INLINED)
   CMeta MetaConstOf(Token const& token) noexcept {
      return PORI::Registry::GetMetaConstByToken(token);
   }
#endif*/
}
