///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include "PORI/Meta.hpp"
#include <Langulus/Utils/Pot.hpp>
#include <Langulus/CT/Pooled.hpp>
#include <Langulus/CT/Comparable.hpp>
#include <unordered_map>
#include <unordered_set>


namespace Langulus::Fractalloc
{
   struct Allocator;
}

namespace Langulus::Annies
{
   struct Many;
   struct Neat;
   struct Any;
   template<class> 
   struct TVerb;
   using Verb = TVerb<void>;
}

namespace Langulus
{
   struct Describe;
}

namespace Langulus::PORI
{
   struct Block;

   using FUnary         = void     (*)(void* self);
   using FBinary        = void     (*)(void* from, void* to);
   using FSerialize     = size_t   (*)(void const* from, void* to, void* context);
   using FDescribe      = void     (*)(void* self, Describe&& describe);
   using FCompare       = Compared (*)(const void* lhs, const void* rhs);
   using FCompareEqual  = bool     (*)(const void* lhs, const void* rhs);
   using FResolve       = Block    (*)(void* self);
   using FHash          = Hash     (*)(void* self);
   using FReference     = int      (*)(void* self, int modifier);
   using FDispatch      = bool     (*)(void* self, Annies::Verb& verb);
   using FDispatchUnary = bool     (*)(Annies::Verb& verb);
   using FAccessMember  = void*    (*)(void* owner);
   using FMethod        = void     (*)(void* self, void const* const* in, void* out);
   using FUnpack        = FAccessMember;
   using FTypeRetriever = DefinitionData const* (*)();

   /// Type-erased member variable reflection                                 
   struct Member {
      using CTTI_ReflectAs = void;

      // Type of data.                                                  
      FTypeRetriever type IF_SAFE(= nullptr);
      // Get pointer to the member.                                     
      FAccessMember member IF_SAFE(= nullptr);
      // Number of elements in mData (in case of an array).             
      size_t extent IF_SAFE(= 1);
      // The member is a scalar or C array of its reflected type.       
      bool contiguous = false;
      // Set only when the exact CTTI_ContiguousLayoutOwner provides    
      // a consteval CTTI_ContiguousLayout() proof that its reflected   
      // members cover contiguous TypeOf<Owner> storage in order.       
      // This is a type-author contract about layout, not a proof of    
      // object lifetime or legal C++ array access.                     
      bool contiguousGroup = false;
      // Element type of that compile-time-proven array.                
      FTypeRetriever contiguousType = nullptr;
      // Tags.                                                          
      ::std::unordered_set<DefinitionTag const*> tags;
      // Name of the member.                                            
      ::std::string name;

      template<class HANDLE, class OWNER = typename HANDLE::Owner>
      static auto From() -> Member;
   };
   
   /// Type-erased method reflection                                          
   struct Method {
      using CTTI_ReflectAs = void;

      // Type of the returned data. Nullptr means void.                 
      DefinitionTag const* return_type = nullptr;
      // List of argument types                                         
      ::std::vector<DefinitionTag const*> argument_types;
      // Any method, wrapped in a call                                  
      FMethod invoke = nullptr;
      // Name of the method.                                            
      ::std::string name;

      template<class HANDLE>
      static auto From() -> Method;
   };
   
   /// Used to reflect a base                                                 
   struct Base {
      using CTTI_ReflectAs = void;

      // Type of the base.                                              
      DefinitionData const* type IF_SAFE(= nullptr);
      // True when base completely fills the derived type.              
      bool binaryCompatible = false;
      // Get a pointer to the base inside an instance.                  
      // If nullptr, then base is imposed. Imposed bases are not        
      // serialized and don't participate in type-distance              
      // computation or dispatching. They are just used to associate    
      // data types.                                                    
      FAccessMember getBase = nullptr;

      template<CT::Dense T, CT::Dense BASE> static auto
      From() assumptious -> Base;
   };
   
   /// Used to reflect a morphism                                             
   struct Morphism {
      using CTTI_ReflectAs = void;

      // Simple converter, encapsulating a static_cast.                 
      FBinary convert = nullptr;//TODO force these to be const on the left hand side
      // A serializer if supported, also takes in a context.            
      FSerialize serialize = nullptr;
   };

   /// Used to reflect an ability                                             
   struct Ability {
      using CTTI_ReflectAs = void;

      FDispatch binary = nullptr;
      FDispatchUnary unary = nullptr;
   };

