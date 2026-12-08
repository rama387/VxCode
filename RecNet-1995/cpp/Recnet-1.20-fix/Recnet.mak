# Microsoft Developer Studio Generated NMAKE File, Format Version 4.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

!IF "$(CFG)" == ""
CFG=Recnet - Win32 Debug
!MESSAGE No configuration specified.  Defaulting to Recnet - Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "Recnet - Win32 Release" && "$(CFG)" != "Recnet - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE on this makefile
!MESSAGE by defining the macro CFG on the command line.  For example:
!MESSAGE 
!MESSAGE NMAKE /f "Recnet.mak" CFG="Recnet - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Recnet - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "Recnet - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 
################################################################################
# Begin Project
# PROP Target_Last_Scanned "Recnet - Win32 Debug"
CPP=cl.exe
RSC=rc.exe
MTL=mktyplib.exe

!IF  "$(CFG)" == "Recnet - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
OUTDIR=.\Release
INTDIR=.\Release

ALL : "$(OUTDIR)\Recnet.exe" "$(OUTDIR)\Recnet.bsc"

CLEAN : 
	-@erase ".\Release\Recnet.bsc"
	-@erase ".\Release\Rec_math.sbr"
	-@erase ".\Release\Rec_mtrx.sbr"
	-@erase ".\Release\Rec_sub.sbr"
	-@erase ".\Release\Rec_proc.sbr"
	-@erase ".\Release\Rec_draw.sbr"
	-@erase ".\Release\Rec_main.sbr"
	-@erase ".\Release\Rec_bkpx.sbr"
	-@erase ".\Release\Rec_arbm.sbr"
	-@erase ".\Release\Recnet.exe"
	-@erase ".\Release\Rec_bkpx.obj"
	-@erase ".\Release\Rec_arbm.obj"
	-@erase ".\Release\Rec_math.obj"
	-@erase ".\Release\Rec_mtrx.obj"
	-@erase ".\Release\Rec_sub.obj"
	-@erase ".\Release\Rec_proc.obj"
	-@erase ".\Release\Rec_draw.obj"
	-@erase ".\Release\Rec_main.obj"
	-@erase ".\Release\Recnet.res"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /G3 /W3 /Ot /Og /Op /Ob2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /G3 /W3 /Ot /Og /Op /Ob2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /FR /YX /c
CPP_PROJ=/nologo /G3 /ML /W3 /Ot /Og /Op /Ob2 /D "WIN32" /D "NDEBUG" /D\
 "_WINDOWS" /FR"$(INTDIR)/" /Fp"$(INTDIR)/Recnet.pch" /YX /Fo"$(INTDIR)/" /c 
CPP_OBJS=.\Release/
CPP_SBRS=.\Release/
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /win32
MTL_PROJ=/nologo /D "NDEBUG" /win32 
# ADD BASE RSC /l 0x410 /d "NDEBUG"
# ADD RSC /l 0x410 /d "NDEBUG"
RSC_PROJ=/l 0x410 /fo"$(INTDIR)/Recnet.res" /d "NDEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/Recnet.bsc" 
BSC32_SBRS= \
	"$(INTDIR)/Rec_math.sbr" \
	"$(INTDIR)/Rec_mtrx.sbr" \
	"$(INTDIR)/Rec_sub.sbr" \
	"$(INTDIR)/Rec_proc.sbr" \
	"$(INTDIR)/Rec_draw.sbr" \
	"$(INTDIR)/Rec_main.sbr" \
	"$(INTDIR)/Rec_bkpx.sbr" \
	"$(INTDIR)/Rec_arbm.sbr"

"$(OUTDIR)\Recnet.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
# ADD BASE LINK32 oldnames.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo /stack:0x4000 /subsystem:windows /machine:IX86
# ADD LINK32 oldnames.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo /stack:0x4000 /subsystem:windows /machine:IX86
LINK32_FLAGS=oldnames.lib kernel32.lib user32.lib gdi32.lib winspool.lib\
 comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo\
 /stack:0x4000 /subsystem:windows /incremental:no /pdb:"$(OUTDIR)/Recnet.pdb"\
 /machine:IX86 /def:".\Recnet.def" /out:"$(OUTDIR)/Recnet.exe" 
