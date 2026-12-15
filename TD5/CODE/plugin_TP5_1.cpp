#include <gcc-plugin.h>
#include <plugin-version.h>
#include <tree.h>
#include <basic-block.h>
#include <gimple.h>
#include <tree-pass.h>
#include <context.h>
#include <function.h>
#include <gimple-iterator.h>


/* Global variable required for plugin to execute */
int plugin_is_GPL_compatible;


/* Global object (const) to represent my pass */
const pass_data my_pass_data =
{
	GIMPLE_PASS, /* type */
	"NEW_PASS", /* name */
	OPTGROUP_NONE, /* optinfo_flags */
	TV_OPTIMIZE, /* tv_id */
	0, /* properties_required */
	0, /* properties_provided */
	0, /* properties_destroyed */
	0, /* todo_flags_start */
	0, /* todo_flags_finish */
};                                                                                                                                     




/* Enum to represent the collective operations */
enum mpi_collective_code {
#define DEFMPICOLLECTIVES( CODE, NAME ) CODE,
#include "MPI_collectives.def"
        LAST_AND_UNUSED_MPI_COLLECTIVE_CODE
#undef DEFMPICOLLECTIVES
} ;

/* Name of each MPI collective operations */
#define DEFMPICOLLECTIVES( CODE, NAME ) NAME,
const char *const mpi_collective_name[] = {
#include "MPI_collectives.def"
} ;
#undef DEFMPICOLLECTIVES

void td_isol_print(int td)
{
	printf("\n\n\n");
	printf("/****************************************************************************************************/\n");
	printf("/****************************************************************************************************/\n");
	printf("/*************************                       TD%d                        *************************/\n", td);
	printf("/****************************************************************************************************/\n");
	printf("/****************************************************************************************************/\n");
	printf("\n\n\n");
}


void function_isol_print(function *fun)
{
	printf("\n\n\n");
	printf("/************************************************************************************************************************/\n");
	printf("/************************************************************************************************************************/\n");
	printf("/***********************************            %s               ***********************************/\n", function_name(fun) );
	printf("/************************************************************************************************************************/\n");
	printf("/************************************************************************************************************************/\n");
	printf("\n\n\n");

 
}


/****************************************************************************************************/
/****************************************************************************************************/
/*************************                       TD2                        *************************/ 
/****************************************************************************************************/
/****************************************************************************************************/




/******************************/
/**** TD2 - QUESTION 3 & 4 ****/
/******************************/

const char * td2_q3_q4_print_func_name(function * fun)
{
	//            const char * fname = fndecl_name(fun->decl);
	const char * fname = function_name(fun);
	//            const char * fname = current_function_name();
	printf("\t ... in function %s\n", fname);

	return fname;
}

/******************************/
/** TD2 - FIN QUESTION 3 & 4 **/
/******************************/


/******************************/
/****   TD2 - QUESTION 8   ****/
/******************************/

void td2_q8_print_called_functions( basic_block bb )
{
	gimple_stmt_iterator gsi;

	/* Iterate on gimple statements in the current basic block */
	for (gsi = gsi_start_bb (bb); !gsi_end_p (gsi); gsi_next (&gsi))
	{
		/* Get the current statement */
		gimple *stmt = gsi_stmt (gsi);

		if (is_gimple_call (stmt))
		{
			tree t ;
			const char * callee_name ;

			t = gimple_call_fndecl( stmt ) ;
			callee_name = IDENTIFIER_POINTER(DECL_NAME(t)) ;


			printf("          |||++|||      - gimple statement is a function call: function called is \" %s \" \n", callee_name);


		}
	}
}
/******************************/
/**   TD2 - FIN QUESTION 8   **/
/******************************/




/******************************/
/**** TD2 - QUESTION 5 & 6 ****/
/******************************/

void td2_q5_q6_print_blocks(function * fun)
{
	basic_block bb;
	gimple_stmt_iterator gsi;
	gimple *stmt;

	FOR_EACH_BB_FN(bb,fun)
	{
		gsi = gsi_start_bb(bb);
		stmt = gsi_stmt(gsi);
		printf("          |||++||| BLOCK INDEX %d : LINE %d\n", bb->index, gimple_lineno(stmt));

		td2_q8_print_called_functions(bb);

	}
}

