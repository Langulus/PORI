///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include "PORI/Meta.hpp"
#include <Langulus/CT/DefineTag.hpp>


namespace Langulus::PORI::Inner
{
#if LANGULUS_FEATURE(MANAGED_REFLECTION)
   ///                                                                        
   /// Supports up to 65,535 tags                                             
   #pragma pack(push, 1)
   struct MetaTagPacked_16 : MetaPacked<2> {
      using CTTI_Abstract = No;
      using CTTI_Named    = Yes<"TMeta">;

      using Base = MetaPacked;

      constexpr MetaTagPacked_16() noexcept = default;
      constexpr MetaTagPacked_16(MetaTagPacked_16 const&) noexcept = default;
      constexpr MetaTagPacked_16(MetaTagPacked_16&&) noexcept = default;
      constexpr MetaTagPacked_16(nullptr_t) noexcept;
      constexpr MetaTagPacked_16(Definition const*) noexcept;
      constexpr MetaTagPacked_16(DefinitionTag const*) noexcept;

      constexpr MetaTagPacked_16& operator = (MetaTagPacked_16 const&) noexcept = default;
      constexpr MetaTagPacked_16& operator = (MetaTagPacked_16&&) noexcept = default;
      constexpr MetaTagPacked_16& operator = (nullptr_t) noexcept;
      constexpr MetaTagPacked_16& operator = (DefinitionTag const*) noexcept;
      
      constexpr bool operator == (const MetaTagPacked_16&) const noexcept;
      
      constexpr explicit operator Definition const* () const noexcept;

      auto GetName()          const noexcept -> Token;
      auto GetInfo()          const noexcept -> Token;
      auto GetCppName()       const noexcept -> Token;
      auto GetHash()          const noexcept -> Hash;
      auto GetVersionMajor()  const noexcept -> unsigned;
      auto GetVersionMinor()  const noexcept -> unsigned;
      auto GetDefinition()    const noexcept -> DefinitionTag const*;

      IF_SAFE(explicit operator bool() const noexcept);
   };
   #pragma pack(pop)
   
   static_assert(sizeof(MetaTagPacked_16) == 2);
#endif
   
   ///                                                                        
   /// A naked pointer to a definition. Probably the fastest, but most        
   /// memory-inefficient on 64bit systems.                                   
   struct MetaTagNaked : MetaNaked<DefinitionTag> {
      using CTTI_Abstract = No;
      using CTTI_Named    = Yes<"TMeta">;

      using Base = MetaNaked;
      using Base::Base;
      using Base::operator =;
      using Base::operator bool;
   };
}

namespace Langulus::PORI
{
   #if LANGULUS_FEATURE(MANAGED_REFLECTION)
      struct MetaTag : Inner::MetaTagPacked_16 {};
   #else
      struct MetaTag : Inner::MetaTagNaked {};
   #endif
}

#if defined(LANGULUS_LIBRARY_LOGGER)
namespace fmt
{
   ///                                                                        
   /// Extend FMT to be capable of logging tag types                          
   template<>
   struct formatter<::Langulus::PORI::MetaTag> {
      using M = ::Langulus::PORI::MetaTag;

      template<class CONTEXT>
      constexpr auto parse(CONTEXT& ctx) {return ctx.begin();}

      template<class CONTEXT>
      auto format(M const& c, CONTEXT& ctx) const {
         return format_to(ctx.out(), "{}", c.GetName());
      }
   };
}
#endif

#include <Langulus/Utils/StaticTypeSet.hpp>

#if LANGULUS_FEATURE(MANAGED_REFLECTION)
   #include <Langulus/PORI/Registry.hpp>
#else
   #include <optional>
#endif

namespace Langulus
{
   namespace PORI::Inner
   {
      struct ReflectionSet;
   }

   /// Reflects tag T, by comparing it with all other reflected types in an   
   /// unspecified order. This call might yield different reflections when    
   /// invoked from different include chains. A reflection can be considered  
   /// complete once all relevant types in a system have been reflected - then
   /// the order doesn't matter anymore, as reflection will end up aggregating
   /// all the relationships between all types, resulting in the same data.   
   ///   @tparam T type to get tag definition of                              
   ///   @return the tag interface                                            
   template<CT::DefineTag T, auto UNIQUE = []{}>
   TMeta MetaTagOf() {
      static_assert(CT::Decayed<T>,
         "CT::DefineTag should guarantee T is decayed");

      constexpr auto cppname = CppNameOf<T>();
      auto definition = PORI::Registry::GetMetaTagByCppName(cppname);

      if constexpr (StaticTypeSetInsert<PORI::Inner::ReflectionSet, T, 0, UNIQUE>()) {
         // T might be already registered with some properties          
         // from another include chain. We have to merge the new POV    
         // if that's the case.                                         
         if (not definition)
            definition = PORI::Registry::RegisterTag(cppname);
      }

      if constexpr (CT::Complete<T>) {
         using LIST = decltype(GetStaticTypeSet<PORI::Inner::ReflectionSet>());
         ForEach(LIST{}, [&definition]<class T2> {
            if constexpr (CT::Complete<T2>) {
               //TODO
            }
         });
      }

      return definition;
   }
}