

.PHONY : funciones goto clean automata benchmark

#se definen como vairables para poderse usar en el benchmark
compilar-funciones 	= gcc opcion-funciones.c -o RemoveComments
compilar-goto 		= gcc opcion-goto.c 	 -o RemoveComments

funciones: opcion-funciones.c
	@$(compilar-funciones)

goto: opcion-goto.c
	@$(compilar-goto)

clean:
	@rm -f RemoveComments.exe resultado-funciones.c resultado-goto.c grafico.svg

# para usar variables y que persistan en bash se tiene que usar el comando
# bash -c '' y adentro de las comillas por cada comando va un ;
# y si se quiere usar un salto de linea se tiene que poner una \ 
benchmark:
	@$(compilar-funciones)
	@bash -c '											\
	start=$$(date +%s%3N); 								\
	./RemoveComments < test.c > resultado-funciones.c; 	\
	end=$$(date +%s%3N); 								\
	echo "tiempo funcion: $$((end - start)) ms" 		\
	'
	@$(compilar-goto)
	@bash -c '											\
	start=$$(date +%s%3N); 								\
	./RemoveComments < test.c > resultado-goto.c; 		\
	end=$$(date +%s%3N); 								\
	echo "tiempo goto: $$((end - start)) ms" 			\
	'


automata: 
	@dot -Tsvg automata.gv > grafico.svg