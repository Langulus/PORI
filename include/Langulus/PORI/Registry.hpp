///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include <Langulus/PORI/Meta.hpp>
#include <unordered_set>

#if not LANGULUS_FEATURE(MANAGED_REFLECTION)
   #error "This file shouldn't be included if MANAGED_REFLECTION is disabled"
#endif


namespace Langulus::PORI
{
   struct MetaException : Exception {
      using Exception::Exception;
   };

   using MetaSet = ::std::unordered_set<Definition const*>;


   ///                                                                        
   ///   The RTTI registry                                                    
   ///                                                                        
   /// Available only if managed reflection feature is enabled                
   class Registry {
      /*friend class DefinitionVerb;
      friend class DefinitionData;
      friend class DefinitionTag;
      friend class DefinitionConst;*/
      friend struct Inner::MetaTagPacked_16;
      friend struct Inner::MetaConstPacked_16;
      template<unsigned, unsigned>
      friend struct Inner::MetaDataStructured_XY;
      template<unsigned>
      friend struct Inner::MetaVerbStructured_X8;

      LANGULUS_API(PORI)
      static auto ReserveDataID(DefinitionData const*) -> size_t;
      LANGULUS_API(PORI)
      static void RegisterFileExtension(Token const&, DefinitionData*) assumptious;

      LANGULUS_API(PORI)
      static auto GetMetaDataByID(Inner::MetaDataStructured_XY<2, 2> const&) assumptious-> DefinitionData const*;
      LANGULUS_API(PORI)
      static auto GetMetaTagByID(Inner::MetaTagPacked_16 const&) assumptious-> DefinitionTag const*;
      LANGULUS_API(PORI)
      static auto GetMetaVerbByID(Inner::MetaVerbStructured_X8<1> const&) assumptious-> DefinitionVerb const*;
      LANGULUS_API(PORI)
      static auto GetMetaConstByID(Inner::MetaConstPacked_16 const&) assumptious-> DefinitionConst const*;

   public:
      LANGULUS_API(PORI)
      static auto RegisterData(Token const& cppname, Token const& token) -> DefinitionData&;
      LANGULUS_API(PORI)
      static auto RegisterConst(Token const& cppname, Token const& token) -> DefinitionConst&;
      LANGULUS_API(PORI)
      static auto RegisterTag(Token const& cppname, Token const& token) -> DefinitionTag&;
      LANGULUS_API(PORI)
      static auto RegisterVerb(
         Token const& cppname,
         Token const& token,     Token const& tokenRev,
         Token const& op,        Token const& opRev
      ) -> DefinitionVerb&;

      LANGULUS_API(PORI)
      static auto GetMetaDataByCppName(Token const&) noexcept -> DefinitionData const*;
      LANGULUS_API(PORI)
      static auto GetMetaTagByCppName(Token const&) noexcept -> DefinitionTag const*;
      LANGULUS_API(PORI)
      static auto GetMetaVerbByCppName(Token const&) noexcept -> DefinitionVerb const*;
      LANGULUS_API(PORI)
      static auto GetMetaConstByCppName(Token const&) noexcept -> DefinitionConst const*;

      LANGULUS_API(PORI)
      static auto GetMetaDataByToken (Token const&) assumptious -> DefinitionData const*;

      LANGULUS_API(PORI)
      static auto ResolveMetaDataToken(Token const&) -> DefinitionData const*;

      LANGULUS_API(PORI)
      static auto GetMetaTagByToken  (Token const&) assumptious -> DefinitionTag const*;
      LANGULUS_API(PORI)
      static auto GetMetaVerbByToken (Token const&) assumptious -> DefinitionVerb const*;
      LANGULUS_API(PORI)
      static auto GetMetaConstByToken(Token const&) assumptious -> DefinitionConst const*;

      LANGULUS_API(PORI)
      static auto GetAmbiguousMeta(Token const&) assumptious -> MetaSet const&;
      LANGULUS_API(PORI)
      static auto DisambiguateMeta(Token const&) -> Definition const*;
      LANGULUS_API(PORI)
      static auto ResolveFileExtension(Token const&) assumptious -> MetaSet const&;
      LANGULUS_API(PORI)
      static void UnloadBoundary(Token const&);

      LANGULUS_API(PORI)
      static auto GetShortestUnambiguousToken(Definition const*) -> std::string;
   };
}
