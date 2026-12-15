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

void build_cfgp(bitmap_head *edges_cfgp, function *fun)
{
	auto_vec<basic_block> to_visit;
	bitmap_head *visited_path;
	basic_block bb;

	visited_path = XNEWVEC (bitmap_head, last_basic_block_for_fn (fun));
	FOR_ALL_BB_FN (bb, fun)
		bitmap_initialize (&visited_path[bb->index], &bitmap_default_obstack);
	bitmap_initialize (&visited_path[ENTRY_BLOCK_PTR_FOR_FN (fun)->index],
			   &bitmap_default_obstack);
	bitmap_initialize (&visited_path[EXIT_BLOCK_PTR_FOR_FN (fun)->index],
			   &bitmap_default_obstack);

	to_visit.safe_push (ENTRY_BLOCK_PTR_FOR_FN (fun));
	while (!to_visit.is_empty ()) {
		edge e;
		edge_iterator ei;
		bitmap_head *visited;

		bb = to_visit.pop ();
		visited = &(visited_path[bb->index]);

		/* The path until now is the union of previous paths */
		FOR_EACH_EDGE (e, ei, bb->preds) {
			bitmap_ior_into(visited, &(visited_path[e->src->index]));
		}
		bitmap_set_bit(visited, bb->index);
		/* fprintf(stderr, "Visiting BB%d\n", bb->index); */

		FOR_EACH_EDGE (e, ei, bb->succs) {
			basic_block dest = e->dest;

			if (bitmap_bit_p(visited, dest->index)) {
				/* fprintf(stderr, "SKIPPING: BB%d -> BB%d\n", bb->index, dest->index); */
				continue;
			}

			bitmap_set_bit(&(edges_cfgp[bb->index]), dest->index);
			to_visit.safe_push (dest);
			/* fprintf(stderr, "To visit: BB %d\n", dest->index); */
		}
		/* fprintf(stderr, "----------\n"); */
	}

	FOR_ALL_BB_FN (bb, fun)
		bitmap_release (&visited_path[bb->index]);
	bitmap_release (&visited_path[ENTRY_BLOCK_PTR_FOR_FN (fun)->index]);
	bitmap_release (&visited_path[EXIT_BLOCK_PTR_FOR_FN (fun)->index]);
	free (visited_path);
}

void td5_2_print_successors(function *fun, basic_block bb, bitmap_head *edges_cfgp)
{
	int block_count = last_basic_block_for_fn (fun);
	int entry_index = ENTRY_BLOCK_PTR_FOR_FN (fun)->index;
	int exit_index = EXIT_BLOCK_PTR_FOR_FN (fun)->index;
	int bb_index = bb->index;
	bool first = true;

	if (bb_index == entry_index)
		printf ("  ENTRY -> {");
	else if (bb_index == exit_index)
		printf ("  EXIT -> {");
	else
		printf ("  BB %d -> {", bb_index);

	for (int succ_index = 0; succ_index < block_count; ++succ_index)
	{
		if (!bitmap_bit_p (&edges_cfgp[bb_index], succ_index))
			continue;
		if (succ_index == entry_index)
			printf ("%sENTRY", first ? "" : ", ");
		else if (succ_index == exit_index)
			printf ("%sEXIT", first ? "" : ", ");
		else
			printf ("%sBB %d", first ? "" : ", ", succ_index);
		first = false;
	}
	printf ("}\n");
}