   using MemberList   = ::std::vector<Member>;
   using MethodList   = ::std::vector<Method>;
   using VerbList     = ::std::unordered_map<DefinitionVerb const*, Ability>;
   using BaseList     = ::std::vector<Base>;
   using MorphismList = ::std::unordered_map<DefinitionData const*, Morphism>;
   using ValuesList   = ::std::vector<DefinitionConst const*>;
}

namespace Langulus::PORI::Inner
{
#if LANGULUS_FEATURE(MANAGED_REFLECTION)
   ///                                                                        
   /// These rely on the definition limits to pack an ID into the smallest    
   /// possible space, but also uses some additional bits to encode some      
   /// often used information about the definition. The handle still has      
   /// to be transformed into a pointer for more advanced uses, but in        
   /// general it is likely to avoid an indirection altogether at the         
   /// cost of a bitwise operation, making it a bit more cache-friendly,      
   /// and worth experimenting with                                           
   template<unsigned S>
   struct Structured;

   /// Encodes most frequently used properties                                
   #pragma pack(push, 1)
   template<> struct Structured<1> {
   protected:
      union {
         struct {
            // The set of the main properties                           
            bool sparse     : 2;    // Supports up to 2 levels of       
                                    // indirection. Value of 3 means    
                                    // there are more than 2, or any    
                                    // of indirections has different    
                                    // constness.                       
            bool constant   : 1;    // 1 if any indirection is constant 
                                    // If sparse == 3, constness might  
                                    // vary between indirections.       
            bool deep       : 1;
            bool pod        : 1;
            bool nullable   : 1;
            bool referenced : 1;
            bool resolvable : 1;
         };
         uint8_t all {};
      };
   };
   #pragma pack(pop)

   /// Encodes most frequently used properties and the size up to 255 bytes   
   #pragma pack(push, 1)
   template<> struct Structured<2> {
   protected:
      union {
         struct {
            // Stores the size up to 255 bytes                          
            // A value of zero means size is bigger, and a lookup       
            // into the definition is required. The size of the type    
            // is probably the most used property                       
            uint8_t size;

            // The set of the main properties                           
            bool sparse     : 2;    // Supports up to 2 levels of       
                                    // indirection. Value of 3 means    
                                    // there are more than 2, or any    
                                    // of indirections has different    
                                    // constness.                       
            bool constant   : 1;    // 1 if any indirection is constant 
                                    // If sparse == 3, constness might  
                                    // vary between indirections.       
            bool deep       : 1;
            bool pod        : 1;
            bool nullable   : 1;
            bool referenced : 1;
            bool resolvable : 1;
         };
         uint16_t all {};
      };
   };
   #pragma pack(pop)

   /// This is the most commonly used packing tactic, until proven not        
   /// sufficient. It contains the most packed properties and should be       
   /// the fastest, due to the smallest chance of an indirection              
   /// Packing strategy that can't exceed 2^(8*ID_SIZE)-2 possible types      
   ///   @tparam ID_SIZE the size reserved for unique ID                      
   ///   @tparam PT_SIZE the size reserved for properties                     
   #pragma pack(push, 1)
   template<unsigned ID_SIZE, unsigned PT_SIZE>
   struct MetaDataStructured_XY : MetaPacked<ID_SIZE>, Structured<PT_SIZE> {
   protected:
      friend class PORI::Registry;

      using Structured<PT_SIZE>::sparse;
      using Structured<PT_SIZE>::constant;
      using Structured<PT_SIZE>::deep;
      using Structured<PT_SIZE>::pod;
      using Structured<PT_SIZE>::nullable;
      using Structured<PT_SIZE>::referenced;
      using Structured<PT_SIZE>::resolvable;
      using Structured<PT_SIZE>::all;


   public:
      using CTTI_Abstract = No;
      using CTTI_Named    = Yes<"DMeta">;

      using Base = MetaPacked<ID_SIZE>;

      constexpr MetaDataStructured_XY() noexcept = default;
      constexpr MetaDataStructured_XY(MetaDataStructured_XY const&) noexcept = default;
      constexpr MetaDataStructured_XY(MetaDataStructured_XY&&) noexcept = default;
      constexpr MetaDataStructured_XY(nullptr_t) noexcept : Base {0} {}

      MetaDataStructured_XY(Definition const*) noexcept;
      MetaDataStructured_XY(DefinitionData const*) noexcept;