/******************************/
/** TD2 - FIN QUESTION 5 & 6 **/
/******************************/





/****************************************************************************************************/
/****************************************************************************************************/
/*************************                     FIN TD2                      *************************/ 
/****************************************************************************************************/
/****************************************************************************************************/



/****************************************************************************************************/
/****************************************************************************************************/
/*************************                       TD3                        *************************/ 
/****************************************************************************************************/
/****************************************************************************************************/




/******************************/
/**** TD3 - QUESTION 1 à 3 ****/
/******************************/

enum mpi_collective_code td3_q1_q2_q3_is_mpi_call( gimple * stmt, int bb_index)
{
	enum mpi_collective_code returned_code ;

	returned_code = LAST_AND_UNUSED_MPI_COLLECTIVE_CODE ;

	if (is_gimple_call (stmt))
	{
		tree t ;
		const char * callee_name ;
		int i ;
		bool found = false ;

		t = gimple_call_fndecl( stmt ) ;
		callee_name = IDENTIFIER_POINTER(DECL_NAME(t)) ;

		i = 0 ;
		while ( !found && i < LAST_AND_UNUSED_MPI_COLLECTIVE_CODE )
		{
			if ( strncmp( callee_name, mpi_collective_name[i], strlen(
							mpi_collective_name[i] ) ) == 0 )
			{
				found = true ;
				returned_code = (enum mpi_collective_code) i ;
			}
			i++ ;
		} 

	}


	if ( returned_code != LAST_AND_UNUSED_MPI_COLLECTIVE_CODE )
	{
		printf( "    -->   |||++||| BB %d [MPI CALL] Found call to %s\n", bb_index, mpi_collective_name[returned_code] ) ;
	}

	return returned_code ;


}

/******************************/
/** TD3 - FIN QUESTION 1 à 3 **/
/******************************/





/******************************/
/****   TD3 - QUESTION 5   ****/
/******************************/

void clean_aux_field( function * fun, long val )
{
	basic_block bb; 

	/* Traverse all BBs to clean 'aux' field */
	FOR_ALL_BB_FN (bb, fun)
	{
		bb->aux = (void *)val ;
	}

}
/******************************/
/**   TD3 - FIN QUESTION 5   **/
/******************************/



void td3_q1_q2_q3_q4_read_and_mark_mpi(function *fun)
{
	basic_block bb;
	gimple_stmt_iterator gsi;
	gimple *stmt;

	FOR_EACH_BB_FN(bb,fun)
	{

		/* Iterate on gimple statements in the current basic block */
		for (gsi = gsi_start_bb (bb); !gsi_end_p (gsi); gsi_next (&gsi))
		{
			
			/******************************/
			/**   TD3 - QUESTION 1 à 4   **/
			/******************************/
			stmt = gsi_stmt(gsi);

			enum mpi_collective_code c;
			c = td3_q1_q2_q3_is_mpi_call(stmt, bb->index);
			if(bb->aux == (void *) LAST_AND_UNUSED_MPI_COLLECTIVE_CODE)
			{
				bb->aux = (void *) c ;
			}

			/******************************/
			/** TD3 - FIN QUESTION 1 à 4 **/
			/******************************/

		}	
	}

}


/******************************/
/****   TD3 - QUESTION 7   ****/
/******************************/

int td3_q7_get_nb_mpi_calls_in_bb( basic_block bb )
{
		gimple_stmt_iterator gsi;
		int nb_mpi_coll = 0 ;

		for (gsi = gsi_start_bb (bb); !gsi_end_p (gsi); gsi_next (&gsi))
		{
			gimple *stmt = gsi_stmt (gsi); 

			enum mpi_collective_code c ;
			c = td3_q1_q2_q3_is_mpi_call( stmt, bb->index ) ;

			if ( c != LAST_AND_UNUSED_MPI_COLLECTIVE_CODE )
			{
				nb_mpi_coll++ ;
			}
		}

		printf( " == BB %d == contains %d MPI collective(s)\n", 
				bb->index, nb_mpi_coll ) ;

		return nb_mpi_coll ;
}

