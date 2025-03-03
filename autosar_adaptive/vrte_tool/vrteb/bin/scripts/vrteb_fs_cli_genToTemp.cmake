#####################################################################################################
##                                                                                                 ##
##                                                                                                 ##
##   ETAS GmbH                                                                                     ##
##                                                                                                 ##
##                                                                                                 ##
##   Author     : ETAS-VOS/XPC Development Team                                                    ##
##   Department : ETAS-VOS/XPC-TL                                                                  ##
##   Version    : 1.0.0                                                                            ##
##   Date       : 02.2023                                                                          ##
##                                                                                                 ##
##                                                                                                 ##
##                        Copyright (c) 2023 ETAS GmbH. All rights reserved.                       ##
## The reproduction, distribution and utilization of this document as well as the communication    ##
## of its contents to others without explicit authorization is prohibited. Offenders will be held  ##
## liable for the payment of damages. All rights reserved in the event of the grant of a patent,   ##
## utility model or design.                                                                        ##
#####################################################################################################


#############################################################################
# vrteb_rb_copy_gen_to_temp()                                               #
#---------------------------------------------------------------------------#
# This functions copies the generated proxy-/skeletons to a temp location   #
# if they have chnaged.                                                     #
#                                                                           #
#---------------------------------------------------------------------------#
# Mandatory parameters:                                                     #
# -copyHelperParamFile  : The path to options input file containing the     #
#                         proxy-/skeletons source and destination paths     #
#############################################################################
function(vrteb_rb_copy_gen_to_temp)
        
    # Read the param file
    file(READ ${copyHelperParamFile} contentParamFile)
    

    # Extract the parameters from the file content
    string(REGEX MATCH "skeletonPaths=([^\n]*)" temp "${contentParamFile}")
    set(skeletonPaths "${CMAKE_MATCH_1}")

    string(REGEX MATCH "proxyPaths=([^\n]*)" temp "${contentParamFile}")
    set(proxyPaths ${CMAKE_MATCH_1})
    
    string(REGEX MATCH "factoryPaths=([^\n]*)" temp "${contentParamFile}")
    set(factoryPaths ${CMAKE_MATCH_1})

    string(REGEX MATCH "skeletonPathCopies=([^\n]*)" temp "${contentParamFile}")
    set(skeletonPathCopies ${CMAKE_MATCH_1})

    string(REGEX MATCH "proxyPathCopies=([^\n]*)" temp "${contentParamFile}")
    set(proxyPathCopies ${CMAKE_MATCH_1})
    
    string(REGEX MATCH "factoryPathCopies=([^\n]*)" temp "${contentParamFile}")
    set(factoryPathCopies ${CMAKE_MATCH_1})

    list(LENGTH skeletonPaths count)
    math(EXPR count "${count}-1")
    foreach(i RANGE ${count})
        
        list(GET skeletonPaths ${i} skeletonPath)
        list(GET proxyPaths ${i} proxyPath)
        list(GET factoryPaths ${i} factoryPath)     
        list(GET skeletonPathCopies ${i} skeletonPathCopy)
        list(GET proxyPathCopies ${i} proxyPathCopy)
        list(GET factoryPathCopies ${i} factoryPathCopy)
    
        # Use configure file to copy onyl when changed
        configure_file(${skeletonPath} ${skeletonPathCopy} COPYONLY)
        configure_file(${proxyPath} ${proxyPathCopy} COPYONLY)
        configure_file(${factoryPath} ${factoryPathCopy} COPYONLY)
    
    endforeach()

endfunction(vrteb_rb_copy_gen_to_temp)


# Copy the proxy-/skeletons to their temp locations
vrteb_rb_copy_gen_to_temp()