DEF_FILE= \
	".\Recnet.def"
LINK32_OBJS= \
	"$(INTDIR)/Rec_bkpx.obj" \
	"$(INTDIR)/Rec_arbm.obj" \
	"$(INTDIR)/Rec_math.obj" \
	"$(INTDIR)/Rec_mtrx.obj" \
	"$(INTDIR)/Rec_sub.obj" \
	"$(INTDIR)/Rec_proc.obj" \
	"$(INTDIR)/Rec_draw.obj" \
	"$(INTDIR)/Rec_main.obj" \
	"$(INTDIR)/Recnet.res"

"$(OUTDIR)\Recnet.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Recnet - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
OUTDIR=.\Debug
INTDIR=.\Debug

ALL : "$(OUTDIR)\Recnet.exe" "$(OUTDIR)\Recnet.bsc"

CLEAN : 
	-@erase ".\Debug\vc40.pdb"
	-@erase ".\Debug\vc40.idb"
	-@erase ".\Debug\Recnet.bsc"
	-@erase ".\Debug\Rec_proc.sbr"
	-@erase ".\Debug\Rec_draw.sbr"
	-@erase ".\Debug\Rec_main.sbr"
	-@erase ".\Debug\Rec_bkpx.sbr"
	-@erase ".\Debug\Rec_arbm.sbr"
	-@erase ".\Debug\Rec_sub.sbr"
	-@erase ".\Debug\Rec_math.sbr"
	-@erase ".\Debug\Rec_mtrx.sbr"
	-@erase ".\Debug\Recnet.exe"
	-@erase ".\Debug\Rec_mtrx.obj"
	-@erase ".\Debug\Rec_proc.obj"
	-@erase ".\Debug\Rec_draw.obj"
	-@erase ".\Debug\Rec_main.obj"
	-@erase ".\Debug\Rec_bkpx.obj"
	-@erase ".\Debug\Rec_arbm.obj"
	-@erase ".\Debug\Rec_sub.obj"
	-@erase ".\Debug\Rec_math.obj"
	-@erase ".\Debug\Recnet.res"
	-@erase ".\Debug\Recnet.ilk"
	-@erase ".\Debug\Recnet.pdb"
	-@erase ".\Debug\Recnet.map"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W4 /Gm /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /Fr /YX /c
# ADD CPP /W4 /Gm /Gi /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /Fr /YX /c
# SUBTRACT CPP /nologo
CPP_PROJ=/MLd /W4 /Gm /Gi /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /Fr"$(INTDIR)/" /Fp"$(INTDIR)/Recnet.pch" /YX /Fo"$(INTDIR)/" /Fd"$(INTDIR)/"\
 /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.\Debug/
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /win32
MTL_PROJ=/nologo /D "_DEBUG" /win32 
# ADD BASE RSC /l 0x410 /d "_DEBUG"
# ADD RSC /l 0x410 /d "_DEBUG"
RSC_PROJ=/l 0x410 /fo"$(INTDIR)/Recnet.res" /d "_DEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/Recnet.bsc" 
BSC32_SBRS= \
	"$(INTDIR)/Rec_proc.sbr" \
	"$(INTDIR)/Rec_draw.sbr" \
	"$(INTDIR)/Rec_main.sbr" \
	"$(INTDIR)/Rec_bkpx.sbr" \
	"$(INTDIR)/Rec_arbm.sbr" \
	"$(INTDIR)/Rec_sub.sbr" \
	"$(INTDIR)/Rec_math.sbr" \
	"$(INTDIR)/Rec_mtrx.sbr"

