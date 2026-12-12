///                                                                           
/// Langulus::PORI                                                            
/// Copyright (c) 2026 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: MIT                                              
///                                                                           
#pragma once
#include <Langulus/Core.hpp>

#if defined(LANGULUS_EXPORT_ALL) or defined(LANGULUS_EXPORT_PORI)
   #define LANGULUS_API_PORI() LANGULUS_EXPORT()
#else
   #define LANGULUS_API_PORI() LANGULUS_IMPORT()
#endif

/// Make the rest of the code aware, that Langulus::PORI has been included    
#define LANGULUS_LIBRARY_PORI() 1

/// Toggle this to enable logging on reflection                               
#define LANGULUS_META_VERBOSITY_MASTER_SWITCH() 0
