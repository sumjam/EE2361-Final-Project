#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Include project Makefile
ifeq "${IGNORE_LOCAL}" "TRUE"
# do not include local makefile. User is passing all local related variables already
else
include Makefile
# Include makefile containing local settings
ifeq "$(wildcard nbproject/Makefile-local-default.mk)" "nbproject/Makefile-local-default.mk"
include nbproject/Makefile-local-default.mk
endif
endif

# Environment
MKDIR=gnumkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/SJ_finalProject_v001.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/SJ_finalProject_v001.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
endif

ifeq ($(COMPARE_BUILD), true)
COMPARISON_BUILD=-mafrlcsj
else
COMPARISON_BUILD=
endif

# Object Directory
OBJECTDIR=build/${CND_CONF}/${IMAGE_TYPE}

# Distribution Directory
DISTDIR=dist/${CND_CONF}/${IMAGE_TYPE}

# Source Files Quoted if spaced
SOURCEFILES_QUOTED_IF_SPACED=finalProject_main_v001.c dac_communication_lib.c flash_storage_lib.c audio_lib.c audio_effects_lib.c control_lib.c ../../Downloads/samples.c ../../Downloads/audio_upload_lib.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/finalProject_main_v001.o ${OBJECTDIR}/dac_communication_lib.o ${OBJECTDIR}/flash_storage_lib.o ${OBJECTDIR}/audio_lib.o ${OBJECTDIR}/audio_effects_lib.o ${OBJECTDIR}/control_lib.o ${OBJECTDIR}/_ext/1199933227/samples.o ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o
POSSIBLE_DEPFILES=${OBJECTDIR}/finalProject_main_v001.o.d ${OBJECTDIR}/dac_communication_lib.o.d ${OBJECTDIR}/flash_storage_lib.o.d ${OBJECTDIR}/audio_lib.o.d ${OBJECTDIR}/audio_effects_lib.o.d ${OBJECTDIR}/control_lib.o.d ${OBJECTDIR}/_ext/1199933227/samples.o.d ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/finalProject_main_v001.o ${OBJECTDIR}/dac_communication_lib.o ${OBJECTDIR}/flash_storage_lib.o ${OBJECTDIR}/audio_lib.o ${OBJECTDIR}/audio_effects_lib.o ${OBJECTDIR}/control_lib.o ${OBJECTDIR}/_ext/1199933227/samples.o ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o

# Source Files
SOURCEFILES=finalProject_main_v001.c dac_communication_lib.c flash_storage_lib.c audio_lib.c audio_effects_lib.c control_lib.c ../../Downloads/samples.c ../../Downloads/audio_upload_lib.c



CFLAGS=
ASFLAGS=
LDLIBSOPTIONS=

############# Tool locations ##########################################
# If you copy a project from one host to another, the path where the  #
# compiler is installed may be different.                             #
# If you open this project with MPLAB X in the new host, this         #
# makefile will be regenerated and the paths will be corrected.       #
#######################################################################
# fixDeps replaces a bunch of sed/cat/printf statements that slow down the build
FIXDEPS=fixDeps

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/SJ_finalProject_v001.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=24FJ64GA002
MP_LINKER_FILE_OPTION=,--script=p24FJ64GA002.gld
# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/finalProject_main_v001.o: finalProject_main_v001.c  .generated_files/flags/default/6b223da613e7b94104e3bb5fddab42469dc07a32 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/finalProject_main_v001.o.d 
	@${RM} ${OBJECTDIR}/finalProject_main_v001.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  finalProject_main_v001.c  -o ${OBJECTDIR}/finalProject_main_v001.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/finalProject_main_v001.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/dac_communication_lib.o: dac_communication_lib.c  .generated_files/flags/default/e287495112e8223c6257fa5ea305eef507fea97c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/dac_communication_lib.o.d 
	@${RM} ${OBJECTDIR}/dac_communication_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  dac_communication_lib.c  -o ${OBJECTDIR}/dac_communication_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/dac_communication_lib.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/flash_storage_lib.o: flash_storage_lib.c  .generated_files/flags/default/8383621caf524cc1872d2495b9763164de8cd3b2 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/flash_storage_lib.o.d 
	@${RM} ${OBJECTDIR}/flash_storage_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  flash_storage_lib.c  -o ${OBJECTDIR}/flash_storage_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/flash_storage_lib.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/audio_lib.o: audio_lib.c  .generated_files/flags/default/9b2962e77798b7bef68648037f996bca67ea61ab .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/audio_lib.o.d 
	@${RM} ${OBJECTDIR}/audio_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  audio_lib.c  -o ${OBJECTDIR}/audio_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/audio_lib.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/audio_effects_lib.o: audio_effects_lib.c  .generated_files/flags/default/5ef3471b8959440ef31a498150e56c532f0c16e4 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/audio_effects_lib.o.d 
	@${RM} ${OBJECTDIR}/audio_effects_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  audio_effects_lib.c  -o ${OBJECTDIR}/audio_effects_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/audio_effects_lib.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/control_lib.o: control_lib.c  .generated_files/flags/default/9a372b68920888be6dea8a54882e54af4490ef13 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/control_lib.o.d 
	@${RM} ${OBJECTDIR}/control_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  control_lib.c  -o ${OBJECTDIR}/control_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/control_lib.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1199933227/samples.o: ../../Downloads/samples.c  .generated_files/flags/default/c76a66be0de5d4ea3c4024e2f5d9c6504999d8fa .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1199933227" 
	@${RM} ${OBJECTDIR}/_ext/1199933227/samples.o.d 
	@${RM} ${OBJECTDIR}/_ext/1199933227/samples.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../Downloads/samples.c  -o ${OBJECTDIR}/_ext/1199933227/samples.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1199933227/samples.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o: ../../Downloads/audio_upload_lib.c  .generated_files/flags/default/b50f925f2be848386153f48499cfd3d1477558d1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1199933227" 
	@${RM} ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o.d 
	@${RM} ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../Downloads/audio_upload_lib.c  -o ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o.d"      -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1    -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