bool td3_q7_check_multiple_mpi_calls_per_bb(function *fun)
{
	basic_block bb;
	bool is_multiple_mpi_coll = false;
	int nb_mpi_coll_in_bb = 0;
	FOR_EACH_BB_FN (bb, fun)
	{
		nb_mpi_coll_in_bb = td3_q7_get_nb_mpi_calls_in_bb(bb);	
		if(nb_mpi_coll_in_bb > 1){
			is_multiple_mpi_coll = true;
		}
	}

	return is_multiple_mpi_coll;
}

/******************************/
/**   TD3 - FIN QUESTION 7   **/
/******************************/


/******************************/
/****   TD3 - QUESTION 8   ****/
/******************************/

void td3_q8_split_multiple_mpi_calls( function * fun )
{
	basic_block bb; 

	FOR_EACH_BB_FN (bb, fun)
	{
		int n = td3_q7_get_nb_mpi_calls_in_bb( bb ) ;

		if ( n > 1 ) 
		{
			gimple_stmt_iterator gsi;

			printf( "[SPLIT] Need to split BB %d (%d collectives)\n",
					bb->index, n ) ;
			for (gsi = gsi_start_bb (bb); !gsi_end_p (gsi); gsi_next (&gsi))
			{
				gimple *stmt = gsi_stmt (gsi); 
				enum mpi_collective_code c ;

				c = td3_q1_q2_q3_is_mpi_call( stmt, bb->index ) ;

				if ( c != LAST_AND_UNUSED_MPI_COLLECTIVE_CODE )
				{
					split_block( bb, stmt ) ;
				}

			}
		}
	}
}

/******************************/
/**   TD3 - FIN QUESTION 8   **/
/******************************/



/****************************************************************************************************/
/****************************************************************************************************/
/*************************                     FIN TD3                      *************************/ 
/****************************************************************************************************/
/****************************************************************************************************/



/****************************************************************************************************/
/****************************************************************************************************/
/*************************                       TD4                        *************************/ 
/****************************************************************************************************/
/****************************************************************************************************/




/******************************/
/****   TD4 - QUESTION 5   ****/
/******************************/


void td4_q5_q6_print_dominators(function * fun)
{
	printf("DOMINATORS:\n");

	basic_block bb;
	FOR_ALL_BB_FN(bb, fun)
	{
		vec<basic_block> dominators;
//		dominators = get_dominated_by(CDI_DOMINATORS, bb);
		dominators = get_all_dominated_blocks(CDI_DOMINATORS, bb);

		printf("Basic block BB %d dominates :", bb->index);

		int i;
		int size = dominators.length();

		for (i = 0; i<size; i++)
		{
/******************************/
/****   TD4 - QUESTION 6   ****/
/******************************/
			if(dominators[i]->index != bb->index)
			{

				printf(" { BB %d }", dominators[i]->index);
			}
/******************************/
/**   TD4 - FIN QUESTION 6   **/
/******************************/


		}
		printf("\n");
	}
}

/******************************/
/**   TD4 - FIN QUESTION 5   **/
/******************************/


/******************************/
/****   TD4 - QUESTION 7   ****/
/******************************/


void td4_q7_print_postdominators(function * fun)
{
	printf("POST-DOMINATORS:\n");

	basic_block bb;
	FOR_ALL_BB_FN(bb, fun)
	{
		vec<basic_block> postdoms;
		postdoms = get_all_dominated_blocks(CDI_POST_DOMINATORS, bb);

		printf("Basic block BB %d dominates :", bb->index);

		int i;
		int size = postdoms.length();

		for (i = 0; i<size; i++)
		{
			if(postdoms[i]->index != bb->index)
			{

				printf(" { BB %d }", postdoms[i]->index);
			}

		}
		printf("\n");
	}
}

/******************************/
/**   TD4 - FIN QUESTION 7   **/
/******************************/



/****************************************************************************************************/
/****************************************************************************************************/
/*************************                     FIN TD4                      *************************/
/****************************************************************************************************/
/****************************************************************************************************/


/****************************************************************************************************/
/****************************************************************************************************/
/*************************                       TD5                        *************************/
/****************************************************************************************************/
/****************************************************************************************************/


/****************************************************************************************************/
/****************************************************************************************************/
/*************************                     FIN TD5                      *************************/
/****************************************************************************************************/
/****************************************************************************************************/