bitmap_head *td5_2(function *fun)
{
	int block_count = last_basic_block_for_fn (fun);
	bitmap_head *edges_cfg = XNEWVEC (bitmap_head, block_count);
	bitmap_head *edges_cfgp = XNEWVEC (bitmap_head, block_count);
	basic_block bb;
	edge e;
	edge_iterator ei;

	for (int i = 0; i < block_count; ++i)
	{
		bitmap_initialize (&edges_cfg[i], &bitmap_default_obstack);
		bitmap_initialize (&edges_cfgp[i], &bitmap_default_obstack);
	}

	FOR_EACH_EDGE (e, ei, ENTRY_BLOCK_PTR_FOR_FN (fun)->succs)
		bitmap_set_bit (&edges_cfg[ENTRY_BLOCK_PTR_FOR_FN (fun)->index], e->dest->index);
	FOR_EACH_BB_FN (bb, fun)
		FOR_EACH_EDGE (e, ei, bb->succs)
			bitmap_set_bit (&edges_cfg[bb->index], e->dest->index);

	printf ("Successeurs dans le CFG initial :\n");
	td5_2_print_successors (fun, ENTRY_BLOCK_PTR_FOR_FN (fun), edges_cfg);
	FOR_EACH_BB_FN (bb, fun)
		td5_2_print_successors (fun, bb, edges_cfg);
	td5_2_print_successors (fun, EXIT_BLOCK_PTR_FOR_FN (fun), edges_cfg);

	build_cfgp (edges_cfgp, fun);

	printf ("Successeurs dans CFG' après suppression des arcs de retour :\n");
	td5_2_print_successors (fun, ENTRY_BLOCK_PTR_FOR_FN (fun), edges_cfgp);
	FOR_EACH_BB_FN (bb, fun)
		td5_2_print_successors (fun, bb, edges_cfgp);
	td5_2_print_successors (fun, EXIT_BLOCK_PTR_FOR_FN (fun), edges_cfgp);

	for (int i = 0; i < block_count; ++i)
		bitmap_release (&edges_cfg[i]);
	free (edges_cfg);
	return edges_cfgp;
}

/*************************/
/* TD5 - FIN QUESTION 2 */
/*************************/

/*************************/
/* TD5 - QUESTION 3 */
/*************************/

// on effectue un parcours en largeur
// rang (n) = max(rang(x)) pour x appartenant aux prédécesseurs de x et rang(n) = max(rang(x)) + 1 pour x appartenant aux prédécesseurs de x dans le cas où n contient un appel MPI
// En raisonnant sur CFG', implémenter le calcul du rang pour tous les noeuds comportant un appel MPI concerné.
// Le rang d’un bloc est défini comme le rang maximum de ses prédécesseurs plus 1 si le bloc contient un appel MPI, sinon c’est le rang maximum de ses prédécesseurs.
// Le rang du bloc d’entrée est 0 et le rang du bloc de sortie est le rang maximum de ses prédécesseurs. Le rang d’un bloc ne peut pas être inférieur au rang de ses prédécesseurs.
// Le graphe CFG' est acyclique, donc le parcours en largeur est possible. On peut utiliser un tableau pour stocker le rang de chaque bloc et un autre tableau pour stocker le nombre de prédécesseurs dans CFG' pour chaque bloc. On peut également utiliser une file d’attente pour parcourir les blocs dans l’ordre topologique.
int *td5_3(function *fun, bitmap_head *edges_cfgp)
{
	int block_count = last_basic_block_for_fn (fun); // Nombre de blocs dans la fonction
	int entry_index = ENTRY_BLOCK_PTR_FOR_FN (fun)->index; // Index du bloc d'entrée
	int exit_index = EXIT_BLOCK_PTR_FOR_FN (fun)->index; // Index du bloc de sortie
	int *ranks = XCNEWVEC (int, block_count);
	int *indegrees = XCNEWVEC (int, block_count); // Tableau pour stocker le nombre de prédécesseurs dans CFG' pour chaque bloc
	int *queue = XNEWVEC (int, block_count); // Pour le parcours en largeur
	int queue_head = 0;
	int queue_tail = 0;
	basic_block bb;

	// Compter les prédécesseurs dans CFG' pour parcourir ses blocs
	for (int bb_index = 0; bb_index < block_count; ++bb_index)
		for (int succ_index = 0; succ_index < block_count; ++succ_index)
			if (bitmap_bit_p (&edges_cfgp[bb_index], succ_index))
			{
				++indegrees[succ_index];
			}

	queue[queue_tail++] = entry_index;
	printf ("Rangs des blocs contenant un appel MPI collectif dans CFG':\n");
	while (queue_head < queue_tail)
	{
		int bb_index = queue[queue_head++];

		if (bb_index != entry_index && bb_index != exit_index) // On ne calcule pas le rang pour le bloc d'entrée et de sortie
		{
			bb = BASIC_BLOCK_FOR_FN (fun, bb_index);

			if ((long) bb->aux != LAST_AND_UNUSED_MPI_COLLECTIVE_CODE) // Si le bloc contient un appel MPI, on incrémente son rang de 1 par rapport au rang maximum de ses prédécesseurs
			{ // long car bb->aux est un pointeur vers void, donc on le cast en long pour le comparer à LAST_AND_UNUSED_MPI_COLLECTIVE_CODE qui est un entier
				++ranks[bb_index];
				printf ("BB %d: Rang %d\n", bb_index, ranks[bb_index]);
			}
		}

		for (int succ_index = 0; succ_index < block_count; ++succ_index) // On parcourt les successeurs du bloc courant dans CFG' pour mettre à jour leur rang et les ajouter à la file d'attente si leur nombre de prédécesseurs devient nul
		{
			if (!bitmap_bit_p (&edges_cfgp[bb_index], succ_index)) // Si le successeur n'est pas dans CFG', on arrête là
				continue;
			if (ranks[succ_index] < ranks[bb_index]) // Si le rang du successeur est inférieur au rang du bloc courant, on met à jour son rang
				ranks[succ_index] = ranks[bb_index];

			if (--indegrees[succ_index] == 0) // Si le nombre de prédécesseurs du successeur devient nul, on l'ajoute à la file d'attente
				queue[queue_tail++] = succ_index;
		}
	}

	free (queue);
	free (indegrees);
	return ranks;
}

