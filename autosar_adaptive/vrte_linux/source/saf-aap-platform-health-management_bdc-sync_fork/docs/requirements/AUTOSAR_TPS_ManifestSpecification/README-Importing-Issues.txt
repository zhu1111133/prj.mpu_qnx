Issues during *.rst import:

1. "WARNING: Unknown target name: "rs_mani_00023"
   Analysis: RS requirements are currently not imported
   Solution - remove links with regex: `RS_(.*)`_   -> RS_($1)

2. "WARNING: undefined label: armetaclass_nonosmoduleinstantiation"
   Analysis: some chapter were removed, so anchors are not visible anymore
   Solution: remove links manually :-(

3. Tables have up to 8000 characters in one line
   Analysis: line breaks are missing, bad layouting logic
   Solution: fix it manually :-(

4. "WARNING: undefined label: application-design"
   Analysis: I added the chapter numbers manually because automatic numbering would lead to different numbers compared
             to autosar standard
   Solution: Fix all broken links with search and replace

5. all pictures were missing:
   Analysis: the pictures are spread through many folders, not only in TPS_ManifestSpecification subfolder
   Solution: I found the pictures here:
    \01_Sources\010_Elaboration\ZGEN_MetaModel_AR-97412\documentdrawings\ap\emf
    \01_Sources\TPS_ManifestSpecification_713\chapters\30_ApplicationDesign\95_figures\
    \01_Sources\TPS_ManifestSpecification_713\chapters\80_PlatformModuleDeployment\PHM\figures\
    \01_Sources\ZGEN_MetaModel\classdiagrams\ap\emf
    \01_Sources\ZGEN_MetaModel\documentdrawings\ap\png

6. PNG picture quality was really bad (low res)
   Analysis: the PDF includes high res versions, so I decided to use emf as source and convert them manually
   Solution: Conversion of emf to png is super simple with imagemagick - to convert all pictures of current folder:
       for /f %i in ('dir *.emf /b') do C:\toolbase\imagemagick\6.3.3.1\convert.exe %i %~dpni.png


Unsolved issues:

"WARNING:217: Inline strong start-string without end-string." -> there are no `` in the text, so it is totally unclear where this comes from 