/****************************************************************************************************/
/****************************************************************************************************/
/*************************                PLUGIN GRAPHVIZ                   *************************/
/****************************************************************************************************/
/****************************************************************************************************/




/* Build a filename (as a string) based on function name */
static char * cfgviz_generate_filename( function * fun, const char * suffix )
{
	char * target_filename ;

	target_filename = (char *)xmalloc( 1024 * sizeof( char ) ) ;

	snprintf( target_filename, 1024, "%s_%s_%d_%s.dot",
			current_function_name(),
			LOCATION_FILE( fun->function_start_locus ),
			LOCATION_LINE( fun->function_start_locus ),
			suffix ) ;

	return target_filename ;
}

/* Dump the graphviz representation of function 'fun' in file 'out' */
static void cfgviz_internal_dump( function * fun, FILE * out, int td )
{
	basic_block bb;

	// Print the header line and open the main graph
	fprintf(out, "Digraph G{\n");



	/******************************/
	/****   TD2 - QUESTION 7   ****/
	/******************************/



	FOR_ALL_BB_FN(bb,cfun)
	{

		//
		// Print the basic block BB, with the MPI call if necessary
		//

		/******************************/
		/****   TD3 - QUESTION 6   ****/
		/******************************/


		if(td == 3 && (long)bb->aux != LAST_AND_UNUSED_MPI_COLLECTIVE_CODE)
		{
			fprintf( out,
					"%d [label=\"BB %d", bb->index,	bb->index);

			gimple_stmt_iterator gsi;
			gimple * stmt;
			gsi = gsi_start_bb(bb);
			stmt = gsi_stmt(gsi);

			/* Iterate on gimple statements in the current basic block */
			for (gsi = gsi_start_bb (bb); !gsi_end_p (gsi); gsi_next (&gsi))
			{

				stmt = gsi_stmt(gsi);

				enum mpi_collective_code returned_code ;

				returned_code = LAST_AND_UNUSED_MPI_COLLECTIVE_CODE ;

				if (is_gimple_call (stmt))
				{
					tree t ;
					const char * callee_name ;
					int i ;
					bool found = false ;

					t = gimple_call_fndecl( stmt ) ;
					callee_name = IDENTIFIER_POINTER(DECL_NAME(t)) ;

					i = 0 ;
					while ( !found && i < LAST_AND_UNUSED_MPI_COLLECTIVE_CODE )
					{
						if ( strncmp( callee_name, mpi_collective_name[i], strlen(
										mpi_collective_name[i] ) ) == 0 )
						{
							found = true ;
							returned_code = (enum mpi_collective_code) i ;
						}
						i++ ;
					} 

				}


				if ( returned_code != LAST_AND_UNUSED_MPI_COLLECTIVE_CODE )
				{
					fprintf( out, " \\n %s", mpi_collective_name[returned_code] ) ;
				}
			}

			fprintf(out, "\" shape=ellipse]\n");

		}
		/******************************/
		/**** TD3 - FIN QUESTION 6 ****/
		/******************************/
		else
		{
			fprintf( out,
					"%d [label=\"BB %d\" shape=ellipse]\n",
					bb->index,
					bb->index
			       ) ;
		}

		//
		// Process output edges 
		//
		edge_iterator eit;
		edge e;

		FOR_EACH_EDGE( e, eit, bb->succs )
		{
			const char *label = "";
			if( e->flags == EDGE_TRUE_VALUE )
				label = "true";
			else if( e->flags == EDGE_FALSE_VALUE )
				label = "false";

			fprintf( out, "%d -> %d [color=red label=\"%s\"]\n",
					bb->index, e->dest->index, label ) ;

		}
	}
	/******************************/
	/**   TD2 - FIN QUESTION 7   **/
	/******************************/


	// Close the main graph
	fprintf(out, "}\n");
}

void 
cfgviz_dump( function * fun, const char * suffix, int td )
{
	char * target_filename ; 
	FILE * out ;

	target_filename = cfgviz_generate_filename( fun, suffix ) ;

	printf( "[GRAPHVIZ] Generating CFG of function %s in file <%s>\n",
			current_function_name(), target_filename ) ;

	out = fopen( target_filename, "w" ) ;

	cfgviz_internal_dump( fun, out, td ) ;

	fclose( out ) ;
	free( target_filename ) ;
}