      constexpr MetaDataStructured_XY& operator = (MetaDataStructured_XY const&) noexcept = default;
      constexpr MetaDataStructured_XY& operator = (MetaDataStructured_XY&&) noexcept = default;
      MetaDataStructured_XY& operator = (DefinitionData const*) noexcept;

      bool Is(const MetaDataStructured_XY&) const noexcept;
      bool IsSame(MetaDataStructured_XY const&) const noexcept;

      /// Check if two meta definitions match exactly                         
      ///   @param other the type to compare against                          
      ///   @return true if types match                                       
      constexpr bool IsExact(MetaDataStructured_XY const& other) const noexcept {
         return all == other.all and Base::operator == (other);
      }

      constexpr bool operator == (MetaDataStructured_XY const& other) const noexcept {
         return IsExact(other);
      }

      explicit operator Definition const* () const noexcept;

      auto GetDefinition()         const noexcept -> DefinitionData const*;
      constexpr auto GetSize()     const noexcept -> size_t;
      auto GetAlignment()          const noexcept -> pot_t;
      auto GetName()               const noexcept -> Token;
      auto GetInfo()               const noexcept -> Token;
      auto GetCppName()            const noexcept -> Token;
      auto GetHash()               const noexcept -> Hash;
      auto GetFiles()              const noexcept -> Token;
      auto GetSuffix()             const noexcept -> Token;
      auto GetVersionMajor()       const noexcept -> unsigned;
      auto GetVersionMinor()       const noexcept -> unsigned;
      auto GetMinAllocation()      const noexcept -> pot_t;
      auto GetAllocationTable()    const noexcept -> size_t const*;

      #if LANGULUS_FEATURE(MANAGED_REFLECTION)
         auto GetShortestUnambiguousToken() const noexcept -> ::std::string;
      #endif

      #if LANGULUS_FEATURE(MANAGED_MEMORY)
         auto GetMinPoolsize()     const noexcept -> pot_t;
         auto GetPoolTactic()      const noexcept -> PoolTactic;
      #endif

      constexpr auto GetIndirections() const noexcept -> size_t;
      constexpr auto GetIndirections(bool& custom_pointer_encountered) const noexcept -> size_t;
      constexpr auto GetPointerSpecification() const noexcept -> PointerSpecification;
      constexpr bool IsDense()     const noexcept;
      constexpr bool IsSparse()    const noexcept;
      constexpr bool IsConstant()  const noexcept;
      constexpr bool IsMutable()   const noexcept;
      constexpr bool IsDeep()      const noexcept;
      constexpr bool IsPOD()       const noexcept;
      constexpr bool IsNullable()  const noexcept;
      constexpr bool IsAbstract()  const noexcept;
      constexpr bool IsExecutable()const noexcept;
      constexpr bool HasGetHashMethod() const noexcept;

      auto GetDereffer()           const noexcept -> FBinary;
      auto GetDestructor()         const noexcept -> FUnary;
      auto GetReferencer()         const noexcept -> FReference;
      auto GetResolver()           const noexcept -> FResolve;
      auto GetDefaultConstructor() const noexcept -> FUnary;
      auto GetDescribeConstructor()const noexcept -> FDescribe;
      auto GetReferConstructor()   const noexcept -> FBinary;
      auto GetReferAssigner()      const noexcept -> FBinary;
      auto GetMoveConstructor()    const noexcept -> FBinary;
      auto GetMoveAssigner()       const noexcept -> FBinary;
      auto GetAbandonConstructor() const noexcept -> FBinary;
      auto GetAbandonAssigner()    const noexcept -> FBinary;
      auto GetDisownConstructor()  const noexcept -> FBinary;
      auto GetDisownAssigner()     const noexcept -> FBinary;
      auto GetCloneConstructor()   const noexcept -> FBinary;
      auto GetCloneAssigner()      const noexcept -> FBinary;
      auto GetCopyConstructor()    const noexcept -> FBinary;
      auto GetCopyAssigner()       const noexcept -> FBinary;
      auto GetComparer()           const noexcept -> FCompare;
      auto GetComparerEqual()      const noexcept -> FCompareEqual;
      auto GetHasher()             const noexcept -> FHash;
      
