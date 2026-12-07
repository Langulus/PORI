add_langulus_test(LangulusPORITest
   SOURCES     TestConverters.cpp
               TestMetaOf.cpp
               TestRTTI.cpp
               TestRTTIIntent.cpp
               TestRTTIConcepts.cpp
               TestSimilarity.cpp
               TestTag.cpp
               $<$<BOOL:${LANGULUS_OPTION_MANAGED_REFLECTION}>:TestRTTI.cpp>
   LIBRARIES   LangulusPORI
)