/****************************************************************************************************/
/****************************************************************************************************/
/*************************            FIN  PLUGIN GRAPHVIZ                 *************************/ 
/****************************************************************************************************/
/****************************************************************************************************/



void td2_through_the_cfg(function * fun)
{
	td2_q3_q4_print_func_name(fun);
	td2_q5_q6_print_blocks(fun);
}


void td3_mpi_in_blocks(function * fun)
{
	bool do_splitting = false;
	
	td3_q1_q2_q3_q4_read_and_mark_mpi(fun);
	cfgviz_dump( fun, "1_mpi", /*TD*/3 ) ;
	do_splitting = td3_q7_check_multiple_mpi_calls_per_bb(fun);

/******************************/
/****   TD3 - QUESTION 8   ****/
/******************************/

	if(do_splitting)
	{
		td3_q8_split_multiple_mpi_calls(fun);
	}

	clean_aux_field(fun, LAST_AND_UNUSED_MPI_COLLECTIVE_CODE);
	td3_q1_q2_q3_q4_read_and_mark_mpi(fun);
	cfgviz_dump( fun, "2_split", /*TD*/3 ) ;	


/******************************/
/**   TD3 - FIN QUESTION 8   **/
/******************************/


	
}


void td4_dom_and_postdom(function * fun)
{
	/******************************/
	/**** TD4 - QUESTION 5 & 6 ****/
	/******************************/
	//calculate_dominance_info (CDI_DOMINATORS);	
	//td4_q5_q6_print_dominators(fun);
	/******************************/
	/** TD4 - FIN QUESTION 5 & 6 **/
	/******************************/


	/******************************/
	/****   TD4 - QUESTION 7   ****/
	/******************************/
	//calculate_dominance_info (CDI_POST_DOMINATORS);	
	//td4_q7_print_postdominators(fun);	
	/******************************/
	/**   TD4 - FIN QUESTION 7   **/
	/******************************/

}
/********************************************************************************************/
/**********************************   TD 5   ************************************/
/********************************************************************************************/

/*************************************/
/** TD5 - QUESTION 1 **/
/*************************************/
	void td5_1(function * fun, bitmap_head *frontiers)
	{
	timevar_push (TV_DOM_FRONTIERS);

	edge p;
	edge_iterator ei;
	basic_block b;
	FOR_EACH_BB_FN (b, fun)
		{
		if (EDGE_COUNT (b->succs) >= 2)
		{
		basic_block ipdom = get_immediate_dominator (CDI_POST_DOMINATORS, b);
		FOR_EACH_EDGE (p, ei, b->succs)
			{
			basic_block runner = p->dest;
			if (runner == EXIT_BLOCK_PTR_FOR_FN (fun))
			continue;

			while (runner != ipdom)
			{
			if (!bitmap_set_bit (&frontiers[runner->index], b->index))
				break;
			runner = get_immediate_dominator (CDI_POST_DOMINATORS, runner);
			}
			}
		}
		}

	timevar_pop (TV_DOM_FRONTIERS);
	}

void td5_1_print_postdominance_frontiers(function *fun, bitmap_head *frontiers)
{
	basic_block b;
	bitmap_iterator bi;
	unsigned int frontier_index;

	printf("POST-DOMINANCE FRONTIERS:\n");
	FOR_ALL_BB_FN (b, fun)
	{
		bool first = true;

		printf("  PDF(BB %d) = {", b->index);
		EXECUTE_IF_SET_IN_BITMAP (&frontiers[b->index], 0, frontier_index, bi)
		{
			printf("%sBB %u", first ? "" : ", ", frontier_index);
			first = false;
		}
		printf("}\n");
	}
}
/***********************************/
/** TD5 - FIN QUESTION 1 **/
/***********************************/

/*************************/
/* TD5 - QUESTION 2 */
/*************************/

