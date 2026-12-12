///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include "MetaData.hpp"
#include <Langulus/CT/DefineConst.hpp>


namespace Langulus::PORI
{
   using FFiller = void (*)(void* destination);
}

namespace Langulus::PORI::Inner
{
#if LANGULUS_FEATURE(MANAGED_REFLECTION)
   ///                                                                        
   /// Relies on the definition limits to pack an ID into the smallest        
   /// possible space, but also uses some additional bits to encode some      
   /// often used information about the definition. The handle still has      
   /// to be transformed into a pointer for more advanced uses, but in        
   /// general it is likely to avoid an indirection altogether at the         
   /// cost of a bitwise operation, making it a bit more cache-friendly,      
   /// and worth experimenting with                                           
   #pragma pack(push, 1)
   struct MetaConstPacked_16 : MetaPacked<2> {
      using CTTI_Abstract = No;
      using CTTI_Named    = Yes<"CMeta">;

      using Base = MetaPacked;

      constexpr MetaConstPacked_16() noexcept = default;
      constexpr MetaConstPacked_16(MetaConstPacked_16 const&) noexcept = default;
      constexpr MetaConstPacked_16(MetaConstPacked_16&&) noexcept = default;
      constexpr MetaConstPacked_16(nullptr_t) noexcept;
      constexpr MetaConstPacked_16(Definition const*) noexcept;
      constexpr MetaConstPacked_16(DefinitionConst const*) noexcept;

      constexpr MetaConstPacked_16& operator = (MetaConstPacked_16 const&) noexcept = default;
      constexpr MetaConstPacked_16& operator = (MetaConstPacked_16&&) noexcept = default;
      constexpr MetaConstPacked_16& operator = (nullptr_t) noexcept;
      constexpr MetaConstPacked_16& operator = (DefinitionConst const*) noexcept;

      constexpr bool operator == (const MetaConstPacked_16&) const noexcept;

      constexpr explicit operator Definition const* () const noexcept;

      auto GetName()          const noexcept -> Token;
      auto GetInfo()          const noexcept -> Token;
      auto GetCppName()       const noexcept -> Token;
      auto GetHash()          const noexcept -> Hash;
      auto GetVersionMajor()  const noexcept -> unsigned;
      auto GetVersionMinor()  const noexcept -> unsigned;
      auto GetDefinition()    const noexcept -> DefinitionConst const*;

      IF_SAFE(explicit operator bool() const noexcept);

      auto GetType()   const noexcept -> DMeta;
      auto GetFiller() const noexcept -> FFiller;
   };
   #pragma pack(pop)
   
   static_assert(sizeof(MetaConstPacked_16) == 2);
#endif

   ///                                                                        
   /// A naked pointer to a definition. Probably the fastest, but most        
   /// memory-inefficient on 64bit systems                                    
   struct MetaConstNaked : MetaNaked<DefinitionConst> {
      using CTTI_Abstract = No;
      using CTTI_Named    = Yes<"CMeta">;

      using MetaNaked::MetaNaked;
      using MetaNaked::operator =;
      using MetaNaked::operator bool;

      auto GetType()   const noexcept -> DMeta;
      auto GetFiller() const noexcept -> FFiller;
   };
}

namespace Langulus::PORI
{
   #if LANGULUS_FEATURE(MANAGED_REFLECTION)
      struct MetaConst : Inner::MetaConstPacked_16 {};
   #else
      struct MetaConst : Inner::MetaConstNaked {};
   #endif
}

#if defined(LANGULUS_LIBRARY_LOGGER)
namespace fmt
{
   ///                                                                        
   /// Extend FMT to be capable of logging constant types                     
   template<>
   struct formatter<::Langulus::PORI::MetaConst> {
      using M = ::Langulus::PORI::MetaConst;

      template<class CONTEXT>
      constexpr auto parse(CONTEXT& ctx) {return ctx.begin();}

      template<class CONTEXT>
      auto format(M const& c, CONTEXT& ctx) const {
         return format_to(ctx.out(), "{}", c.GetName());
      }
   };
}
#endif

#if LANGULUS_FEATURE(MANAGED_REFLECTION)
   #include <Langulus/PORI/Registry.hpp>
#else
   #include <optional>
#endif

namespace Langulus
{
   /// Constant definition retrieval.                                         
   /// This doesn't need to be an unique call every time, since instantiating 
   /// E presumes its type was complete beforehand.                           
   ///   @tparam E constant to get definition from                            
   ///   @return the definition                                               
   template<auto E>
   CMeta MetaConstOf() {
      using T = decltype(E);
      using CONSTANTS = NamedValuesOf<T>;

      if constexpr (not CT::Void<CONSTANTS>) {
         // Reflecting named values                                     
         auto result = ForEachConstOr(CONSTANTS{}, []<class C>{
            if constexpr (C::Constant == E) {
               constexpr auto cppname = CppNameOf<E>();
               auto definition = PORI::Registry::GetMetaConstByCppName(cppname);
               if (not definition)
                  definition = PORI::Registry::RegisterConst(cppname);
                  
               //TODO
               return definition;
            }
            else return No {};
         });
         
         if constexpr (CT::Supported<decltype(result)>)
            return result;
         else
            return {};
      }
      return {};
   }
}