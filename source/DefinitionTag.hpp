///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include "Definition.hpp"
#include <Langulus/MetaTag.hpp>


namespace Langulus::PORI
{
   ///                                                                        
   /// Tag definition                                                         
   class DefinitionTag final : public Definition {
   protected:
      friend class Registry;
      friend struct Inner::MetaTagNaked;
      friend struct Inner::MetaTagPacked_16;

   public:
      using CTTI_ReflectAs = void;

      static constexpr Token InvalidName = "notag";

      template<CT::Decayed>
      static auto Reflect() -> DefinitionTag const*;

      DefinitionTag(Token const& cppname) noexcept
         : Definition {cppname} {}
   };
}