void td5_2_print_bitmap(function *fun, bitmap_head *successors, const char *title)
{
	basic_block bb;
	bitmap_iterator bi;
	unsigned int succ_index;
	unsigned int entry_index = ENTRY_BLOCK_PTR_FOR_FN (fun)->index;
	unsigned int exit_index = EXIT_BLOCK_PTR_FOR_FN (fun)->index;

	printf("%s\n", title);
	printf("  ENTRY -> {");
	{
		bool first = true;
		EXECUTE_IF_SET_IN_BITMAP (&successors[entry_index], 0, succ_index, bi)
		{
			if (succ_index == entry_index)
				printf("%sENTRY", first ? "" : ", ");
			else if (succ_index == exit_index)
				printf("%sEXIT", first ? "" : ", ");
			else
				printf("%sBB %u", first ? "" : ", ", succ_index);
			first = false;
		}
		printf("}\n");
	}

	FOR_ALL_BB_FN (bb, fun)
	{
		bool first = true;

		printf("  BB %d -> {", bb->index);
		EXECUTE_IF_SET_IN_BITMAP (&successors[bb->index], 0, succ_index, bi)
		{
			if (succ_index == entry_index)
				printf("%sENTRY", first ? "" : ", ");
			else if (succ_index == exit_index)
				printf("%sEXIT", first ? "" : ", ");
			else
				printf("%sBB %u", first ? "" : ", ", succ_index);
			first = false;
		}
		printf("}\n");
	}
}

enum td5_2_visit_state
{
	TD5_2_UNVISITED,
	TD5_2_ACTIVE,
	TD5_2_DONE
};

void td5_2_dfs(function *fun, basic_block bb, bitmap_head *successors,
		      char *state)
{
	bitmap_head pending_successors;
	bitmap_iterator bi;
	unsigned int succ_index;

	state[bb->index] = TD5_2_ACTIVE;
	bitmap_initialize (&pending_successors, &bitmap_default_obstack);
	bitmap_copy (&pending_successors, &successors[bb->index]);
	EXECUTE_IF_SET_IN_BITMAP (&pending_successors, 0, succ_index, bi)
	{
		if (state[succ_index] == TD5_2_ACTIVE)
			bitmap_clear_bit (&successors[bb->index], succ_index);
		else if (state[succ_index] == TD5_2_UNVISITED)
			td5_2_dfs (fun, BASIC_BLOCK_FOR_FN (fun, succ_index),
				   successors, state);
	}
	bitmap_clear (&pending_successors);
	state[bb->index] = TD5_2_DONE;
}

void td5_2_print_bitmap(function *fun, bitmap_head *successors, const char *title)
{
	unsigned int block_count = last_basic_block_for_fn (fun); // c'est le nombre de blocs de base dans la fonction
	char *state = XCNEWVEC (char, block_count); // tableau pour suivre l'état de visite des blocs
	bitmap_head *successors = XNEWVEC (bitmap_head, block_count); // tableau de bitmaps pour les successeurs de chaque bloc
	unsigned int i;
	basic_block bb;
	edge p;
	edge_iterator ei;
	basic_block entry = ENTRY_BLOCK_PTR_FOR_FN (fun);

	// Chaque bitmap représente les arcs sortants d'un bloc vers ses destinations.
	for (i = 0; i < block_count; ++i)
		bitmap_initialize (&successors[i], &bitmap_default_obstack); // ce sont les bitmaps qui vont contenir les successeurs de chaque bloc

	FOR_EACH_EDGE (p, ei, entry->succs)
		bitmap_set_bit (&successors[entry->index], p->dest->index);

	FOR_ALL_BB_FN (bb, fun)
	{
		FOR_EACH_EDGE (p, ei, bb->succs)
			bitmap_set_bit (&successors[bb->index], p->dest->index); // on remplit les bitmaps avec les successeurs de chaque bloc
	}

	td5_2_print_bitmap (fun, successors, "Successeurs avant suppression des arcs de retour:");

	// Un arc vers un bloc terminé est conservé car il peut s'agir d'un arc de convergence
	td5_2_dfs (fun, entry, successors, state);
	FOR_ALL_BB_FN (bb, fun)
		if (state[bb->index] == TD5_2_UNVISITED)
			td5_2_dfs (fun, bb, successors, state);

	td5_2_print_bitmap (fun, successors, "Successeurs apres suppression des arcs de retour:");

	free (state);
	return successors;
}