"$(OUTDIR)\Recnet.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
# ADD BASE LINK32 oldnames.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo /stack:0x4000 /subsystem:windows /map /debug /machine:IX86
# ADD LINK32 oldnames.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo /stack:0x4000 /subsystem:windows /map /debug /machine:IX86
# SUBTRACT LINK32 /profile /nodefaultlib
LINK32_FLAGS=oldnames.lib kernel32.lib user32.lib gdi32.lib winspool.lib\
 comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo\
 /stack:0x4000 /subsystem:windows /incremental:yes /pdb:"$(OUTDIR)/Recnet.pdb"\
 /map:"$(INTDIR)/Recnet.map" /debug /machine:IX86 /def:".\Recnet.def"\
 /out:"$(OUTDIR)/Recnet.exe" 
DEF_FILE= \
	".\Recnet.def"
LINK32_OBJS= \
	"$(INTDIR)/Rec_mtrx.obj" \
	"$(INTDIR)/Rec_proc.obj" \
	"$(INTDIR)/Rec_draw.obj" \
	"$(INTDIR)/Rec_main.obj" \
	"$(INTDIR)/Rec_bkpx.obj" \
	"$(INTDIR)/Rec_arbm.obj" \
	"$(INTDIR)/Rec_sub.obj" \
	"$(INTDIR)/Rec_math.obj" \
	"$(INTDIR)/Recnet.res"

"$(OUTDIR)\Recnet.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 

