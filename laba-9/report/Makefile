SHELL = /bin/bash
filename=report

pdf:
	pdflatex ${filename}.tex
	make clean

clean:
ifeq ($(OS),Windows_NT)
	-del /Q /F $(filename).ps $(filename).log $(filename).aux $(filename).out $(filename).dvi $(filename).bbl $(filename).blg 2>nul
else
	rm -f $(filename).{ps,log,aux,out,dvi,bbl,blg}
endif