/*************************/
/* TD5 - FIN QUESTION 2 */
/*************************/

/*************************/
/* TD5 - QUESTION 3 */
/*************************/

// on effectue un parcours en largeur
// rang (n) = max(rang(x)) pour x appartenant aux prédécesseurs de x et rang(n) = max(rang(x)) + 1 pour x appartenant aux prédécesseurs de x dans le cas où n contient un appel MPI.
// Le rang d'un bloc est le maximum des rangs de ses prédécesseurs dans CFG′,
// augmenté de 1 si le bloc contient un appel MPI collectif.
void td5_3(function *fun, bitmap_head *successors)
{
	unsigned int block_count = last_basic_block_for_fn (fun);
	unsigned int *ranks = XCNEWVEC (unsigned int, block_count);
	unsigned int *indegrees = XCNEWVEC (unsigned int, block_count);
	basic_block *nodes = XCNEWVEC (basic_block, block_count);
	basic_block *queue = XCNEWVEC (basic_block, block_count);
	unsigned int node_count = 0;
	unsigned int head = 0;
	unsigned int tail = 0;
	unsigned int i;
	basic_block bb;
	basic_block entry = ENTRY_BLOCK_PTR_FOR_FN (fun);
	basic_block exit = EXIT_BLOCK_PTR_FOR_FN (fun);
	bitmap_iterator bi;
	unsigned int succ_index;

	// Inclure les blocs spéciaux et tous les blocs réels, même ceux qui sont inatteignables depuis ENTRY.
	nodes[node_count++] = entry;
	FOR_ALL_BB_FN (bb, fun)
		nodes[node_count++] = bb;
	nodes[node_count++] = exit;

	// Calculer les degrés entrants dans CFG′ pour obtenir un ordre topologique.
	for (i = 0; i < node_count; ++i)
	{
		EXECUTE_IF_SET_IN_BITMAP (&successors[nodes[i]->index], 0, succ_index, bi)
		{
			++indegrees[succ_index];
		}
	}

	for (i = 0; i < node_count; ++i)
		if (indegrees[nodes[i]->index] == 0)
			queue[tail++] = nodes[i];

	// Dans cet ordre, tous les prédécesseurs ont déjà transmis leur rang au bloc courant.
	while (head < tail)
	{
		bb = queue[head++];
		if (bb != entry && bb != exit
		    && (long) bb->aux != LAST_AND_UNUSED_MPI_COLLECTIVE_CODE)
			++ranks[bb->index];

		EXECUTE_IF_SET_IN_BITMAP (&successors[bb->index], 0, succ_index, bi)
		{
			if (ranks[bb->index] > ranks[succ_index])
				ranks[succ_index] = ranks[bb->index];
			if (--indegrees[succ_index] == 0)
				queue[tail++] = BASIC_BLOCK_FOR_FN (fun, succ_index);
		}
	}

	// Afficher les rangs des blocs qui contiennent un appel MPI collectif.
	printf("Rangs des blocs contenant un appel MPI collectif dans CFG':\n");
	FOR_ALL_BB_FN (bb, fun)
	{
		if ((long) bb->aux != LAST_AND_UNUSED_MPI_COLLECTIVE_CODE)
			printf("BB %d: Rang %u\n", bb->index, ranks[bb->index]);
	}

	free(queue);
	free(nodes);
	free(indegrees);
	free(ranks);
}

/************************/
/** TD5 - FIN QUESTION 3 **/
/************************/

/**********************************************************************************/
/*****************************************   TD 5 - FIN   ************************************/
/******************************************************************************************* */


/* My new pass inheriting from regular gimple pass */
class my_pass : public gimple_opt_pass
{
	public:
		my_pass (gcc::context *ctxt)
			: gimple_opt_pass (my_pass_data, ctxt)
		{}

		/* opt_pass methods: */

		my_pass *clone ()
		{
			return new my_pass(g);
		}

		/* Gate function (shall we apply this pass?) */
		bool gate (function *fun)
		{
			function_isol_print(fun);
			printf("plugin: gate... \n");
			td2_q3_q4_print_func_name(fun);
			return true;
		}