      auto GetDeptr(size_t = 1)    const -> MetaDataStructured_XY;
      auto GetOrigin()             const -> MetaDataStructured_XY;
      auto GetDecvqAll()           const -> MetaDataStructured_XY;
      auto GetDecvq()              const -> MetaDataStructured_XY;
      auto AddPtr()                const -> MetaDataStructured_XY;
      auto AddConst()              const -> MetaDataStructured_XY;
      auto GetConcrete()           const -> MetaDataStructured_XY;
      auto GetMostConcrete()       const -> MetaDataStructured_XY;
      auto GetProducer()           const -> MetaDataStructured_XY;
            
      auto GetBases()              const noexcept -> BaseList const&;
      auto GetVerbs()              const noexcept -> VerbList const&;
      auto GetMembers()            const noexcept -> MemberList const&;
      auto GetMethods()            const noexcept -> MethodList const&;
      auto GetNamedValues()        const noexcept -> ValuesList const&;
      auto GetMorphismsTo()        const noexcept -> MorphismList const&;
      auto GetMorphism(MetaDataStructured_XY) const noexcept -> Morphism;

      bool GetBase(MetaDataStructured_XY type, size_t nth, Base& base) const;
      auto GetMember(TMeta trait, DMeta type, size_t& offset) const noexcept -> Member const*;
      auto GetMethod(Token name) const noexcept -> Method const*;
      bool CastsTo(MetaDataStructured_XY other, size_t count = 1, bool binary_compatible = false, bool advanced = false) const;

      IF_SAFE(LglsNoSideEffects explicit operator bool() const noexcept);
   };
   #pragma pack(pop)
#endif

   ///                                                                        
   /// A naked pointer to a definition. Probably (not likely) the fastest,    
   /// but most memory-inefficient on 64bit systems                           
   struct MetaDataNaked : MetaNaked<DefinitionData> {
      using CTTI_Abstract = No;
      using CTTI_Named    = Yes<"DMeta">;

      using Base = MetaNaked;
      using Base::Base;
      using Base::operator =;
      using Base::operator bool;

      bool Is(const MetaDataNaked&) const noexcept;
      bool IsSame(const MetaDataNaked&) const noexcept;
      bool IsExact(const MetaDataNaked&) const noexcept;

      auto GetSize()               const noexcept -> size_t;
      auto GetAlignment()          const noexcept -> pot_t;
      auto GetFiles()              const noexcept -> Token;
      auto GetSuffix()             const noexcept -> Token;
      auto GetMinAllocation()      const noexcept -> pot_t;
      auto GetAllocationTable()    const noexcept -> size_t const*;

      #if LANGULUS_FEATURE(MANAGED_MEMORY)
         auto GetMinPoolsize()     const noexcept -> pot_t;
         auto GetPoolTactic()      const noexcept -> PoolTactic;
      #endif
                                    
      auto GetIndirections()       const noexcept -> size_t;
      auto GetIndirections(bool& custom_pointer_encountered) const noexcept -> size_t;
      auto GetPointerSpecification() const noexcept -> PointerSpecification;
      bool IsDense()               const noexcept;
      bool IsSparse()              const noexcept;
      bool IsConstant()            const noexcept;
      bool IsMutable()             const noexcept;
      bool IsDeep()                const noexcept;
      bool IsPOD()                 const noexcept;
      bool IsNullable()            const noexcept;
      bool IsAbstract()            const noexcept;
      bool IsExecutable()          const noexcept;
      bool HasGetHashMethod()      const noexcept;

      auto GetDereffer()           const noexcept -> FBinary;
      auto GetDestructor()         const noexcept -> FUnary;
      auto GetReferencer()         const noexcept -> FReference;
      auto GetResolver()           const noexcept -> FResolve;
      auto GetDefaultConstructor() const noexcept -> FUnary;
      auto GetDescribeConstructor()const noexcept -> FDescribe;
      auto GetReferConstructor()   const noexcept -> FBinary;
      auto GetReferAssigner()      const noexcept -> FBinary;
      auto GetMoveConstructor()    const noexcept -> FBinary;
      auto GetMoveAssigner()       const noexcept -> FBinary;
      auto GetAbandonConstructor() const noexcept -> FBinary;
      auto GetAbandonAssigner()    const noexcept -> FBinary;
      auto GetDisownConstructor()  const noexcept -> FBinary;
      auto GetDisownAssigner()     const noexcept -> FBinary;
      auto GetCloneConstructor()   const noexcept -> FBinary;
      auto GetCloneAssigner()      const noexcept -> FBinary;
      auto GetCopyConstructor()    const noexcept -> FBinary;
      auto GetCopyAssigner()       const noexcept -> FBinary;
      auto GetComparer()           const noexcept -> FCompare;
      auto GetComparerEqual()      const noexcept -> FCompareEqual;
      auto GetHasher()             const noexcept -> FHash;

