///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include "Export.hpp"
#include <Langulus/Utils/ASCII.hpp>
#include <Langulus/Assume.hpp>
#include <Langulus/HashOf.hpp>
#include <string>
#include <string_view>

#if LANGULUS_FEATURE(MANAGED_REFLECTION)
   #include <unordered_set>
   #include <array>
#endif


namespace Langulus::PORI
{
   using Lowercase = ::std::string;
   using Token = ::std::string_view;

   class Definition;
   class DefinitionConst;
   class DefinitionData;
   class DefinitionTag;
   class DefinitionVerb;
   class Registry;
   
   struct MetaConst;
   struct MetaData;
   struct MetaTag;
   struct MetaVerb;

   #if LANGULUS_FEATURE(MANAGED_REFLECTION)
      using BoundarySet = ::std::unordered_set<::std::string>;
   #endif
}

namespace Langulus
{
   using CMeta = PORI::MetaConst;
   using DMeta = PORI::MetaData;
   using TMeta = PORI::MetaTag;
   using VMeta = PORI::MetaVerb;
}

namespace Langulus::PORI::Inner
{
   #if LANGULUS_FEATURE(MANAGED_REFLECTION)
      struct MetaConstPacked_16;
      struct MetaTagPacked_16;
      template<unsigned ID_SIZE, unsigned PT_SIZE>
      struct MetaDataStructured_XY;
      template<unsigned ID_SIZE>
      struct MetaVerbStructured_X8;
   #endif

   struct MetaConstNaked;
   struct MetaTagNaked;
   struct MetaDataNaked;
   struct MetaVerbNaked;


   /// Convert a token to a lowercase string in the most portable way possible
   ///   @attention assumes token is ASCII                                    
   ///   @param token the token to lowercase                                  
   ///   @return the lowercase string                                         
   constexpr Lowercase ToLowercase(Token const& token) assumptious {
      LglsAssumeDev(IsASCII(token), "Token must be ASCII");
      Lowercase lc {token};
      for (char& c : lc)
         c = Langulus::ToLowercase(c);
      return lc;
   }
      
   /// Get the last, most relevant part of a token that may or may not have   
   /// namespaces in it. Essentially finds last "::" that isn't enclosed in   
   /// a template <>, and skip forward to that                                
   ///   @param token the token to scan                                       
   ///   @return the last token                                               
   constexpr Token ToLastToken(Token const& token) noexcept {
      size_t depth = 0;
      for (size_t i = token.size() - 1; i < token.size(); --i) {
         switch (token[i]) {
         case ':':
            // If no depth, then we found it                            
            if (not depth)
               return token.substr(i + 1, token.size() - i - 1);
            break;
         case '>':
            // Open template scope                                      
            ++depth;
            break;
         case '<':
            // Close template scope                                     
            if (depth)
               --depth;
            break;
         default:
            break;
         }
      }
      return token;
   }

#if LANGULUS_FEATURE(MANAGED_REFLECTION)
   ///                                                                        
   /// Relies on the definition limits to pack an ID into the smallest        
   /// possible space. We would never have 64bit worth of type definitions    
   /// in a program either way. If somehow you do, then you're probably doing 
   /// something wrong. The handle has to be transformed into a pointer, so   
   /// this requires an additional level of indirection.                      
   ///   @tparam BYTESIZE the size of the handle in bytes                     
   #pragma pack(push, 1)
   template<unsigned BYTESIZE>
   struct MetaPacked {
      using CTTI_Abstract  = Yup;
      using CTTI_POD       = Yup;
      using CTTI_Nullable  = Yup;
      using CTTI_Meta      = Yup;

   protected:
      friend class PORI::Registry;
      using Block = ::std::array<uint8_t, BYTESIZE>;
      static constexpr Block Zero {0};
      Block mHandle {0};

      union convert {
         size_t id_unprocessed;
         Block id_processed;

         explicit convert(size_t const& t) : id_unprocessed {t} {}
         explicit convert(const Block&  t) : id_unprocessed {0} {
            id_processed = t;
         }
      };

   public:
      constexpr MetaPacked() noexcept = default;
      constexpr MetaPacked(const MetaPacked&) noexcept = default;
      constexpr MetaPacked(MetaPacked&&) noexcept = default;
      constexpr MetaPacked(size_t id) noexcept {
         static_assert(sizeof(size_t) >= BYTESIZE);
         mHandle = convert(id).id_processed;
      }