else
${OBJECTDIR}/finalProject_main_v001.o: finalProject_main_v001.c  .generated_files/flags/default/d1cad310c6f9aaa9197e0ba2324a823a6093ae15 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/finalProject_main_v001.o.d 
	@${RM} ${OBJECTDIR}/finalProject_main_v001.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  finalProject_main_v001.c  -o ${OBJECTDIR}/finalProject_main_v001.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/finalProject_main_v001.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/dac_communication_lib.o: dac_communication_lib.c  .generated_files/flags/default/27c73084779d5f2ca479b805bcc1f865d59e380c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/dac_communication_lib.o.d 
	@${RM} ${OBJECTDIR}/dac_communication_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  dac_communication_lib.c  -o ${OBJECTDIR}/dac_communication_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/dac_communication_lib.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/flash_storage_lib.o: flash_storage_lib.c  .generated_files/flags/default/5599a71674d39e8abddade9dd0e7c122a042a09f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/flash_storage_lib.o.d 
	@${RM} ${OBJECTDIR}/flash_storage_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  flash_storage_lib.c  -o ${OBJECTDIR}/flash_storage_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/flash_storage_lib.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/audio_lib.o: audio_lib.c  .generated_files/flags/default/f60376fededca39a603ae2d4b475802c5261d260 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/audio_lib.o.d 
	@${RM} ${OBJECTDIR}/audio_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  audio_lib.c  -o ${OBJECTDIR}/audio_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/audio_lib.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/audio_effects_lib.o: audio_effects_lib.c  .generated_files/flags/default/a744ce16aa24cf4711f7b3bc8e48217368580e88 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/audio_effects_lib.o.d 
	@${RM} ${OBJECTDIR}/audio_effects_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  audio_effects_lib.c  -o ${OBJECTDIR}/audio_effects_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/audio_effects_lib.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/control_lib.o: control_lib.c  .generated_files/flags/default/7e50cb77b1840e8ecc8ec64a01222079d60ba3c9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/control_lib.o.d 
	@${RM} ${OBJECTDIR}/control_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  control_lib.c  -o ${OBJECTDIR}/control_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/control_lib.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1199933227/samples.o: ../../Downloads/samples.c  .generated_files/flags/default/2804f08a5b9dd1e4f35a3e4adc73e55d8159991f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1199933227" 
	@${RM} ${OBJECTDIR}/_ext/1199933227/samples.o.d 
	@${RM} ${OBJECTDIR}/_ext/1199933227/samples.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../Downloads/samples.c  -o ${OBJECTDIR}/_ext/1199933227/samples.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1199933227/samples.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o: ../../Downloads/audio_upload_lib.c  .generated_files/flags/default/f22a3611d5ce0a66f37a2e7ac5e4698af781a5b0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1199933227" 
	@${RM} ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o.d 
	@${RM} ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ../../Downloads/audio_upload_lib.c  -o ${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/_ext/1199933227/audio_upload_lib.o.d"        -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -O0 -msmart-io=1 -Wall -msfr-warn=off    -mdfp="${DFP_DIR}/xc16"
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assemble
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assemblePreproc
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${DISTDIR}/SJ_finalProject_v001.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/SJ_finalProject_v001.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -D__DEBUG=__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)      -Wl,,,--defsym=__MPLAB_BUILD=1,--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D__DEBUG=__DEBUG,--defsym=__MPLAB_DEBUGGER_SIMULATOR=1,$(MP_LINKER_FILE_OPTION),--stack=16,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  -mdfp="${DFP_DIR}/xc16" 
	
else
${DISTDIR}/SJ_finalProject_v001.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/SJ_finalProject_v001.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -Wl,,,--defsym=__MPLAB_BUILD=1,$(MP_LINKER_FILE_OPTION),--stack=16,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  -mdfp="${DFP_DIR}/xc16" 
	${MP_CC_DIR}\\xc16-bin2hex ${DISTDIR}/SJ_finalProject_v001.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} -a  -omf=elf   -mdfp="${DFP_DIR}/xc16" 
	
endif


# Subprojects
.build-subprojects:


# Subprojects
.clean-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${OBJECTDIR}
	${RM} -r ${DISTDIR}

# Enable dependency checking
.dep.inc: .depcheck-impl

DEPFILES=$(wildcard ${POSSIBLE_DEPFILES})
ifneq (${DEPFILES},)
include ${DEPFILES}
endif