/************************/
/** TD5 - FIN QUESTION 3 **/
/************************/

/**********************/
/** TD5 - QUESTION 4 **/
/**********************/

// Pour calculer la post-dominance, on fait un parcours en largeur BFS. On construit la bitmap des blocs que l'on a parcourus
// À l’aide des bitmaps (comme pour les exercices précédents), construire un ensemble de nœuds regroupant tous ceux qui contiennent un appel à la bibliothèque MPI de même nature (c’est-à-dire une même collective de même rang). Calculer la post-dominance d’un ensemble E grâce à la formule suivante :
// E ≫p X ⇐⇒ ∀S ∈ succs(X), ∃Y ∈ E, tel que Y ≫p S
// Utiliser le fait que la post-dominance (relation ≫p) entre deux nœuds a déjà été calculée dans une question précédente
// Le BFS inverse depuis EXIT repère les blocs pouvant atteindre la sortie.
// Pour chaque groupe E, la relation pré-calculée construit directement le bitmap des blocs post-dominés par E.




bool td5_4_group_postdominates(bitmap_head *postdominated, basic_block candidate)  // Vérifie si le candidat est post-dominé par l'ensemble E représenté par le bitmap postdominated
{
	edge e;
	edge_iterator ei;

	// La formule est vraie si chaque successeur du candidat appartient au bitmap.
	FOR_EACH_EDGE (e, ei, candidate->succs)
	{
		if (!bitmap_bit_p (postdominated, e->dest->index))
		{
			return false;
		}
	}

	return true;
}