      auto GetDeptr(size_t = 1)    const -> MetaDataNaked;
      auto GetOrigin()             const -> MetaDataNaked;
      auto GetDecvqAll()           const -> MetaDataNaked;
      auto GetDecvq()              const -> MetaDataNaked;
      auto AddPtr()                const -> MetaDataNaked;
      auto AddConst()              const -> MetaDataNaked;
      auto GetConcrete()           const -> MetaDataNaked;
      auto GetMostConcrete()       const -> MetaDataNaked;
      auto GetProducer()           const -> MetaDataNaked;

      auto GetBases()              const noexcept -> BaseList const&;
      auto GetVerbs()              const noexcept -> VerbList const&;
      auto GetMembers()            const noexcept -> MemberList const&;
      auto GetMethods()            const noexcept -> MethodList const&;
      auto GetNamedValues()        const noexcept -> ValuesList const&;
      auto GetMorphismsTo()        const noexcept -> MorphismList const&;
      auto GetMorphism(MetaDataNaked) const noexcept -> Morphism;

      bool GetBase(MetaDataNaked type, size_t nth, Base& base) const;
      auto GetMember(TMeta trait, DMeta type, size_t& offset) const noexcept -> Member const*;
      auto GetMethod(Token name) const noexcept -> Method const*;
      bool CastsTo(MetaDataNaked other, size_t count = 1, bool binary_compatible = false, bool advanced = false) const;
   };
}

namespace Langulus::PORI
{
   #if defined(LANGULUS_EXPORT_ALL) or defined(LANGULUS_EXPORT_PORI)
      extern template struct Inner::MetaDataStructured_XY<2, 2>;
   #else
      template struct LANGULUS_IMPORT() Inner::MetaDataStructured_XY<2, 2>;
   #endif

   #if LANGULUS_FEATURE(MANAGED_REFLECTION)
      struct MetaData : Inner::MetaDataStructured_XY<2, 2> {
         using Inner::MetaDataStructured_XY<2, 2>::MetaDataStructured_XY;
         using Inner::MetaDataStructured_XY<2, 2>::operator =;
      };
   #else
      struct MetaData : Inner::MetaDataNaked {
         using Inner::MetaDataNaked::MetaDataNaked;
         using Inner::MetaDataNaked::operator =;
      };
   #endif
}

#if defined(LANGULUS_LIBRARY_LOGGER)
namespace fmt
{
   ///                                                                        
   /// Extend FMT to be capable of logging data types                         
   template<>
   struct formatter<::Langulus::PORI::MetaData> {
      using M = ::Langulus::PORI::MetaData;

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

   /// Reflects type T, by comparing it with all other reflected types in an  
   /// unspecified order. This call might yield different reflections when    
   /// invoked from different include chains. A reflection can be considered  
   /// complete once all relevant types in a system have been reflected - then
   /// the order doesn't matter anymore, as reflection will end up converging,
   /// resulting in the same data. Conflicts will be reported.                
   ///   @tparam T type to get data definition of                             
   ///   @return the type interface                                           
   template<class T, auto UNIQUE = []{}>
   DMeta MetaDataOf() {
      static_assert(not std::is_bounded_array_v<T>,
         "Reflecting a bounded array is forbidden to avoid bloat");
      static_assert(not CT::Volatile<T>,
         "Can't reflect volatile type, use Devq before reflection");
      static_assert(not CT::Reference<T>,
         "Can't reflect reference type, use Deref before reflection");

      if constexpr (::std::is_void_v<T>)
         return {};
      else {
         constexpr auto cppname = CppNameOf<T>();
         auto definition = PORI::Registry::GetMetaDataByCppName(cppname);

         if constexpr (StaticTypeSetInsert<PORI::Inner::ReflectionSet, Decay<T>, 0, UNIQUE>()) {
            // T might be already registered with some properties       
            // from another include chain. We have to merge the new POV 
            // if that's the case.                                      
            if (not definition)
               definition = PORI::Registry::RegisterData(cppname);
         }

         if constexpr (CT::Decayed<T> and CT::Complete<T>) {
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
}