		/* Execute function */
		unsigned int execute (function *fun)
		{
			printf("plugin: execute...\n");

			td_isol_print(/*TD*/2);

			/******************************/
			/**** TD2 - QUESTION 3 à 8 ****/
			/******************************/

			td2_through_the_cfg(fun);

			/******************************/
			/** TD2 - FIN QUESTION 3 à 8 **/
			/******************************/


			/******************************/
			/****   TD2 - QUESTION 7   ****/
			/******************************/

			cfgviz_dump( fun, "0_ini", /*TD*/2 ) ;

			/******************************/
			/**   TD2 - FIN QUESTION 7   **/
			/******************************/

			/******************************/
			/**********   TD3   ***********/
			/******************************/

			td_isol_print(/*TD*/3);

			/******************************/
			/****   TD3 - QUESTION 5   ****/
			/******************************/
			clean_aux_field(fun, LAST_AND_UNUSED_MPI_COLLECTIVE_CODE);
			/******************************/
			/**   TD3 - FIN QUESTION 5   **/
			/******************************/

			td3_mpi_in_blocks(fun);

			/******************************/
			/********** FIN TD3 ***********/
			/******************************/

			/******************************/
			/**********   TD4   ***********/
			/******************************/
	
			td_isol_print(/*TD*/4);
			//td4_dom_and_postdom(fun);

			/******************************/
			/********** FIN TD4 ***********/
			/******************************/

			/******************************/
			/**********   TD5   ***********/
			/******************************/
	
			/*********** Question 1*******/
			td_isol_print(/*TD*/5);
			// create a bitmap for each basic block to store the dominance frontier
			// voir dans la fonction df_md_local_compute
			basic_block bb;
			calculate_dominance_info (CDI_POST_DOMINATORS);
			bitmap_head *frontiers;
			frontiers = XNEWVEC (bitmap_head, last_basic_block_for_fn (fun));
			// initialize the bitmaps
			FOR_ALL_BB_FN (bb, fun)
			{
				bitmap_initialize (&frontiers[bb->index], &bitmap_default_obstack);
			}
			td5_1(fun, frontiers);
			// print the post-dominance frontiers
			td5_1_print_postdominance_frontiers(fun, frontiers);
			FOR_ALL_BB_FN (bb, fun)
				bitmap_clear (&frontiers[bb->index]);
			free (frontiers);
			/************* Fin question 1 *************/

			/************** Question 2 **************/
			bitmap_head *cfg_prime = td5_2(fun);
			/************* Fin question 2 *************/

			/*************** Question 3 ***************/
			td5_3(fun, cfg_prime);
			for (unsigned int i = 0; i < last_basic_block_for_fn (fun); ++i)
				bitmap_clear (&cfg_prime[i]);
			free (cfg_prime);
			/************* Fin question 3 *************/

			/******************************/
			/********** FIN TD5 ***********/
			/******************************/

			/******************************/
			/****   TD3 - QUESTION 5   ****/
			/******************************/
			clean_aux_field(fun, 0);
			/******************************/
			/**   TD3 - FIN QUESTION 5   **/
			/******************************/

			free_dominance_info(CDI_POST_DOMINATORS);
			free_dominance_info(CDI_DOMINATORS);

			return 0;
		}


}; 



/* Main entry point for plugin */
	int 
plugin_init(struct plugin_name_args * plugin_info, 
		struct plugin_gcc_version * version)
{
	struct register_pass_info my_pass_info;

	printf( "plugin_init: Entering...\n" ) ;

	/* First check that the current version of GCC is the right one */

	if(!plugin_default_version_check(version, &gcc_version)) 
		return 1;

	printf( "plugin_init: Check ok...\n" ) ;

	/* Declare and build my new pass */
	my_pass p(g);

	/* Fill info on my pass 
	 (insertion after the pass building the CFG) */
	my_pass_info.pass = &p;
	my_pass_info.reference_pass_name = "cfg";
	my_pass_info.ref_pass_instance_number = 0;
	my_pass_info.pos_op = PASS_POS_INSERT_AFTER;

	/* Add my pass to the pass manager */
	register_callback(plugin_info->base_name, 
			PLUGIN_PASS_MANAGER_SETUP, 
			NULL, 
			&my_pass_info);

	printf( "plugin_init: Pass added...\n" ) ;

	return 0;
}