.c{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.c{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Target

# Name "Recnet - Win32 Release"
# Name "Recnet - Win32 Debug"

!IF  "$(CFG)" == "Recnet - Win32 Release"

!ELSEIF  "$(CFG)" == "Recnet - Win32 Debug"

!ENDIF 

################################################################################
# Begin Source File

SOURCE=.\Rec_arbm.cpp

!IF  "$(CFG)" == "Recnet - Win32 Release"

DEP_CPP_REC_A=\
	".\Rec_defs.h"\
	".\Rec_math.h"\
	

"$(INTDIR)\Rec_arbm.obj" : $(SOURCE) $(DEP_CPP_REC_A) "$(INTDIR)"

"$(INTDIR)\Rec_arbm.sbr" : $(SOURCE) $(DEP_CPP_REC_A) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Recnet - Win32 Debug"

DEP_CPP_REC_A=\
	".\Rec_defs.h"\
	".\Rec_math.h"\
	
NODEP_CPP_REC_A=\
	".\CreateBitmapIndirect"\
	".\HDC"\
	

"$(INTDIR)\Rec_arbm.obj" : $(SOURCE) $(DEP_CPP_REC_A) "$(INTDIR)"

"$(INTDIR)\Rec_arbm.sbr" : $(SOURCE) $(DEP_CPP_REC_A) "$(INTDIR)"


!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Rec_draw.cpp
DEP_CPP_REC_D=\
	".\Rec_defs.h"\
	".\rec_arbm.h"\
	".\Rec_math.h"\
	".\rec_mtrx.h"\
	

"$(INTDIR)\Rec_draw.obj" : $(SOURCE) $(DEP_CPP_REC_D) "$(INTDIR)"

"$(INTDIR)\Rec_draw.sbr" : $(SOURCE) $(DEP_CPP_REC_D) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Rec_main.cpp

!IF  "$(CFG)" == "Recnet - Win32 Release"

DEP_CPP_REC_M=\
	".\Rec_defs.h"\
	".\Rec_proc.h"\
	".\rec_arbm.h"\
	".\Rec_math.h"\
	".\Rec_sub.h"\
	".\Rec_bkpx.h"\
	".\Rec_draw.h"\
	

"$(INTDIR)\Rec_main.obj" : $(SOURCE) $(DEP_CPP_REC_M) "$(INTDIR)"

"$(INTDIR)\Rec_main.sbr" : $(SOURCE) $(DEP_CPP_REC_M) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Recnet - Win32 Debug"

DEP_CPP_REC_M=\
	".\Rec_defs.h"\
	".\Rec_proc.h"\
	".\rec_arbm.h"\
	".\Rec_math.h"\
	".\Rec_sub.h"\
	".\Rec_bkpx.h"\
	".\Rec_draw.h"\
	
NODEP_CPP_REC_M=\
	".\FARPROC"\
	

"$(INTDIR)\Rec_main.obj" : $(SOURCE) $(DEP_CPP_REC_M) "$(INTDIR)"

"$(INTDIR)\Rec_main.sbr" : $(SOURCE) $(DEP_CPP_REC_M) "$(INTDIR)"


!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Rec_math.cpp
DEP_CPP_REC_MA=\
	".\Rec_defs.h"\
	".\Rec_sub.h"\
	".\rec_mtrx.h"\
	".\rec_arbm.h"\
	

"$(INTDIR)\Rec_math.obj" : $(SOURCE) $(DEP_CPP_REC_MA) "$(INTDIR)"

"$(INTDIR)\Rec_math.sbr" : $(SOURCE) $(DEP_CPP_REC_MA) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Rec_mtrx.cpp
DEP_CPP_REC_MT=\
	".\Rec_defs.h"\
	

"$(INTDIR)\Rec_mtrx.obj" : $(SOURCE) $(DEP_CPP_REC_MT) "$(INTDIR)"

"$(INTDIR)\Rec_mtrx.sbr" : $(SOURCE) $(DEP_CPP_REC_MT) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Rec_proc.cpp
DEP_CPP_REC_P=\
	".\Rec_defs.h"\
	".\rec_arbm.h"\
	".\Rec_math.h"\
	".\Rec_sub.h"\
	

"$(INTDIR)\Rec_proc.obj" : $(SOURCE) $(DEP_CPP_REC_P) "$(INTDIR)"

"$(INTDIR)\Rec_proc.sbr" : $(SOURCE) $(DEP_CPP_REC_P) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Rec_sub.cpp
DEP_CPP_REC_S=\
	".\Rec_defs.h"\
	".\rec_olds.h"\
	".\rec_arbm.h"\
	".\Rec_math.h"\
	".\rec_mtrx.h"\
	".\Rec_draw.h"\
	

"$(INTDIR)\Rec_sub.obj" : $(SOURCE) $(DEP_CPP_REC_S) "$(INTDIR)"

"$(INTDIR)\Rec_sub.sbr" : $(SOURCE) $(DEP_CPP_REC_S) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Recnet.rc
DEP_RSC_RECNE=\
	".\Recnet.ico"\
	".\Array.ico"\
	".\Bitmap.ico"\
	".\Catchbox.ico"\
	".\Calculus.ico"\
	".\Reckon.ico"\
	".\Recalib.ico"\
	".\Statcalc.bmp"\
	

"$(INTDIR)\Recnet.res" : $(SOURCE) $(DEP_RSC_RECNE) "$(INTDIR)"
   $(RSC) $(RSC_PROJ) $(SOURCE)


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Rec_bkpx.cpp

!IF  "$(CFG)" == "Recnet - Win32 Release"

DEP_CPP_REC_B=\
	".\Rec_defs.h"\
	".\rec_mtrx.h"\
	".\Rec_sub.h"\
	".\Rec_draw.h"\
	".\Rec_bkpx.hpp"\
	

"$(INTDIR)\Rec_bkpx.obj" : $(SOURCE) $(DEP_CPP_REC_B) "$(INTDIR)"

"$(INTDIR)\Rec_bkpx.sbr" : $(SOURCE) $(DEP_CPP_REC_B) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Recnet - Win32 Debug"

DEP_CPP_REC_B=\
	".\Rec_defs.h"\
	".\rec_mtrx.h"\
	".\Rec_sub.h"\
	".\Rec_draw.h"\
	".\Rec_bkpx.hpp"\
	
NODEP_CPP_REC_B=\
	".\SetWaitCur"\
	".\SetClassWord"\
	

"$(INTDIR)\Rec_bkpx.obj" : $(SOURCE) $(DEP_CPP_REC_B) "$(INTDIR)"

"$(INTDIR)\Rec_bkpx.sbr" : $(SOURCE) $(DEP_CPP_REC_B) "$(INTDIR)"


!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Recnet.def

!IF  "$(CFG)" == "Recnet - Win32 Release"

!ELSEIF  "$(CFG)" == "Recnet - Win32 Debug"

!ENDIF 

# End Source File
# End Target
# End Project
################################################################################