      constexpr MetaPacked& operator = (const MetaPacked&) noexcept = default;
      constexpr MetaPacked& operator = (MetaPacked&&) noexcept = default;
      constexpr MetaPacked& operator = (size_t id) noexcept {
         static_assert(sizeof(size_t) >= BYTESIZE);
         mHandle = convert(id).id_processed;
         return *this;
      }

      LglsNoSideEffects
      constexpr explicit operator bool() const noexcept {
         return mHandle != Zero;
      }

      constexpr bool operator == (const MetaPacked& rhs) const noexcept {
         return mHandle == rhs.mHandle;
      }

      constexpr size_t GetID() const noexcept {
         if constexpr (BYTESIZE == 1)
            return static_cast<size_t>(mHandle[0]);
         else
            return convert(mHandle).id_unprocessed;
      }
   };
   #pragma pack(pop)
#endif

   ///                                                                        
   /// A naked pointer to a definition. Probably the fastest, but most        
   /// memory-inefficient on 64bit systems.                                   
   ///   @tparam T the type of the meta (data/tag/verb/const)                 
   template<class T>
   struct MetaNaked {
      using CTTI_Abstract  = Yup;
      using CTTI_POD       = Yup;
      using CTTI_Nullable  = Yup;
      using CTTI_Meta      = Yup;

   protected:
      const T* mDefinition = nullptr;

   public:
      constexpr MetaNaked() noexcept = default;
      constexpr MetaNaked(MetaNaked const&) noexcept = default;
      constexpr MetaNaked(MetaNaked&&) noexcept = default;
      constexpr MetaNaked(nullptr_t) noexcept {}
      constexpr MetaNaked(T const* d) noexcept
         : mDefinition {d} {}
      constexpr MetaNaked(Definition const* d) noexcept
         : mDefinition {dynamic_cast<T const*>(d)} {}

      constexpr MetaNaked& operator = (MetaNaked const&) noexcept = default;
      constexpr MetaNaked& operator = (MetaNaked&&) noexcept = default;
      constexpr MetaNaked& operator = (nullptr_t) noexcept {
         mDefinition = nullptr;
         return *this;
      }
      constexpr MetaNaked& operator = (const T* d) noexcept {
         mDefinition = d;
         return *this;
      }

      LglsNoSideEffects
      constexpr explicit operator bool() const noexcept {
         return mDefinition != nullptr;
      }

      constexpr explicit operator Definition const* () const noexcept {
         return static_cast<Definition const*>(mDefinition);
      }

      constexpr bool operator == (const MetaNaked& rhs) const noexcept {
         return mDefinition == rhs.mDefinition;
      }

      auto GetDefinition() const noexcept -> T const* {
         return mDefinition;
      }

      /// Get the name of the type, the result of NameOf                      
      auto GetName() const noexcept -> Token {
         if (mDefinition)
            return mDefinition->mNameOf;
         return T::InvalidName;
      }

      /// Get the info of the type, the result of InfoOf                      
      auto GetInfo() const noexcept -> Token {
         if (mDefinition)
            return mDefinition->mInfoOf;
         return {};
      }
   
      /// Get the name of the type as it appearch in C++                      
      auto GetCppName() const noexcept -> Token {
         if (mDefinition)
            return mDefinition->mCppNameOf;
         return {};
      }

      /// Get the type hash                                                   
      auto GetHash() const noexcept -> Hash {
         if (mDefinition)
            return mDefinition->mHash;
         return {};
      }
   
   #if LANGULUS_FEATURE(MANAGED_REFLECTION)
      /// Get the name of the type, the result of NameOf                      
      auto GetShortestUnambiguousToken() const noexcept -> ::std::string {
         if (mDefinition)
            return mDefinition->GetShortestUnambiguousToken();
         return T::InvalidName;
      }
   #endif

      /// Get the major version                                               
      unsigned GetVersionMajor() const noexcept {
         if (mDefinition)
            return mDefinition->mVersionMajor;
         return 0;
      }

      /// Get the minor version                                               
      unsigned GetVersionMinor() const noexcept {
         if (mDefinition)
            return mDefinition->mVersionMinor;
         return 0;
      }
   };
}