void td5_4(function *fun, int *ranks)
{
	int block_count = last_basic_block_for_fn (fun);
	basic_block *queue = XNEWVEC (basic_block, block_count);
	int queue_head = 0;
	int queue_tail = 0;
	edge e;
	edge_iterator ei;
	bitmap_head visited;
	bitmap_head processed_groups;
	basic_block representative;
	basic_block member;
	basic_block bb;

	// visited contient les blocs pouvant atteindre EXIT; processed_groups évite de retraiter E.
	bitmap_initialize (&visited, &bitmap_default_obstack);
	bitmap_initialize (&processed_groups, &bitmap_default_obstack);

	// Partir de EXIT et remonter les prédécesseurs pour marquer les blocs atteignables.
	bitmap_set_bit (&visited, EXIT_BLOCK_PTR_FOR_FN (fun)->index);
	queue[queue_tail++] = EXIT_BLOCK_PTR_FOR_FN (fun);
	while (queue_head < queue_tail)
	{
		bb = queue[queue_head++];
		FOR_EACH_EDGE (e, ei, bb->preds)
		{
			if (!bitmap_bit_p (&visited, e->src->index))
			{
				bitmap_set_bit (&visited, e->src->index);
				queue[queue_tail++] = e->src;
			}
		}
	}

	printf ("Post-dominance des ensembles de collectives MPI par rang :\n");
	FOR_ALL_BB_FN (representative, fun)
	{
		long collective_code = (long) representative->aux; // obligé de caster en long car bb->aux est un pointeur vers void, donc on le cast en long pour le comparer à LAST_AND_UNUSED_MPI_COLLECTIVE_CODE qui est un entier
		bitmap_head mpi_group;
		bitmap_head postdominated;

		// Vérifie si le représentant est atteignable depuis la sortie et n'a pas déjà été traité.
		if (!bitmap_bit_p (&visited, representative->index)
		    || bitmap_bit_p (&processed_groups, representative->index)
		    || collective_code < 0
		    || collective_code >= LAST_AND_UNUSED_MPI_COLLECTIVE_CODE)
			continue;

		// Construire E avec les appels de même collective et de même rang.
		bitmap_initialize (&mpi_group, &bitmap_default_obstack);
		bitmap_initialize (&postdominated, &bitmap_default_obstack);

		FOR_ALL_BB_FN (member, fun)
		{
			if (bitmap_bit_p (&visited, member->index)
			    && (long) member->aux == collective_code
			    && ranks[member->index] == ranks[representative->index])
			{
				bitmap_set_bit (&mpi_group, member->index);
				bitmap_set_bit (&processed_groups, member->index);
			}
		}

		// Ajouter S à postdominated si un membre de E post-domine S.
		FOR_ALL_BB_FN (bb, fun)
		{
			if (!bitmap_bit_p (&visited, bb->index))
				continue;

			FOR_ALL_BB_FN (member, fun)
			{
				if (bitmap_bit_p (&mpi_group, member->index)
				    && dominated_by_p (CDI_POST_DOMINATORS, bb, member))
				{
					bitmap_set_bit (&postdominated, bb->index);
					break;
				}
			}
		}

		printf ("  Groupe %s, rang %d : {",
			mpi_collective_name[collective_code], ranks[representative->index]);
		{
			bool first = true;
			FOR_ALL_BB_FN (member, fun)
			{
				if (!bitmap_bit_p (&mpi_group, member->index))
					continue;
				printf ("%sBB %d", first ? "" : ", ", member->index);
				first = false;
			}
		}
		printf ("}\n");

		// EXIT est exclu : il n'a aucun successeur, donc la formule serait vraie par vacuité sinon
		FOR_ALL_BB_FN (bb, fun)
			if (bb != EXIT_BLOCK_PTR_FOR_FN (fun)
			    && bitmap_bit_p (&visited, bb->index)
			    && td5_4_group_postdominates (&postdominated, bb))
				printf ("    L'ensemble post-domine BB %d\n", bb->index);

		bitmap_release (&postdominated);
		bitmap_release (&mpi_group);
	}

	bitmap_release (&processed_groups);
	bitmap_release (&visited);
	free (queue);
}


/**************************/
/** TD5 - FIN QUESTION 4 **/
/**************************/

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
			bitmap_head *edges_cfgp = td5_2(fun);
			/************* Fin question 2 *************/

			/*************** Question 3 ***************/
			int *ranks = td5_3(fun, edges_cfgp);
			/************* Fin question 3 *************/

			/*************** Question 4 ***************/
			td5_4(fun, ranks);
			free (ranks);
			for (int i = 0; i < last_basic_block_for_fn (fun); ++i)
				bitmap_release (&edges_cfgp[i]);
			free (edges_cfgp);
			/************* Fin question 4 *************/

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


