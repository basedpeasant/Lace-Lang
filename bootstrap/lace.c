typedef enum {
   false = 0,
   true = 1
} __Bool;
#define NULL 0
#define bool __Bool
#define false false
#define true true
typedef struct {
    unsigned long long data;
    unsigned long long meta;
} __lace_access;
void _start();
typedef struct string string;
typedef struct String_Builder String_Builder;
typedef struct Token Token;
typedef struct Attribute Attribute;
typedef struct Type_Unknown Type_Unknown;
typedef struct Type_Custom Type_Custom;
typedef struct Type_Custom_Decl Type_Custom_Decl;
typedef struct Type_Builtin Type_Builtin;
typedef struct Type_Choice Type_Choice;
typedef struct Return_Node Return_Node;
typedef struct Block_Node Block_Node;
typedef struct Type_Proc Type_Proc;
typedef struct Type_Array Type_Array;
typedef struct Type_Dynamic_Array Type_Dynamic_Array;
typedef struct Type_Pointer Type_Pointer;
typedef struct Type Type;
typedef struct Field Field;
typedef struct String_Literal String_Literal;
typedef struct Strings_Map Strings_Map;
typedef struct Generic_Type_Request Generic_Type_Request;
typedef struct Variable_Decl_Node Variable_Decl_Node;
typedef struct Variable_Node Variable_Node;
typedef struct Scope Scope;
typedef struct Number_Node Number_Node;
typedef struct Unary_Node Unary_Node;
typedef struct Binary_Node Binary_Node;
typedef struct Call_Node Call_Node;
typedef struct Struct_Init_Node Struct_Init_Node;
typedef struct Array_Literal Array_Literal;
typedef struct Expression Expression;
typedef struct If_Node If_Node;
typedef struct For_Node For_Node;
typedef struct Match_Node Match_Node;
typedef struct Expression_Statement_With_Block Expression_Statement_With_Block;
typedef struct Reserve_Statement Reserve_Statement;
typedef struct Expression_Statement Expression_Statement;
typedef struct Proc_Header_Node Proc_Header_Node;
typedef struct Decl_Node Decl_Node;
typedef struct Continue_Node Continue_Node;
typedef struct Break_Node Break_Node;
typedef struct Unchecked_Block_Node Unchecked_Block_Node;
typedef struct Arena_Block_Node Arena_Block_Node;
typedef struct Statement Statement;
typedef struct Ast Ast;
typedef struct Import_Decl Import_Decl;
typedef struct Module_Record Module_Record;
typedef struct Module_State Module_State;
typedef struct Stripped_Imports Stripped_Imports;
typedef struct Name_Mapping Name_Mapping;
typedef struct Rewrite_Context Rewrite_Context;
typedef struct State State;
typedef struct Error Error;
typedef struct Concrete_Type Concrete_Type;
typedef struct Scope_Frame Scope_Frame;
typedef struct Arena_Frame Arena_Frame;
typedef struct Access_Step Access_Step;
typedef struct Defer_Frame Defer_Frame;
typedef struct Generator Generator;
typedef struct __lace_variadic_print __lace_variadic_print;
typedef struct __lace_variadic_println __lace_variadic_println;
typedef struct __lace_variadic_eprintln __lace_variadic_eprintln;
struct string {
    unsigned int length;
    unsigned char* ptr;
};
struct String_Builder {
    unsigned int length;
    unsigned int capacity;
    unsigned char* chars;
};
struct Token {
    int x;
    int y;
    string tok;
    int tt;
    string filename;
};
struct Attribute {
    unsigned char kind;
};
struct Type_Unknown {
    bool resolved;
    Type* type_;
};
struct Type_Custom {
    Token* name;
    Attribute* attributes;
};
struct Type_Custom_Decl {
    Token* name;
    Field* fields;
    Attribute* attributes;
    bool is_generic;
    Token** generic_type_symbols;
    Token* new_name;
};
struct Type_Builtin {
    unsigned char kind;
    Attribute* attributes;
};
struct Type_Choice {
    Token* name;
    Field* fields;
    Attribute* attributes;
    bool is_variadic;
};
struct Return_Node {
    Expression* expr;
};
struct Block_Node {
    Statement* statements;
    unsigned int scope;
    Expression* defers;
    int* defer_positions;
};
struct Type_Proc {
    Attribute* attributes;
    Variable_Decl_Node* args;
    Type* return_type;
    Token* name;
    Block_Node* block;
    Expression* default_vals;
    bool is_generic;
    Token** generic_type_symbols;
    Token* new_name;
    bool is_variadic;
    Token* variadic_param;
    Token* variadic_choice_name;
};
struct Type_Array {
    Expression* size;
    Type* array_type;
    Attribute* attributes;
};
struct Type_Dynamic_Array {
    Type* array_type;
    Attribute* attributes;
    bool is_variadic;
};
struct Type_Pointer {
    Type* inner;
    Attribute* attributes;
    bool is_raw;
};
struct Type {
    int _tag;
    union {
        Type_Builtin _0;
        Type_Pointer _1;
        Type_Proc _2;
        Type_Array _3;
        Type_Dynamic_Array _4;
        Type_Choice _5;
        Type_Custom_Decl _6;
        Type_Custom _7;
        Type_Unknown _8;
    };
};
struct Field {
    Token* name;
    Type type_name;
    unsigned char tag;
};
struct String_Literal {
    string str;
    int index;
};
struct Strings_Map {
    unsigned char* key;
    String_Literal value;
};
struct Generic_Type_Request {
    Token* base_name;
    Token* concrete_name;
    Type* args;
    bool deferred;
};
struct Variable_Decl_Node {
    Token* symbol;
    Expression* rhs;
    Type var_type;
    bool is_arg;
    bool is_match_binding;
};
struct Variable_Node {
    Token* symbol;
    bool skip_check;
};
struct Scope {
    unsigned int parent_scope;
    unsigned int id;
    Variable_Decl_Node* map;
};
struct Number_Node {
    unsigned long val;
};
struct Unary_Node {
    int op;
    Expression* base;
    Expression* expr;
    Type* cast_to;
    Token* token;
    int arith_kind;
    int index_check_kind;
    Expression* index_bound_expr;
    int arith_bits;
    bool deref_checked;
    Type* deref_pointee;
    bool deref_raw;
    bool ref_raw;
    unsigned int ref_scope_id;
};
struct Binary_Node {
    int op;
    Expression* lhs;
    Expression* rhs;
    bool needs_ptr_deref;
    Token* token;
    int arith_kind;
    int arith_bits;
    bool deref_checked;
    Type* deref_pointee;
    bool deref_raw;
    int ptr_cmp;
    int ptr_arith;
    bool ptr_nil;
};
struct Call_Node {
    Token* name;
    Expression* args;
    string* new_name;
    Token* variadic_choice_name;
    int variadic_fixed_count;
    int* variadic_tags;
    int* arg_conv;
};
struct Struct_Init_Node {
    Token* name;
    Expression* exprs;
    bool is_choice;
    int tag;
};
struct Array_Literal {
    Expression* elements;
    unsigned int size;
};
struct Expression {
    int _tag;
    union {
        Binary_Node _0;
        Number_Node _1;
        Variable_Node _2;
        Call_Node _3;
        String_Literal _4;
        Unary_Node _5;
        Struct_Init_Node _6;
        Array_Literal _7;
    };
};
struct If_Node {
    Block_Node block;
    Expression* condition;
    If_Node* next;
    bool is_else;
};
struct For_Node {
    Block_Node block;
    bool is_classic_for;
    Statement* init;
    Expression* condition;
    Expression* post;
};
struct Match_Node {
    unsigned char match_kind;
    Field* fields;
    Variable_Decl_Node* subject;
    Block_Node* blocks;
    bool needs_deref;
    Token* token;
};
struct Expression_Statement_With_Block {
    int _tag;
    union {
        If_Node _0;
        For_Node _1;
        Match_Node _2;
    };
};
struct Reserve_Statement {
    int _dummy;
};
struct Expression_Statement {
    int _tag;
    union {
        Expression _0;
        Expression_Statement_With_Block _1;
    };
};
struct Proc_Header_Node {
    Token* name;
    Variable_Decl_Node* args;
    Type* return_type;
    Attribute* attributes;
    bool is_generic;
    bool is_variadic;
    Token* variadic_param;
    Token* variadic_choice_name;
};
struct Decl_Node {
    int _tag;
    union {
        Variable_Decl_Node _0;
    };
};
struct Continue_Node {
    unsigned char _dummy;
};
struct Break_Node {
    unsigned char _dummy;
};
struct Unchecked_Block_Node {
    Block_Node block;
};
struct Arena_Block_Node {
    Token* token;
    Token* name;
    Block_Node block;
};
struct Statement {
    int _tag;
    union {
        Expression_Statement _0;
        Decl_Node _1;
        Return_Node _2;
        Continue_Node _3;
        Break_Node _4;
        Reserve_Statement _5;
        Unchecked_Block_Node _6;
        Arena_Block_Node _7;
    };
};
struct Ast {
    Block_Node root_block;
    Token* tokens;
    unsigned int index;
    Scope* scopes;
    Type* types;
    String_Literal* strings;
    int strings_index;
    unsigned int current_scope;
    Proc_Header_Node* procs;
    Generic_Type_Request* generic_requests;
    bool parsing_generic_scope;
};
struct Import_Decl {
    Token* import_tok;
    string raw_name;
    bool is_path;
    bool has_selection;
    string* selected;
    string namespace;
    int target_module;
};
struct Module_Record {
    string path;
    string prefix;
    bool is_core;
    int status;
    Token* tokens;
    Import_Decl* imports;
    string* value_exports;
    string* type_exports;
    string* extern_values;
};
struct Module_State {
    Module_Record* modules;
    int* order;
    int* visited;
    int core_index;
    int root_index;
    string* search_dirs;
};
struct Stripped_Imports {
    Token* tokens;
    Import_Decl* imports;
};
struct Name_Mapping {
    string old_name;
    string new_name;
};
struct Rewrite_Context {
    Ast* ast;
    string prefix;
    bool is_core;
    bool is_root;
    string* own_values;
    string* own_types;
    Name_Mapping* selected_values;
    Name_Mapping* selected_types;
    string* core_values;
    string* core_types;
    string* extern_values;
    string* core_extern_values;
};
struct State {
    Token** call_stack;
    Ast* ast;
    Token* generic_in_progress;
    int* scope_remap_old;
    int* scope_remap_new;
    int unchecked_depth;
};
struct Error {
    string err;
};
struct Concrete_Type {
    int _tag;
    union {
        Type_Builtin _0;
        Type_Custom _1;
    };
};
struct Scope_Frame {
    unsigned int scope_id;
    bool is_loop;
};
struct Arena_Frame {
    int arena_id;
    int scope_depth;
};
struct Access_Step {
    Expression* selector;
    bool deref;
    bool checked;
    Token* token;
    Type* pointee;
    bool raw;
};
struct Defer_Frame {
    int block_id;
    Block_Node* block;
    bool is_loop;
};
struct Generator {
    String_Builder* output;
    unsigned int current_scope;
    Scope* scopes;
    Proc_Header_Node* procs;
    String_Literal* strings;
    Type* types;
    int indentation_level;
    string main_declaration;
    bool in_variadic_proc;
    string variadic_param_name;
    Defer_Frame* defer_stack;
    int next_defer_block_id;
    bool pending_loop_block;
    string out_c_name;
    string out_bin_name;
    bool in_unchecked;
    Scope_Frame* scope_stack;
    Arena_Frame* arena_stack;
    int next_arena_id;
    bool has_return_type;
    Type return_type;
};
struct __lace_variadic_print {
    int _tag;
    union {
        string _0;
        char _1;
        short _2;
        int _3;
        long _4;
        unsigned char _5;
        unsigned short _6;
        unsigned int _7;
        unsigned long _8;
        bool _9;
    };
};
struct __lace_variadic_println {
    int _tag;
    union {
        string _0;
        unsigned char _1;
        int _2;
        char _3;
        short _4;
        long _5;
        unsigned short _6;
        unsigned int _7;
        unsigned long _8;
        bool _9;
    };
};
struct __lace_variadic_eprintln {
    int _tag;
    union {
        string _0;
        unsigned int _1;
        char _2;
        short _3;
        int _4;
        long _5;
        unsigned char _6;
        unsigned short _7;
        unsigned long _8;
        bool _9;
    };
};
extern int write(int fd, unsigned char* buf, int count);
extern void exit(int code);
extern void abort();
extern void* calloc(unsigned long n, unsigned long size);
extern void* malloc(unsigned long size);
extern void* realloc(void* ptr, unsigned long size);
extern void free(void* ptr);
extern void* memset(void* ptr, int c, unsigned long n);
extern int read(int fd, void* buf, unsigned int count);
extern int open(unsigned char* pathname, int flags, unsigned int mode);
extern int close(int fd);
extern void* memcpy(void* dest, void* src, unsigned int n);
extern void* memmove(void* dest, void* src, unsigned int n);
extern int strlen(unsigned char* s);
extern int fork();
extern int execvp(unsigned char* file, unsigned char** argv);
extern int wait3(int* wstatus, int options, void* rusage);
extern int wait4(int pid, int* wstatus, int options, void* rusage);
void unreachable(string msg, string file, unsigned int line);
void todo(string msg, string file, unsigned int line);
void panic(string msg, string file, unsigned int line);
void assert(bool condition, string msg, string file, unsigned int line);
bool is_valid_utf8(string s);
string read_file_to_string(string filename);
void write_string_to_file(string content, string filename);
void write_string_builder_to_file(String_Builder* sb, string filename);
unsigned char fgetc(int fd);
void putc(unsigned char c);
void sb_push(String_Builder* sb, unsigned char c);
void sb_push_str(String_Builder* sb, string str);
void sb_push_int(String_Builder* sb, long num);
string sb_to_string(String_Builder* sb);
void sb_clear(String_Builder* sb);
void sb_free(String_Builder* sb);
bool strcmp(string a, string b);
string string_copy(string str);
int run_process(string name, unsigned char** args);
void sb_push_string(String_Builder* sb, string value);
void sb_push_i64(String_Builder* sb, long value);
void sb_push_u64(String_Builder* sb, unsigned long value);
void sb_push_bool(String_Builder* sb, bool value);
void print(__lace_variadic_print* args, int __lace_count_args);
void println(__lace_variadic_println* args, int __lace_count_args);
void eprintln(__lace_variadic_eprintln* args, int __lace_count_args);
string clone_string(string str);
Token create_token(int x, int y, string str, string filename);
int is_whitespace(unsigned char c);
unsigned char get_delim_tt(unsigned char c);
unsigned char get_keyword_tt(string str);
unsigned char get_double_delim_tt(unsigned char c, unsigned char p);
unsigned char is_double_delim(unsigned char c, unsigned char p);
bool is_digit(unsigned char c);
bool is_hex_digit(unsigned char c);
bool is_number(string str);
unsigned char get_tt(string tok);
bool is_delim(unsigned char c);
Token* tokenize(string* src, string filename);
string get_tt_string_repr(unsigned char tt);
void print_token(Token* token);
void print_tokens(Token* tokens);
Variable_Decl_Node* find_name_in_scope(Ast* ast, int scope_id, string name);
int create_new_scope(Ast* ast, int parent_scope);
Token* get_current_token(Ast* ast);
Token* get_peek(Ast* ast);
void ast_match(Ast* ast, unsigned char tt, string file, int line);
void advance(Ast* ast);
string get_type_string(Type type__);
Type get_type(Token* token);
Attribute* extract_attributes(Ast* ast);
string type_mangle_string(Type t);
Token* make_generic_type_name(Token* base_name, Type* args);
Type parse_generic_type_application(Ast* ast, Token* base_name);
bool looks_like_generic_struct_init(Ast* ast);
Type extract_type(Ast* ast);
long pow(long base, long exponent);
long strtoi(string str);
unsigned long validate_char(Token* t);
Expression parse_primary(Ast* ast, unsigned int scope, bool in_if);
string get_op_string(int op);
int get_op(Token* token);
int get_prec(Ast* ast, Token* token);
int get_expr_tag(Expression* expr_);
Binary_Node ast_create_binary(int op, Expression lhs, Expression rhs);
Expression ast_create_expr_with_prec(Ast* ast, int min_prec, unsigned int scope, bool in_if);
Expression ast_create_expr(Ast* ast, unsigned int scope, bool in_if);
For_Node ast_create_for(Ast* ast, unsigned int scope);
If_Node ast_create_if(Ast* ast, unsigned int scope);
bool is_operator(Token* token);
Statement* copy_statement(Statement stmt);
string add_current_directory(Ast* ast, string filename);
Token* make_variadic_choice_name(Token* proc_name);
Expression* allocate_expression(Expression* expr);
Statement* create_statement(Ast* ast, unsigned int scope);
Block_Node create_block(Ast* ast, bool root, unsigned int parent_scope, unsigned int reserve);
void add_buildtin_procs(Ast* a);
string resolve_include_path(string base_file, string include_path);
Token* expand_includes(Token* tokens, string base_filename);
string get_c_type(Type type__, bool safe);
Ast ast_start(Token* tokens);
bool is_ident_char(unsigned char c);
string module_prefix_from_path(string path);
string path_dirname(string path);
string path_basename(string path);
string path_stem(string path);
string join_paths(string dir, string name);
string normalize_module_path(string path);
bool file_exists(string path);
string resolve_bare_module_path(string name, string* search_dirs);
unsigned char close_brace();
Stripped_Imports strip_imports(Token* tokens, string filename);
int find_module_by_path(Module_State* state, string path);
int load_module(Module_State* state, string path_in, Token* import_tok, bool is_core);
void topo_visit(Module_State* state, int idx);
bool list_contains(string* items, string name);
string concat_name(string prefix, string name);
string mapping_find(Name_Mapping* mappings, string name);
void collect_exports(Module_State* state, int idx, Ast* ast);
Token* rewrite_qualified_tokens(Module_State* state, int idx);
void validate_imports(Module_State* state, int idx);
int rw_lookup_scope(Scope* scopes, unsigned int start_scope, string name);
void rw_type_name_token(Rewrite_Context* ctx, Token* tok);
void rw_value_token(Rewrite_Context* ctx, Token* tok, unsigned int scope);
void rw_type(Rewrite_Context* ctx, Type* t);
void rw_expr(Rewrite_Context* ctx, Expression* expr, unsigned int scope);
void rw_type_proc_args(Rewrite_Context* ctx, Type_Proc* pt);
void rw_if_node(Rewrite_Context* ctx, If_Node* node);
void rw_block(Rewrite_Context* ctx, Block_Node* block);
void rw_match_node(Rewrite_Context* ctx, Match_Node* node, unsigned int scope);
void rw_statement(Rewrite_Context* ctx, Statement* stmt, unsigned int scope);
void rw_finish_names(Rewrite_Context* ctx, Ast* ast);
void rewrite_module(Module_State* state, int idx, Ast* ast);
bool tokens_have_include(Token* tokens);
Token* load_program_tokens(string filename, string* search_dirs);
void push_call_stack(Token** call_stack, Token* call);
Token* pop_call_stack(Token** call_stack);
void unknown_type_name_error(Token* name);
Type* create_type_builtin(unsigned char kind);
Type* create_type_pointer(Type* inner);
Type* create_type_raw_pointer(Type* inner);
Type* get_builtin_proc_type(string name);
Variable_Decl_Node* lookup_name(Scope* scopes, unsigned int current_scope, string name);
Type* get_type_definition_from_name(State* s, unsigned int current_scope, Token* var_name);
Type* lookup_type(State* s, Token* name);
bool match_tags(Struct_Init_Node* init, Type_Choice* choice_type, Type* expr_type);
void determine_choice_tags(State* s, Struct_Init_Node* init, Type_Choice* choice_type);
Type* get_proc_return_type(Variable_Decl_Node* p);
Expression* get_proc_default_values(Variable_Decl_Node* p);
Variable_Decl_Node* get_proc_args(Variable_Decl_Node* p);
bool check_types(Type* t1, Type* t2);
Type* construct_type_custom(Token* name);
void* array_get(int type_size, void* arr, int index);
Type* deep_copy_type(Type* t);
Variable_Decl_Node deep_copy_var_decl(Variable_Decl_Node* v);
Block_Node* deep_copy_block(Block_Node* b);
string derive_generic_proc_name(State* s, string base_name, Variable_Decl_Node* args, Token** generic_type_symbols, Call_Node* call);
void substitute_generic_arg_types(State* s, Variable_Decl_Node* args, Token** generic_type_symbols, Call_Node* call);
void substitute_generic_var_types(State* s, Variable_Decl_Node* var, Token* type_symbol, Call_Node* call, int call_index);
Type* unwrap_one(Type* t_outer);
Type* underlying_substitution_type(Type* param_type, Type* arg_type);
void substitute_generic_return_type(Type_Proc* new_proc_type, Variable_Decl_Node* orig_args, Token** generic_type_symbols);
void unify_generic_type(State* s, Type* param_type, Type* actual_type, Token** symbols, Type* concrete_args, int* found);
Token* substitute_generic_ctor_name(State* s, Token* name_tok, Token** symbols, Type* args);
Expression* substitute_generic_expr_copy(State* s, Expression* expr, Token** symbols, Type* args);
If_Node* substitute_generic_if_copy(State* s, If_Node* node, Token** symbols, Type* args);
For_Node* substitute_generic_for_copy(State* s, For_Node* node, Token** symbols, Type* args);
Match_Node* substitute_generic_match_copy(State* s, Match_Node* node, Token** symbols, Type* args);
Statement substitute_generic_statement_copy(State* s, Statement* stmt, Token** symbols, Type* args);
int scope_remap_find(State* s, int old_id);
void scope_remap_add(State* s, int old_id, int new_id);
unsigned int clone_generic_scope(State* s, unsigned int old_scope_id, Token** symbols, Type* args);
Block_Node* substitute_generic_block_copy(State* s, Block_Node* block, Token** symbols, Type* args);
string* create_new_typed_proc(State* s, Variable_Decl_Node* proc_decl, Type_Proc* proc_type, Call_Node* call);
Concrete_Type* find_underlying_type(Type* big_type);
void replace_underlying_type(Type* t1, Type* t2);
bool handle_generic_procs(State* s, Variable_Decl_Node* proc_decl, Call_Node* call);
Type* lookup_field_type(State* s, Type* base, Token* field_name);
Type* index_result_type(Type* base);
Type* analyze_access_selector(State* s, Expression* sel, Type* cur_type);
Type* analyze_access_rhs(State* s, Expression* rhs, Type* cur_type);
Variable_Decl_Node* find_proc_decl_by_name(Ast* ast, string proc_name);
int arith_bits_for_type(Type* t);
bool const_int_fits(long value, int kind, int bits);
int cast_value_kind_for_type(Type* t);
int cast_value_bits_for_type(Type* t);
int arith_kind_for_type(Type* t);
bool proc_has_attribute(Attribute* attrs, unsigned char kind);
void require_unchecked(State* s, Token* tok, string what);
bool is_dynamic_array_type(Type* t);
bool is_pointer_like_type(Type* t);
bool is_raw_pointer_type(Type* t);
bool is_safe_pointer_type(Type* t);
bool is_zero_number_expr(Expression* expr);
Token* find_root_var_token(Expression* expr);
unsigned int find_var_scope_id(Scope* scopes, unsigned int current_scope, Token* tok);
bool type_is_choice(State* s, Type* t);
bool expression_is_match_binding(State* s, Expression* expr);
bool access_rhs_is_generated(Expression* rhs);
Type* match_expression(State* s, Expression* _expr);
Type* sa_find_custom_type_def(State* s, Token* name);
void sa_walk_var_decl(State* s, Variable_Decl_Node* v);
void sa_walk_decl(State* s, Decl_Node* _decl);
void sa_match_subject_inference(State* s, Variable_Decl_Node* v);
Scope* get_scope_from_id(Scope* scopes, unsigned int id);
Type* get_type_unknown_inner(Type* type_unknown);
Type_Choice* get_type_choice_inner(Type* type_choice);
Type_Custom* get_custom_type_from_pointer_inner(Type_Pointer* type_pointer);
Type_Choice* get_choice_type_from_pointer_inner(Type_Pointer* type_pointer);
bool sa_check_custom_type_exists(Ast* ast, Token* type_name);
void sa_create_match_statement_rhs(Variable_Decl_Node* var_decl, Field* field, Expression* subject_rhs, bool needs_deref, bool by_value);
void sa_add_statement_to_match_blocks(State* s, Ast* ast, Match_Node* m, Type_Choice* choice_type);
void sa_walk_statement(State* s, Statement* statement_);
void sa_walk_if_node(State* s, If_Node* if_node);
void sa_walk_expression_statement_with_block(State* s, Expression_Statement_With_Block* es);
void sa_check_call_result_is_used(State* s, Expression* expr);
void sa_walk_block(State* s, Block_Node* block);
Type* normalize_variadic_type(Type* t);
string variant_label_from_type(Type* t);
Type* variant_type_from_label(State* s, Token* label);
int get_or_add_variadic_variant(State* s, Type_Choice* ct, Type* arg_type, Token* err_tok);
Type* sa_handle_variadic_call(State* s, Call_Node* e, Variable_Decl_Node* proc_decl, Token* name_tok);
void register_variadic_proc_types(State* s);
void walk_variadic_bodies(State* s);
Generic_Type_Request* find_generic_request(Ast* ast, Token* concrete);
Type* substitute_generic_field_type(Ast* ast, Type* t, Token** symbols, Type* args);
bool generic_name_in_progress(State* s, Token* name);
void process_one_generic_request(State* s, Generic_Type_Request req);
void process_generic_type_requests(State* s);
void start_analysis(Ast* ast);
void generate_types(Generator* g);
void write_start(Generator* g);
void compile(string out_c, string out_bin);
void output_indentations(Generator* g);
string get_attribute_string(Attribute* attribute);
string attributes_to_string(Attribute* attributes);
void write_runtime(Generator* g);
void walk_proc(Generator* g, Type_Proc* proc_);
string itostr(long i);
int cast_target_kind(Type t);
int cast_target_bits(Type t);
string cast_max_literal(int kind, int bits);
string cast_min_literal(int kind, int bits);
bool const_number_value(Expression* expr, long* out);
bool fold_const_i64_binary(int op, long a, long b, Token* tok, long* out);
bool eval_const_i64_expr(Expression* expr, Token* tok, long* out);
bool const_index_in_bounds(Expression* idx_expr, Expression* bound_expr);
bool const_int_literal_expr(Expression* expr);
string arith_c_type_name(int kind, int bits);
void walk_casted_operand(Generator* g, Expression* expr, string c_type);
void emit_c_string(Generator* g, string str);
void emit_check_loc(Generator* g, Token* tok);
bool is_variadic_var_expr(Generator* g, Expression* expr);
bool is_choice_type_name(Generator* g, Token* name_tok);
void collect_access_steps(Expression* rhs, bool deref, bool checked, Token* tok, Type* pointee, bool raw, Access_Step* steps);
void emit_access_prefix(Generator* g, Expression* base, Access_Step* steps, int count);
bool is_target_raw_pointer_type(Type t);
bool expr_is_zero_number(Expression* expr);
bool type_is_safe_pointer_cg(Type t);
void walk_expression(Generator* g, Expression* expr_);
Type* find_type_def_by_name(Generator* g, Token* name_tok);
bool type_contains_choice(Generator* g, Type t);
void append_zero_init_expr(Generator* g, Type t);
void zero_init_type(Generator* g, Type var_type);
void walk_variable_decl(Generator* g, Variable_Decl_Node* variable_decl);
void walk_decl(Generator* g, Decl_Node* decl_);
void walk_if_node(Generator* g, If_Node* if_node);
void walk_for_node(Generator* g, For_Node* for_node);
void walk_match_node(Generator* g, Match_Node* m);
void walk_expression_with_block(Generator* g, Expression_Statement_With_Block* expr_block_);
bool has_active_arena_frame(Generator* g);
void emit_arena_exits_all(Generator* g, bool inline_style);
void emit_arena_exits_loop_exit(Generator* g);
bool has_active_scope_frame(Generator* g);
void emit_scope_exits_all(Generator* g, bool inline_style);
void emit_scope_exits_loop_exit(Generator* g);
Type resolve_match_pointee_type(Type t);
bool match_subject_pointer_raw(Type t);
bool has_active_defer_frame(Generator* g);
void emit_defer_flag_sets_at(Generator* g, Block_Node* block, int pos, int block_id);
void emit_defer_cleanup_block(Generator* g, Block_Node* block, int block_id, bool inline_style);
void emit_defer_cleanup_all(Generator* g, bool inline_style);
void emit_defer_cleanup_loop_exit(Generator* g);
void walk_statement(Generator* g, Statement* s);
void walk_block(Generator* g, Block_Node* block, bool skip_braces);
void codegen_start(Ast* ast, string out_name);
extern int isatty(int fd);
extern unsigned char* getenv(unsigned char* name);
void register_source(string filename, string src);
string get_src(string filename);
bool color_enabled();
void sb_push_range(String_Builder* sb, string src, int from, int to);
string get_line(string src, int line_number);
int count_digits(int n);
void report_error_at(string file, int line_no, int col, int length, string msg);
void report_error(Token* token, string msg);
void compile_error(Token* token, string msg, string file, int line);
void print_usage(int i);
void _lace_main(int argc, char** argv);
static string s0 = {28, (char[28]){114, 117, 110, 116, 105, 109, 101, 32, 112, 97, 110, 105, 99, 58, 32, 85, 78, 82, 69, 65, 67, 72, 65, 66, 76, 69, 58, 32}};
static string s1 = {4, (char[4]){32, 97, 116, 32}};
static string s2 = {1, (char[1]){58}};
static string s3 = {21, (char[21]){114, 117, 110, 116, 105, 109, 101, 32, 112, 97, 110, 105, 99, 58, 32, 84, 79, 68, 79, 58, 32}};
static string s4 = {4, (char[4]){32, 97, 116, 32}};
static string s5 = {1, (char[1]){58}};
static string s6 = {15, (char[15]){114, 117, 110, 116, 105, 109, 101, 32, 112, 97, 110, 105, 99, 58, 32}};
static string s7 = {4, (char[4]){32, 97, 116, 32}};
static string s8 = {1, (char[1]){58}};
static string s9 = {33, (char[33]){114, 117, 110, 116, 105, 109, 101, 32, 112, 97, 110, 105, 99, 58, 32, 97, 115, 115, 101, 114, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 58, 32}};
static string s10 = {4, (char[4]){32, 97, 116, 32}};
static string s11 = {1, (char[1]){58}};
static string s12 = {25, (char[25]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 111, 112, 101, 110, 32, 116, 104, 101, 32, 102, 105, 108, 101, 32, 39}};
static string s13 = {1, (char[1]){39}};
static string s14 = {0, (char[0]){}};
static string s15 = {9, (char[9]){99, 111, 114, 101, 46, 108, 97, 99, 101}};
static string s16 = {18, (char[18]){65, 108, 108, 111, 99, 97, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 10}};
static string s17 = {30, (char[30]){98, 117, 102, 102, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 32, 105, 110, 32, 115, 98, 95, 112, 117, 115, 104, 95, 105, 110, 116}};
static string s18 = {9, (char[9]){99, 111, 114, 101, 46, 108, 97, 99, 101}};
static string s19 = {2, (char[2]){99, 99}};
static string s20 = {4, (char[4]){116, 114, 117, 101}};
static string s21 = {5, (char[5]){102, 97, 108, 115, 101}};
static string s22 = {3, (char[3]){102, 111, 114}};
static string s23 = {2, (char[2]){105, 102}};
static string s24 = {4, (char[4]){101, 108, 115, 101}};
static string s25 = {4, (char[4]){112, 114, 111, 99}};
static string s26 = {6, (char[6]){114, 101, 116, 117, 114, 110}};
static string s27 = {2, (char[2]){105, 110}};
static string s28 = {7, (char[7]){105, 110, 99, 108, 117, 100, 101}};
static string s29 = {5, (char[5]){100, 101, 102, 101, 114}};
static string s30 = {4, (char[4]){116, 121, 112, 101}};
static string s31 = {6, (char[6]){115, 116, 114, 117, 99, 116}};
static string s32 = {6, (char[6]){105, 109, 112, 111, 114, 116}};
static string s33 = {5, (char[5]){109, 97, 116, 99, 104}};
static string s34 = {6, (char[6]){99, 104, 111, 105, 99, 101}};
static string s35 = {8, (char[8]){99, 111, 110, 116, 105, 110, 117, 101}};
static string s36 = {4, (char[4]){99, 97, 115, 116}};
static string s37 = {5, (char[5]){98, 114, 101, 97, 107}};
static string s38 = {3, (char[3]){46, 46, 46}};
static string s39 = {31, (char[31]){117, 110, 114, 101, 97, 99, 104, 97, 98, 108, 101, 32, 40, 105, 110, 32, 100, 105, 114, 101, 99, 116, 105, 118, 101, 32, 108, 111, 111, 112, 41}};
static string s40 = {13, (char[13]){116, 111, 107, 101, 110, 105, 122, 101, 46, 108, 97, 99, 101}};
static string s41 = {4, (char[4]){70, 73, 76, 69}};
static string s42 = {4, (char[4]){76, 73, 78, 69}};
static string s43 = {36, (char[36]){78, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 100, 105, 114, 101, 99, 116, 105, 118, 101, 32, 102, 111, 114, 32, 116, 104, 105, 115, 58, 32}};
static string s44 = {13, (char[13]){116, 111, 107, 101, 110, 105, 122, 101, 46, 108, 97, 99, 101}};
static string s45 = {10, (char[10]){84, 75, 95, 85, 78, 75, 78, 79, 87, 78}};
static string s46 = {5, (char[5]){84, 75, 95, 65, 84}};
static string s47 = {7, (char[7]){84, 75, 95, 80, 76, 85, 83}};
static string s48 = {6, (char[6]){84, 75, 95, 83, 85, 66}};
static string s49 = {7, (char[7]){84, 75, 95, 83, 84, 65, 82}};
static string s50 = {8, (char[8]){84, 75, 95, 83, 76, 65, 83, 72}};
static string s51 = {10, (char[10]){84, 75, 95, 80, 69, 82, 67, 69, 78, 84}};
static string s52 = {12, (char[12]){84, 75, 95, 83, 69, 77, 73, 67, 79, 76, 79, 78}};
static string s53 = {8, (char[8]){84, 75, 95, 65, 82, 82, 79, 87}};
static string s54 = {8, (char[8]){84, 75, 95, 67, 79, 76, 79, 78}};
static string s55 = {15, (char[15]){84, 75, 95, 68, 79, 85, 66, 76, 69, 95, 67, 79, 76, 79, 78}};
static string s56 = {12, (char[12]){84, 75, 95, 65, 77, 80, 69, 82, 83, 65, 78, 68}};
static string s57 = {15, (char[15]){84, 75, 95, 68, 79, 85, 66, 76, 69, 95, 81, 85, 79, 84, 69}};
static string s58 = {15, (char[15]){84, 75, 95, 83, 73, 78, 71, 76, 69, 95, 81, 85, 79, 84, 69}};
static string s59 = {6, (char[6]){84, 75, 95, 68, 79, 84}};
static string s60 = {6, (char[6]){84, 75, 95, 72, 65, 84}};
static string s61 = {8, (char[8]){84, 75, 95, 67, 79, 77, 77, 65}};
static string s62 = {5, (char[5]){84, 75, 95, 79, 82}};
static string s63 = {13, (char[13]){84, 75, 95, 76, 79, 71, 73, 67, 65, 76, 95, 79, 82}};
static string s64 = {14, (char[14]){84, 75, 95, 76, 79, 71, 73, 67, 65, 76, 95, 65, 78, 68}};
static string s65 = {8, (char[8]){84, 75, 95, 69, 81, 85, 65, 76}};
static string s66 = {12, (char[12]){84, 75, 95, 78, 79, 84, 95, 69, 81, 85, 65, 76}};
static string s67 = {5, (char[5]){84, 75, 95, 76, 84}};
static string s68 = {6, (char[6]){84, 75, 95, 76, 84, 69}};
static string s69 = {15, (char[15]){84, 75, 95, 83, 72, 79, 82, 84, 95, 65, 83, 83, 73, 71, 78}};
static string s70 = {9, (char[9]){84, 75, 95, 65, 83, 83, 73, 71, 78}};
static string s71 = {5, (char[5]){84, 75, 95, 71, 84}};
static string s72 = {6, (char[6]){84, 75, 95, 71, 84, 69}};
static string s73 = {6, (char[6]){84, 75, 95, 78, 79, 84}};
static string s74 = {13, (char[13]){84, 75, 95, 79, 80, 69, 78, 95, 80, 65, 82, 69, 78}};
static string s75 = {14, (char[14]){84, 75, 95, 67, 76, 79, 83, 69, 95, 80, 65, 82, 69, 78}};
static string s76 = {13, (char[13]){84, 75, 95, 79, 80, 69, 78, 95, 67, 85, 82, 76, 89}};
static string s77 = {14, (char[14]){84, 75, 95, 67, 76, 79, 83, 69, 95, 67, 85, 82, 76, 89}};
static string s78 = {14, (char[14]){84, 75, 95, 79, 80, 69, 78, 95, 83, 81, 85, 65, 82, 69}};
static string s79 = {15, (char[15]){84, 75, 95, 67, 76, 79, 83, 69, 95, 83, 81, 85, 65, 82, 69}};
static string s80 = {7, (char[7]){84, 75, 95, 84, 89, 80, 69}};
static string s81 = {9, (char[9]){84, 75, 95, 83, 84, 82, 85, 67, 84}};
static string s82 = {9, (char[9]){84, 75, 95, 73, 77, 80, 79, 82, 84}};
static string s83 = {8, (char[8]){84, 75, 95, 68, 69, 70, 69, 82}};
static string s84 = {6, (char[6]){84, 75, 95, 70, 79, 82}};
static string s85 = {5, (char[5]){84, 75, 95, 73, 78}};
static string s86 = {5, (char[5]){84, 75, 95, 73, 70}};
static string s87 = {7, (char[7]){84, 75, 95, 69, 76, 83, 69}};
static string s88 = {7, (char[7]){84, 75, 95, 80, 82, 79, 67}};
static string s89 = {9, (char[9]){84, 75, 95, 82, 69, 84, 85, 82, 78}};
static string s90 = {10, (char[10]){84, 75, 95, 73, 78, 67, 76, 85, 68, 69}};
static string s91 = {7, (char[7]){84, 75, 95, 87, 79, 82, 68}};
static string s92 = {9, (char[9]){84, 75, 95, 78, 85, 77, 66, 69, 82}};
static string s93 = {8, (char[8]){84, 75, 95, 66, 82, 69, 65, 75}};
static string s94 = {9, (char[9]){84, 75, 95, 67, 72, 79, 73, 67, 69}};
static string s95 = {8, (char[8]){84, 75, 95, 77, 65, 84, 67, 72}};
static string s96 = {13, (char[13]){84, 75, 95, 76, 69, 70, 84, 95, 83, 72, 73, 70, 84}};
static string s97 = {14, (char[14]){84, 75, 95, 82, 73, 71, 72, 84, 95, 83, 72, 73, 70, 84}};
static string s98 = {8, (char[8]){84, 75, 95, 84, 73, 76, 68, 69}};
static string s99 = {13, (char[13]){84, 75, 95, 65, 68, 68, 95, 65, 83, 83, 73, 71, 78}};
static string s100 = {13, (char[13]){84, 75, 95, 83, 85, 66, 95, 65, 83, 83, 73, 71, 78}};
static string s101 = {8, (char[8]){84, 75, 95, 68, 69, 82, 69, 70}};
static string s102 = {11, (char[11]){84, 75, 95, 67, 79, 78, 84, 73, 78, 85, 69}};
static string s103 = {7, (char[7]){84, 75, 95, 67, 65, 83, 84}};
static string s104 = {11, (char[11]){84, 75, 95, 69, 76, 76, 73, 80, 83, 73, 83}};
static string s105 = {12, (char[12]){84, 75, 95, 70, 65, 84, 95, 65, 82, 82, 79, 87}};
static string s106 = {32, (char[32]){117, 110, 114, 101, 97, 99, 104, 97, 98, 108, 101, 32, 40, 103, 101, 116, 95, 116, 116, 95, 115, 116, 114, 105, 110, 103, 95, 114, 101, 112, 114, 41}};
static string s107 = {13, (char[13]){116, 111, 107, 101, 110, 105, 122, 101, 46, 108, 97, 99, 101}};
static string s108 = {19, (char[19]){91, 68, 69, 66, 85, 71, 93, 58, 58, 61, 62, 32, 84, 111, 107, 101, 110, 58, 32}};
static string s109 = {2, (char[2]){32, 91}};
static string s110 = {2, (char[2]){93, 40}};
static string s111 = {1, (char[1]){58}};
static string s112 = {2, (char[2]){41, 40}};
static string s113 = {1, (char[1]){41}};
static string s114 = {7, (char[7]){84, 111, 107, 101, 110, 58, 32}};
static string s115 = {2, (char[2]){32, 91}};
static string s116 = {2, (char[2]){93, 40}};
static string s117 = {1, (char[1]){58}};
static string s118 = {2, (char[2]){41, 40}};
static string s119 = {1, (char[1]){41}};
static string s120 = {9, (char[9]){69, 120, 112, 101, 99, 116, 101, 100, 32}};
static string s121 = {9, (char[9]){32, 98, 117, 116, 32, 103, 111, 116, 32}};
static string s122 = {3, (char[3]){32, 40, 39}};
static string s123 = {2, (char[2]){39, 41}};
static string s124 = {7, (char[7]){68, 69, 66, 85, 71, 58, 32}};
static string s125 = {1, (char[1]){58}};
static string s126 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s127 = {2, (char[2]){117, 56}};
static string s128 = {3, (char[3]){117, 49, 54}};
static string s129 = {3, (char[3]){117, 51, 50}};
static string s130 = {3, (char[3]){117, 54, 52}};
static string s131 = {2, (char[2]){105, 56}};
static string s132 = {3, (char[3]){105, 49, 54}};
static string s133 = {3, (char[3]){105, 51, 50}};
static string s134 = {3, (char[3]){105, 54, 52}};
static string s135 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s136 = {4, (char[4]){98, 111, 111, 108}};
static string s137 = {5, (char[5]){118, 111, 105, 100, 42}};
static string s138 = {42, (char[42]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s139 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s140 = {39, (char[39]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99}};
static string s141 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s142 = {40, (char[40]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s143 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s144 = {41, (char[41]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s145 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s146 = {46, (char[46]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s147 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s148 = {7, (char[7]){85, 78, 75, 78, 79, 87, 78}};
static string s149 = {2, (char[2]){117, 56}};
static string s150 = {3, (char[3]){117, 49, 54}};
static string s151 = {3, (char[3]){117, 51, 50}};
static string s152 = {3, (char[3]){117, 54, 52}};
static string s153 = {2, (char[2]){105, 56}};
static string s154 = {3, (char[3]){105, 49, 54}};
static string s155 = {3, (char[3]){105, 51, 50}};
static string s156 = {3, (char[3]){105, 54, 52}};
static string s157 = {4, (char[4]){98, 111, 111, 108}};
static string s158 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s159 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s160 = {4, (char[4]){112, 114, 111, 99}};
static string s161 = {27, (char[27]){80, 114, 111, 99, 115, 32, 97, 114, 101, 32, 104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 119, 104, 101, 114, 101}};
static string s162 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s163 = {49, (char[49]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 107, 101, 121, 119, 111, 114, 100, 32, 97, 102, 116, 101, 114, 32, 64, 32, 98, 117, 116, 32, 103, 111, 116, 32, 115, 111, 109, 101, 116, 104, 105, 110, 103, 32, 101, 108, 115, 101}};
static string s164 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s165 = {6, (char[6]){101, 120, 116, 101, 114, 110}};
static string s166 = {6, (char[6]){115, 116, 97, 116, 105, 99}};
static string s167 = {5, (char[5]){99, 111, 110, 115, 116}};
static string s168 = {9, (char[9]){117, 110, 99, 104, 101, 99, 107, 101, 100}};
static string s169 = {27, (char[27]){65, 116, 116, 114, 105, 98, 117, 116, 101, 32, 105, 115, 32, 110, 111, 116, 32, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100}};
static string s170 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s171 = {2, (char[2]){117, 56}};
static string s172 = {3, (char[3]){117, 49, 54}};
static string s173 = {3, (char[3]){117, 51, 50}};
static string s174 = {3, (char[3]){117, 54, 52}};
static string s175 = {2, (char[2]){105, 56}};
static string s176 = {3, (char[3]){105, 49, 54}};
static string s177 = {3, (char[3]){105, 51, 50}};
static string s178 = {3, (char[3]){105, 54, 52}};
static string s179 = {4, (char[4]){98, 111, 111, 108}};
static string s180 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s181 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s182 = {7, (char[7]){98, 117, 105, 108, 116, 105, 110}};
static string s183 = {4, (char[4]){112, 116, 114, 95}};
static string s184 = {5, (char[5]){100, 97, 114, 114, 95}};
static string s185 = {4, (char[4]){97, 114, 114, 95}};
static string s186 = {4, (char[4]){112, 114, 111, 99}};
static string s187 = {6, (char[6]){99, 104, 111, 105, 99, 101}};
static string s188 = {10, (char[10]){99, 117, 115, 116, 111, 109, 100, 101, 99, 108}};
static string s189 = {7, (char[7]){117, 110, 107, 110, 111, 119, 110}};
static string s190 = {9, (char[9]){95, 95, 108, 97, 99, 101, 95, 103, 95}};
static string s191 = {2, (char[2]){95, 95}};
static string s192 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s193 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s194 = {24, (char[24]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116}};
static string s195 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s196 = {45, (char[45]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 44, 39, 32, 111, 114, 32, 39, 93, 39, 32, 105, 110, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s197 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s198 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s199 = {7, (char[7]){114, 97, 119, 95, 112, 116, 114}};
static string s200 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s201 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s202 = {25, (char[25]){104, 97, 110, 100, 108, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s203 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s204 = {54, (char[54]){104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 32, 119, 104, 101, 114, 101, 32, 115, 105, 110, 99, 101, 32, 39, 112, 114, 111, 99, 39, 32, 99, 97, 110, 32, 110, 101, 118, 101, 114, 32, 98, 101, 32, 97, 32, 84, 75, 95, 87, 79, 82, 68}};
static string s205 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s206 = {23, (char[23]){104, 97, 110, 100, 108, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s207 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s208 = {31, (char[31]){104, 97, 110, 100, 108, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s209 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s210 = {24, (char[24]){104, 97, 110, 100, 108, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s211 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s212 = {54, (char[54]){104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 32, 119, 104, 101, 114, 101, 32, 115, 105, 110, 99, 101, 32, 39, 116, 121, 112, 101, 39, 32, 99, 97, 110, 32, 110, 101, 118, 101, 114, 32, 98, 101, 32, 97, 32, 84, 75, 95, 87, 79, 82, 68}};
static string s213 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s214 = {50, (char[50]){104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 32, 119, 104, 101, 114, 101, 44, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 101, 110, 99, 111, 117, 110, 116, 101, 114, 32, 116, 104, 105, 115, 32, 99, 97, 115, 101}};
static string s215 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s216 = {59, (char[59]){78, 111, 32, 115, 121, 109, 98, 111, 108, 115, 32, 112, 114, 101, 115, 101, 110, 116, 32, 119, 104, 101, 114, 101, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 115, 121, 109, 98, 111, 108, 115, 32, 119, 101, 114, 101, 32, 101, 120, 112, 101, 99, 116, 101, 100}};
static string s217 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s218 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s219 = {23, (char[23]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 39, 44, 39, 32, 111, 114, 32, 97, 32, 39, 93, 39}};
static string s220 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s221 = {9, (char[9]){107, 101, 108, 114, 107, 114, 59, 113, 114}};
static string s222 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s223 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s224 = {45, (char[45]){118, 97, 114, 105, 97, 100, 105, 99, 32, 112, 97, 114, 97, 109, 101, 116, 101, 114, 32, 109, 117, 115, 116, 32, 98, 101, 32, 116, 104, 101, 32, 108, 97, 115, 116, 32, 112, 97, 114, 97, 109, 101, 116, 101, 114}};
static string s225 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s226 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s227 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s228 = {42, (char[42]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 125, 39, 32, 111, 114, 32, 39, 59, 39, 32, 98, 117, 116, 32, 103, 111, 116, 32, 115, 111, 109, 101, 116, 104, 105, 110, 103, 32, 101, 108, 115, 101}};
static string s229 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s230 = {59, (char[59]){78, 111, 32, 115, 121, 109, 98, 111, 108, 115, 32, 112, 114, 101, 115, 101, 110, 116, 32, 119, 104, 101, 114, 101, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 115, 121, 109, 98, 111, 108, 115, 32, 119, 101, 114, 101, 32, 101, 120, 112, 101, 99, 116, 101, 100}};
static string s231 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s232 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s233 = {23, (char[23]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 39, 44, 39, 32, 111, 114, 32, 97, 32, 39, 93, 39}};
static string s234 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s235 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s236 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s237 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s238 = {30, (char[30]){83, 101, 101, 109, 115, 32, 121, 111, 117, 32, 104, 97, 118, 101, 32, 109, 105, 115, 115, 101, 100, 32, 97, 32, 99, 111, 109, 109, 97, 33}};
static string s239 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s240 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s241 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s242 = {30, (char[30]){83, 101, 101, 109, 115, 32, 121, 111, 117, 32, 104, 97, 118, 101, 32, 109, 105, 115, 115, 101, 100, 32, 97, 32, 99, 111, 109, 109, 97, 33}};
static string s243 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s244 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s245 = {21, (char[21]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 99, 108, 97, 115, 115}};
static string s246 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s247 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s248 = {16, (char[16]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 115, 108, 105, 99, 101, 115}};
static string s249 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s250 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s251 = {61, (char[61]){40, 67, 104, 111, 105, 99, 101, 41, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 102, 111, 114, 32, 116, 121, 112, 101, 115, 32, 111, 117, 116, 115, 105, 100, 101, 32, 111, 102, 32, 112, 114, 111, 99}};
static string s252 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s253 = {66, (char[66]){40, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 41, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 102, 111, 114, 32, 116, 121, 112, 101, 115, 32, 111, 117, 116, 115, 105, 100, 101, 32, 111, 102, 32, 112, 114, 111, 99}};
static string s254 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s255 = {62, (char[62]){40, 85, 110, 107, 110, 111, 119, 110, 41, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 102, 111, 114, 32, 116, 121, 112, 101, 115, 32, 111, 117, 116, 115, 105, 100, 101, 32, 111, 102, 32, 112, 114, 111, 99}};
static string s256 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s257 = {16, (char[16]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 111, 107, 101, 110}};
static string s258 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s259 = {49, (char[49]){76, 97, 110, 103, 117, 97, 103, 101, 32, 100, 111, 101, 115, 110, 39, 116, 32, 115, 117, 112, 112, 111, 114, 116, 32, 110, 101, 103, 97, 116, 105, 118, 101, 32, 110, 117, 109, 98, 101, 114, 115, 32, 121, 101, 116, 32, 108, 111, 108}};
static string s260 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s261 = {65, (char[65]){83, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 104, 101, 114, 101, 32, 98, 101, 99, 97, 117, 115, 101, 32, 116, 104, 105, 115, 32, 115, 104, 111, 117, 108, 100, 32, 103, 101, 116, 32, 99, 97, 117, 103, 104, 116, 32, 105, 110, 32, 116, 111, 107, 101, 110, 105, 122, 97, 116, 105, 111, 110}};
static string s262 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s263 = {27, (char[27]){105, 110, 118, 97, 108, 105, 100, 32, 100, 105, 103, 105, 116, 32, 100, 117, 114, 105, 110, 103, 32, 115, 116, 114, 116, 111, 105}};
static string s264 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s265 = {24, (char[24]){73, 110, 118, 97, 108, 105, 100, 32, 99, 104, 97, 114, 97, 99, 116, 101, 114, 32, 108, 101, 110, 103, 116, 104}};
static string s266 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s267 = {22, (char[22]){85, 110, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100, 32, 101, 115, 99, 97, 112, 101, 58, 32, 39}};
static string s268 = {28, (char[28]){85, 110, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100, 32, 101, 115, 99, 97, 112, 101, 32, 115, 101, 113, 117, 101, 110, 99, 101}};
static string s269 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s270 = {25, (char[25]){85, 110, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100, 32, 99, 104, 97, 114, 97, 99, 116, 101, 114, 58, 32, 39}};
static string s271 = {1, (char[1]){39}};
static string s272 = {28, (char[28]){85, 110, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100, 32, 101, 115, 99, 97, 112, 101, 32, 115, 101, 113, 117, 101, 110, 99, 101}};
static string s273 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s274 = {3, (char[3]){110, 101, 119}};
static string s275 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s276 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s277 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s278 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s279 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s280 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s281 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s282 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s283 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s284 = {32, (char[32]){40, 80, 97, 114, 115, 101, 32, 80, 114, 105, 109, 97, 114, 121, 41, 32, 85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 111, 107, 101, 110}};
static string s285 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s286 = {1, (char[1]){43}};
static string s287 = {1, (char[1]){45}};
static string s288 = {1, (char[1]){42}};
static string s289 = {1, (char[1]){47}};
static string s290 = {1, (char[1]){124}};
static string s291 = {2, (char[2]){124, 124}};
static string s292 = {2, (char[2]){38, 38}};
static string s293 = {1, (char[1]){62}};
static string s294 = {2, (char[2]){62, 61}};
static string s295 = {1, (char[1]){60}};
static string s296 = {2, (char[2]){60, 61}};
static string s297 = {2, (char[2]){61, 61}};
static string s298 = {2, (char[2]){33, 61}};
static string s299 = {1, (char[1]){38}};
static string s300 = {1, (char[1]){61}};
static string s301 = {2, (char[2]){91, 93}};
static string s302 = {1, (char[1]){46}};
static string s303 = {1, (char[1]){33}};
static string s304 = {1, (char[1]){38}};
static string s305 = {2, (char[2]){60, 60}};
static string s306 = {2, (char[2]){62, 62}};
static string s307 = {1, (char[1]){94}};
static string s308 = {1, (char[1]){126}};
static string s309 = {2, (char[2]){43, 61}};
static string s310 = {2, (char[2]){45, 61}};
static string s311 = {2, (char[2]){46, 42}};
static string s312 = {1, (char[1]){37}};
static string s313 = {23, (char[23]){112, 114, 105, 110, 116, 32, 102, 111, 114, 32, 103, 101, 116, 95, 111, 112, 95, 115, 116, 114, 105, 110, 103}};
static string s314 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s315 = {16, (char[16]){85, 110, 107, 110, 111, 119, 110, 32, 79, 112, 101, 114, 97, 116, 111, 114}};
static string s316 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s317 = {18, (char[18]){85, 110, 107, 110, 111, 119, 110, 32, 79, 112, 101, 114, 97, 116, 111, 114, 32, 39}};
static string s318 = {1, (char[1]){39}};
static string s319 = {0, (char[0]){}};
static string s320 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s321 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s322 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s323 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s324 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s325 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s326 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s327 = {16, (char[16]){95, 95, 108, 97, 99, 101, 95, 118, 97, 114, 105, 97, 100, 105, 99, 95}};
static string s328 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s329 = {5, (char[5]){97, 114, 101, 110, 97}};
static string s330 = {41, (char[41]){97, 114, 101, 110, 97, 32, 98, 108, 111, 99, 107, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 97, 116, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108}};
static string s331 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s332 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s333 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s334 = {9, (char[9]){117, 110, 99, 104, 101, 99, 107, 101, 100}};
static string s335 = {45, (char[45]){117, 110, 99, 104, 101, 99, 107, 101, 100, 32, 98, 108, 111, 99, 107, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 97, 116, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108}};
static string s336 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s337 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s338 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s339 = {36, (char[36]){118, 97, 114, 105, 97, 100, 105, 99, 32, 112, 114, 111, 99, 101, 100, 117, 114, 101, 115, 32, 109, 117, 115, 116, 32, 104, 97, 118, 101, 32, 97, 32, 98, 111, 100, 121}};
static string s340 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s341 = {35, (char[35]){87, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 101, 118, 101, 114, 32, 101, 110, 99, 111, 117, 110, 116, 101, 114, 32, 116, 104, 105, 115, 32, 104, 101, 114, 101}};
static string s342 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s343 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s344 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s345 = {50, (char[50]){69, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108, 32, 115, 99, 111, 112, 101}};
static string s346 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s347 = {50, (char[50]){69, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108, 32, 115, 99, 111, 112, 101}};
static string s348 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s349 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s350 = {19, (char[19]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 111, 107, 101, 110, 58, 32, 39}};
static string s351 = {1, (char[1]){39}};
static string s352 = {0, (char[0]){}};
static string s353 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s354 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s355 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s356 = {50, (char[50]){69, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108, 32, 115, 99, 111, 112, 101}};
static string s357 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s358 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s359 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s360 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s361 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s362 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s363 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s364 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s365 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s366 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s367 = {21, (char[21]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 99, 111, 109, 109, 97, 32, 104, 101, 114, 101}};
static string s368 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s369 = {41, (char[41]){104, 97, 110, 100, 108, 101, 32, 116, 104, 101, 32, 111, 116, 104, 101, 114, 32, 107, 105, 110, 100, 115, 32, 111, 102, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s370 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s371 = {19, (char[19]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 111, 107, 101, 110, 58, 32, 39}};
static string s372 = {1, (char[1]){39}};
static string s373 = {0, (char[0]){}};
static string s374 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s375 = {64, (char[64]){91, 69, 82, 82, 79, 82, 93, 58, 32, 85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 67, 108, 111, 115, 101, 32, 67, 117, 114, 108, 121, 32, 66, 114, 97, 99, 107, 101, 116, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108, 32, 115, 99, 111, 112, 101}};
static string s376 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s377 = {45, (char[45]){100, 101, 102, 101, 114, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 97, 116, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108}};
static string s378 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s379 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s380 = {27, (char[27]){109, 97, 108, 102, 111, 114, 109, 101, 100, 32, 105, 110, 99, 108, 117, 100, 101, 32, 100, 105, 114, 101, 99, 116, 105, 118, 101}};
static string s381 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s382 = {26, (char[26]){101, 120, 112, 101, 99, 116, 101, 100, 32, 39, 59, 39, 32, 97, 102, 116, 101, 114, 32, 105, 110, 99, 108, 117, 100, 101}};
static string s383 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s384 = {13, (char[13]){117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114}};
static string s385 = {14, (char[14]){117, 110, 115, 105, 103, 110, 101, 100, 32, 115, 104, 111, 114, 116}};
static string s386 = {12, (char[12]){117, 110, 115, 105, 103, 110, 101, 100, 32, 105, 110, 116}};
static string s387 = {13, (char[13]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103}};
static string s388 = {4, (char[4]){99, 104, 97, 114}};
static string s389 = {5, (char[5]){115, 104, 111, 114, 116}};
static string s390 = {3, (char[3]){105, 110, 116}};
static string s391 = {4, (char[4]){108, 111, 110, 103}};
static string s392 = {4, (char[4]){98, 111, 111, 108}};
static string s393 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s394 = {9, (char[9]){118, 111, 105, 100, 95, 112, 116, 114, 95}};
static string s395 = {5, (char[5]){118, 111, 105, 100, 42}};
static string s396 = {13, (char[13]){85, 78, 75, 78, 79, 87, 78, 32, 84, 89, 80, 69, 32}};
static string s397 = {14, (char[14]){85, 110, 104, 97, 110, 100, 108, 101, 100, 32, 84, 89, 80, 69}};
static string s398 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s399 = {5, (char[5]){95, 112, 116, 114, 95}};
static string s400 = {1, (char[1]){42}};
static string s401 = {13, (char[13]){95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115}};
static string s402 = {4, (char[4]){118, 111, 105, 100}};
static string s403 = {6, (char[6]){95, 100, 97, 114, 114, 95}};
static string s404 = {24, (char[24]){103, 101, 116, 95, 99, 95, 116, 121, 112, 101, 32, 40, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 41}};
static string s405 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s406 = {29, (char[29]){103, 101, 116, 95, 99, 95, 116, 121, 112, 101, 32, 40, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 41}};
static string s407 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s408 = {45, (char[45]){97, 110, 32, 117, 110, 114, 101, 115, 111, 108, 118, 101, 100, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 114, 101, 97, 99, 104, 101, 100, 32, 103, 101, 116, 95, 99, 95, 116, 121, 112, 101}};
static string s409 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s410 = {9, (char[9]){95, 95, 108, 97, 99, 101, 95, 109, 95}};
static string s411 = {2, (char[2]){95, 95}};
static string s412 = {0, (char[0]){}};
static string s413 = {1, (char[1]){47}};
static string s414 = {1, (char[1]){46}};
static string s415 = {2, (char[2]){46, 46}};
static string s416 = {5, (char[5]){46, 108, 97, 99, 101}};
static string s417 = {1, (char[1]){46}};
static string s418 = {4, (char[4]){108, 97, 99, 101}};
static string s419 = {3, (char[3]){115, 116, 100}};
static string s420 = {6, (char[6]){115, 116, 100, 108, 105, 98}};
static string s421 = {3, (char[3]){108, 105, 98}};
static string s422 = {0, (char[0]){}};
static string s423 = {32, (char[32]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 101, 110, 100, 32, 111, 102, 32, 102, 105, 108, 101, 32, 105, 110, 32, 105, 109, 112, 111, 114, 116}};
static string s424 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s425 = {0, (char[0]){}};
static string s426 = {0, (char[0]){}};
static string s427 = {41, (char[41]){69, 120, 112, 101, 99, 116, 101, 100, 32, 109, 111, 100, 117, 108, 101, 32, 110, 97, 109, 101, 32, 111, 114, 32, 112, 97, 116, 104, 32, 97, 102, 116, 101, 114, 32, 105, 109, 112, 111, 114, 116}};
static string s428 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s429 = {2, (char[2]){97, 115}};
static string s430 = {25, (char[25]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 108, 105, 97, 115, 32, 97, 102, 116, 101, 114, 32, 39, 97, 115, 39}};
static string s431 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s432 = {30, (char[30]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 108, 105, 97, 115, 32, 110, 97, 109, 101, 32, 97, 102, 116, 101, 114, 32, 39, 97, 115, 39}};
static string s433 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s434 = {32, (char[32]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 101, 110, 100, 32, 111, 102, 32, 102, 105, 108, 101, 32, 105, 110, 32, 105, 109, 112, 111, 114, 116}};
static string s435 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s436 = {47, (char[47]){67, 97, 110, 110, 111, 116, 32, 99, 111, 109, 98, 105, 110, 101, 32, 39, 97, 115, 39, 32, 97, 108, 105, 97, 115, 32, 119, 105, 116, 104, 32, 115, 101, 108, 101, 99, 116, 105, 118, 101, 32, 105, 109, 112, 111, 114, 116}};
static string s437 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s438 = {0, (char[0]){}};
static string s439 = {32, (char[32]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 101, 110, 100, 32, 111, 102, 32, 102, 105, 108, 101, 32, 105, 110, 32, 105, 109, 112, 111, 114, 116}};
static string s440 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s441 = {42, (char[42]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 115, 121, 109, 98, 111, 108, 32, 110, 97, 109, 101, 32, 105, 110, 32, 115, 101, 108, 101, 99, 116, 105, 118, 101, 32, 105, 109, 112, 111, 114, 116}};
static string s442 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s443 = {25, (char[25]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 59, 39, 32, 97, 102, 116, 101, 114, 32, 105, 109, 112, 111, 114, 116}};
static string s444 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s445 = {39, (char[39]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 44, 39, 32, 111, 114, 32, 39, 59, 39, 32, 105, 110, 32, 115, 101, 108, 101, 99, 116, 105, 118, 101, 32, 105, 109, 112, 111, 114, 116}};
static string s446 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s447 = {44, (char[44]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 59, 39, 32, 111, 114, 32, 39, 58, 39, 32, 97, 102, 116, 101, 114, 32, 105, 109, 112, 111, 114, 116, 32, 109, 111, 100, 117, 108, 101, 32, 110, 97, 109, 101}};
static string s448 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s449 = {21, (char[21]){73, 109, 112, 111, 114, 116, 32, 99, 121, 99, 108, 101, 32, 100, 101, 116, 101, 99, 116, 101, 100}};
static string s450 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s451 = {26, (char[26]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 109, 111, 100, 117, 108, 101, 32, 102, 105, 108, 101}};
static string s452 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s453 = {6, (char[6]){99, 111, 114, 101, 95, 95}};
static string s454 = {0, (char[0]){}};
static string s455 = {21, (char[21]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 109, 111, 100, 117, 108, 101}};
static string s456 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s457 = {4, (char[4]){99, 111, 114, 101}};
static string s458 = {0, (char[0]){}};
static string s459 = {36, (char[36]){83, 121, 109, 98, 111, 108, 32, 110, 111, 116, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 109, 111, 100, 117, 108, 101, 32, 110, 97, 109, 101, 115, 112, 97, 99, 101}};
static string s460 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s461 = {35, (char[35]){83, 121, 109, 98, 111, 108, 32, 110, 111, 116, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 105, 109, 112, 111, 114, 116, 101, 100, 32, 109, 111, 100, 117, 108, 101}};
static string s462 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s463 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s464 = {6, (char[6]){99, 111, 114, 101, 95, 95}};
static string s465 = {4, (char[4]){109, 97, 105, 110}};
static string s466 = {4, (char[4]){116, 114, 117, 101}};
static string s467 = {5, (char[5]){102, 97, 108, 115, 101}};
static string s468 = {6, (char[6]){99, 111, 114, 101, 95, 95}};
static string s469 = {4, (char[4]){109, 97, 105, 110}};
static string s470 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s471 = {4, (char[4]){99, 111, 114, 101}};
static string s472 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s473 = {4, (char[4]){99, 111, 114, 101}};
static string s474 = {24, (char[24]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 99, 111, 114, 101, 46, 108, 97, 99, 101}};
static string s475 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s476 = {19, (char[19]){85, 110, 107, 110, 111, 119, 110, 32, 116, 121, 112, 101, 32, 110, 97, 109, 101, 32, 39}};
static string s477 = {1, (char[1]){39}};
static string s478 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s479 = {6, (char[6]){99, 97, 108, 108, 111, 99}};
static string s480 = {6, (char[6]){109, 97, 108, 108, 111, 99}};
static string s481 = {6, (char[6]){115, 105, 122, 101, 111, 102}};
static string s482 = {12, (char[12]){97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100}};
static string s483 = {10, (char[10]){97, 114, 114, 97, 121, 95, 102, 114, 101, 101}};
static string s484 = {12, (char[12]){97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101}};
static string s485 = {12, (char[12]){97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116}};
static string s486 = {9, (char[9]){97, 114, 114, 97, 121, 95, 110, 101, 119}};
static string s487 = {10, (char[10]){97, 114, 114, 97, 121, 95, 115, 105, 122, 101}};
static string s488 = {15, (char[15]){97, 114, 114, 97, 121, 95, 116, 121, 112, 101, 95, 115, 105, 122, 101}};
static string s489 = {7, (char[7]){114, 101, 108, 101, 97, 115, 101}};
static string s490 = {56, (char[56]){72, 97, 110, 100, 108, 101, 32, 111, 116, 104, 101, 114, 32, 116, 121, 112, 101, 115, 32, 40, 109, 97, 121, 98, 101, 63, 41, 40, 116, 104, 105, 115, 32, 99, 111, 117, 108, 100, 32, 97, 108, 115, 111, 32, 98, 101, 32, 97, 110, 32, 101, 114, 114, 111, 114, 41}};
static string s491 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s492 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s493 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s494 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s495 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s496 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s497 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s498 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s499 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s500 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s501 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s502 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s503 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s504 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s505 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s506 = {68, (char[68]){84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 97, 115, 32, 97, 112, 112, 101, 97, 114, 101, 100, 32, 119, 105, 116, 104, 111, 117, 116, 32, 98, 101, 105, 110, 103, 32, 114, 101, 115, 111, 108, 118, 101, 100, 44, 32, 115, 111, 109, 101, 116, 104, 105, 110, 103, 32, 105, 115, 32, 119, 114, 111, 110, 103}};
static string s507 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s508 = {80, (char[80]){84, 104, 101, 32, 115, 116, 114, 117, 99, 116, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 98, 101, 32, 109, 97, 114, 107, 101, 100, 32, 97, 115, 32, 97, 32, 99, 104, 111, 105, 99, 101, 32, 98, 101, 102, 111, 114, 101, 32, 101, 110, 116, 101, 114, 105, 110, 103, 32, 116, 104, 105, 115, 32, 112, 114, 111, 99, 101, 100, 117, 114, 101}};
static string s509 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s510 = {48, (char[48]){67, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 104, 97, 118, 101, 32, 111, 110, 108, 121, 32, 111, 110, 101, 32, 118, 97, 108, 117, 101}};
static string s511 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s512 = {73, (char[73]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 116, 121, 112, 101, 32, 115, 112, 101, 99, 105, 102, 105, 101, 100, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110}};
static string s513 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s514 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s515 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s516 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s517 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s518 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s519 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s520 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s521 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s522 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s523 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s524 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s525 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s526 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s527 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s528 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s529 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s530 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s531 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s532 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s533 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s534 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s535 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s536 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s537 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s538 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s539 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s540 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s541 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s542 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s543 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s544 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s545 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s546 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s547 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s548 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s549 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s550 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s551 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s552 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s553 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s554 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s555 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s556 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s557 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s558 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s559 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s560 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s561 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s562 = {41, (char[41]){84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 105, 110, 32, 99, 104, 101, 99, 107, 95, 116, 121, 112, 101, 115}};
static string s563 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s564 = {29, (char[29]){117, 110, 104, 97, 110, 100, 108, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 104, 101, 99, 107, 95, 116, 121, 112, 101, 115}};
static string s565 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s566 = {40, (char[40]){67, 97, 110, 110, 111, 116, 32, 112, 114, 111, 118, 105, 100, 101, 32, 97, 32, 110, 117, 108, 108, 32, 97, 114, 114, 97, 121, 32, 116, 111, 32, 97, 114, 114, 97, 121, 95, 103, 101, 116}};
static string s567 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s568 = {27, (char[27]){105, 110, 118, 97, 108, 105, 100, 32, 105, 110, 100, 101, 120, 32, 102, 111, 114, 32, 97, 114, 114, 97, 121, 95, 103, 101, 116}};
static string s569 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s570 = {0, (char[0]){}};
static string s571 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s572 = {0, (char[0]){}};
static string s573 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s574 = {0, (char[0]){}};
static string s575 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s576 = {0, (char[0]){}};
static string s577 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s578 = {0, (char[0]){}};
static string s579 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s580 = {0, (char[0]){}};
static string s581 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s582 = {0, (char[0]){}};
static string s583 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s584 = {0, (char[0]){}};
static string s585 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s586 = {0, (char[0]){}};
static string s587 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s588 = {0, (char[0]){}};
static string s589 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s590 = {0, (char[0]){}};
static string s591 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s592 = {0, (char[0]){}};
static string s593 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s594 = {0, (char[0]){}};
static string s595 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s596 = {38, (char[38]){67, 97, 110, 32, 111, 110, 108, 121, 32, 115, 117, 112, 112, 108, 121, 32, 103, 101, 110, 101, 114, 105, 99, 32, 102, 117, 110, 99, 116, 105, 111, 110, 115, 32, 104, 101, 114, 101}};
static string s597 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s598 = {0, (char[0]){}};
static string s599 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s600 = {0, (char[0]){}};
static string s601 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s602 = {0, (char[0]){}};
static string s603 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s604 = {0, (char[0]){}};
static string s605 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s606 = {0, (char[0]){}};
static string s607 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s608 = {0, (char[0]){}};
static string s609 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s610 = {0, (char[0]){}};
static string s611 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s612 = {0, (char[0]){}};
static string s613 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s614 = {0, (char[0]){}};
static string s615 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s616 = {0, (char[0]){}};
static string s617 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s618 = {0, (char[0]){}};
static string s619 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s620 = {0, (char[0]){}};
static string s621 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s622 = {0, (char[0]){}};
static string s623 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s624 = {0, (char[0]){}};
static string s625 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s626 = {0, (char[0]){}};
static string s627 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s628 = {0, (char[0]){}};
static string s629 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s630 = {69, (char[69]){84, 79, 68, 79, 58, 32, 78, 101, 101, 100, 32, 116, 111, 32, 115, 111, 114, 116, 32, 111, 117, 116, 32, 103, 101, 110, 101, 114, 105, 99, 115, 32, 119, 104, 101, 110, 32, 116, 104, 101, 32, 112, 114, 111, 99, 32, 100, 101, 99, 108, 32, 104, 97, 115, 32, 100, 101, 102, 97, 117, 108, 116, 32, 118, 97, 108, 117, 101, 115}};
static string s631 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s632 = {0, (char[0]){}};
static string s633 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s634 = {37, (char[37]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 105, 110, 102, 101, 114, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116}};
static string s635 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s636 = {1, (char[1]){95}};
static string s637 = {1, (char[1]){95}};
static string s638 = {0, (char[0]){}};
static string s639 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s640 = {0, (char[0]){}};
static string s641 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s642 = {0, (char[0]){}};
static string s643 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s644 = {0, (char[0]){}};
static string s645 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s646 = {0, (char[0]){}};
static string s647 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s648 = {51, (char[51]){116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 32, 109, 117, 115, 116, 32, 97, 108, 114, 101, 97, 100, 121, 32, 98, 101, 32, 114, 101, 115, 111, 108, 118, 101, 100, 32, 98, 121, 32, 116, 104, 105, 115, 32, 112, 111, 105, 110, 116}};
static string s649 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s650 = {0, (char[0]){}};
static string s651 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s652 = {0, (char[0]){}};
static string s653 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s654 = {0, (char[0]){}};
static string s655 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s656 = {0, (char[0]){}};
static string s657 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s658 = {0, (char[0]){}};
static string s659 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s660 = {0, (char[0]){}};
static string s661 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s662 = {0, (char[0]){}};
static string s663 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s664 = {0, (char[0]){}};
static string s665 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s666 = {0, (char[0]){}};
static string s667 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s668 = {0, (char[0]){}};
static string s669 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s670 = {0, (char[0]){}};
static string s671 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s672 = {40, (char[40]){83, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 99, 97, 108, 108, 101, 100, 32, 119, 105, 116, 104, 32, 110, 111, 110, 32, 80, 114, 111, 99, 32, 116, 121, 112, 101, 115}};
static string s673 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s674 = {4, (char[4]){95, 116, 97, 103}};
static string s675 = {6, (char[6]){108, 101, 110, 103, 116, 104}};
static string s676 = {3, (char[3]){112, 116, 114}};
static string s677 = {16, (char[16]){112, 111, 105, 110, 116, 101, 114, 32, 105, 110, 100, 101, 120, 105, 110, 103}};
static string s678 = {20, (char[20]){100, 105, 114, 101, 99, 116, 32, 99, 104, 111, 105, 99, 101, 32, 97, 99, 99, 101, 115, 115}};
static string s679 = {23, (char[23]){114, 97, 119, 32, 112, 111, 105, 110, 116, 101, 114, 32, 100, 101, 114, 101, 102, 101, 114, 101, 110, 99, 101}};
static string s680 = {45, (char[45]){105, 110, 116, 101, 114, 110, 97, 108, 32, 101, 114, 114, 111, 114, 58, 32, 117, 110, 99, 104, 101, 99, 107, 101, 100, 32, 99, 104, 101, 99, 107, 32, 119, 105, 116, 104, 111, 117, 116, 32, 116, 111, 107, 101, 110}};
static string s681 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s682 = {19, (char[19]){32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 117, 110, 99, 104, 101, 99, 107, 101, 100}};
static string s683 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s684 = {23, (char[23]){114, 97, 119, 32, 112, 111, 105, 110, 116, 101, 114, 32, 100, 101, 114, 101, 102, 101, 114, 101, 110, 99, 101}};
static string s685 = {20, (char[20]){100, 105, 114, 101, 99, 116, 32, 99, 104, 111, 105, 99, 101, 32, 97, 99, 99, 101, 115, 115}};
static string s686 = {56, (char[56]){112, 111, 105, 110, 116, 101, 114, 32, 99, 111, 109, 112, 97, 114, 105, 115, 111, 110, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 109, 97, 116, 99, 104, 105, 110, 103, 32, 42, 84, 32, 111, 112, 101, 114, 97, 110, 100, 115, 32, 111, 114, 32, 122, 101, 114, 111}};
static string s687 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s688 = {18, (char[18]){112, 111, 105, 110, 116, 101, 114, 32, 97, 114, 105, 116, 104, 109, 101, 116, 105, 99}};
static string s689 = {4, (char[4]){116, 114, 117, 101}};
static string s690 = {5, (char[5]){102, 97, 108, 115, 101}};
static string s691 = {6, (char[6]){99, 97, 108, 108, 111, 99}};
static string s692 = {6, (char[6]){109, 97, 108, 108, 111, 99}};
static string s693 = {17, (char[17]){109, 97, 110, 117, 97, 108, 32, 97, 108, 108, 111, 99, 97, 116, 105, 111, 110}};
static string s694 = {7, (char[7]){114, 101, 108, 101, 97, 115, 101}};
static string s695 = {39, (char[39]){114, 101, 108, 101, 97, 115, 101, 32, 101, 120, 112, 101, 99, 116, 115, 32, 101, 120, 97, 99, 116, 108, 121, 32, 111, 110, 101, 32, 42, 84, 32, 97, 114, 103, 117, 109, 101, 110, 116}};
static string s696 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s697 = {27, (char[27]){114, 101, 108, 101, 97, 115, 101, 32, 101, 120, 112, 101, 99, 116, 115, 32, 97, 32, 42, 84, 32, 104, 97, 110, 100, 108, 101}};
static string s698 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s699 = {34, (char[34]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 112, 114, 111, 99, 32, 40, 108, 111, 111, 107, 117, 112, 95, 110, 97, 109, 101, 41, 10}};
static string s700 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s701 = {25, (char[25]){99, 97, 108, 108, 105, 110, 103, 32, 64, 101, 120, 116, 101, 114, 110, 32, 112, 114, 111, 99, 101, 100, 117, 114, 101}};
static string s702 = {48, (char[48]){84, 111, 111, 32, 102, 101, 119, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s703 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s704 = {49, (char[49]){84, 111, 111, 32, 109, 97, 110, 121, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s705 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s706 = {51, (char[51]){115, 97, 102, 101, 32, 98, 111, 114, 114, 111, 119, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 97, 110, 32, 108, 118, 97, 108, 117, 101, 32, 114, 111, 111, 116, 101, 100, 32, 105, 110, 32, 97, 32, 118, 97, 114, 105, 97, 98, 108, 101}};
static string s707 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s708 = {63, (char[63]){98, 111, 114, 114, 111, 119, 105, 110, 103, 32, 116, 104, 114, 111, 117, 103, 104, 32, 112, 111, 105, 110, 116, 101, 114, 115, 32, 111, 114, 32, 100, 121, 110, 97, 109, 105, 99, 32, 97, 114, 114, 97, 121, 115, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 117, 110, 99, 104, 101, 99, 107, 101, 100}};
static string s709 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s710 = {19, (char[19]){110, 101, 119, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 97, 32, 116, 121, 112, 101}};
static string s711 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s712 = {39, (char[39]){99, 97, 110, 110, 111, 116, 32, 97, 108, 108, 111, 99, 97, 116, 101, 32, 112, 114, 111, 99, 101, 100, 117, 114, 101, 32, 116, 121, 112, 101, 32, 119, 105, 116, 104, 32, 110, 101, 119}};
static string s713 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s714 = {38, (char[38]){110, 101, 119, 32, 111, 102, 32, 97, 114, 114, 97, 121, 32, 116, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 121, 101, 116}};
static string s715 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s716 = {42, (char[42]){110, 101, 119, 32, 111, 102, 32, 100, 121, 110, 97, 109, 105, 99, 32, 97, 114, 114, 97, 121, 32, 116, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 115, 117, 112, 112, 111, 114, 116, 101, 100}};
static string s717 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s718 = {36, (char[36]){71, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s719 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s720 = {28, (char[28]){110, 101, 119, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 97, 32, 99, 111, 110, 99, 114, 101, 116, 101, 32, 116, 121, 112, 101}};
static string s721 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s722 = {25, (char[25]){105, 110, 116, 101, 103, 101, 114, 32, 99, 97, 115, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101}};
static string s723 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s724 = {12, (char[12]){112, 111, 105, 110, 116, 101, 114, 32, 99, 97, 115, 116}};
static string s725 = {16, (char[16]){110, 111, 110, 45, 105, 110, 116, 101, 103, 101, 114, 32, 99, 97, 115, 116}};
static string s726 = {23, (char[23]){114, 97, 119, 32, 112, 111, 105, 110, 116, 101, 114, 32, 100, 101, 114, 101, 102, 101, 114, 101, 110, 99, 101}};
static string s727 = {19, (char[19]){105, 110, 100, 101, 120, 32, 111, 117, 116, 32, 111, 102, 32, 98, 111, 117, 110, 100, 115}};
static string s728 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s729 = {19, (char[19]){105, 110, 100, 101, 120, 32, 111, 117, 116, 32, 111, 102, 32, 98, 111, 117, 110, 100, 115}};
static string s730 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s731 = {16, (char[16]){112, 111, 105, 110, 116, 101, 114, 32, 105, 110, 100, 101, 120, 105, 110, 103}};
static string s732 = {36, (char[36]){71, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s733 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s734 = {42, (char[42]){116, 111, 111, 32, 109, 97, 110, 121, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 115, 116, 114, 117, 99, 116, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114}};
static string s735 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s736 = {22, (char[22]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 112, 111, 105, 110, 116, 101, 114, 115}};
static string s737 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s738 = {18, (char[18]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 112, 114, 111, 99}};
static string s739 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s740 = {19, (char[19]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 97, 114, 114, 97, 121}};
static string s741 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s742 = {28, (char[28]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 100, 121, 110, 97, 109, 105, 99, 32, 97, 114, 114, 97, 121, 115}};
static string s743 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s744 = {20, (char[20]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 99, 104, 111, 105, 99, 101}};
static string s745 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s746 = {27, (char[27]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s747 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s748 = {20, (char[20]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 99, 117, 115, 116, 111, 109}};
static string s749 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s750 = {23, (char[23]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110}};
static string s751 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s752 = {69, (char[69]){67, 117, 115, 116, 111, 109, 32, 84, 121, 112, 101, 32, 68, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 115, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 118, 97, 114, 105, 97, 98, 108, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 115}};
static string s753 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s754 = {36, (char[36]){71, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s755 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s756 = {21, (char[21]){84, 121, 112, 101, 32, 105, 110, 102, 101, 114, 101, 110, 99, 101, 32, 102, 97, 105, 108, 101, 100}};
static string s757 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s758 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s759 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s760 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s761 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s762 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s763 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s764 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s765 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s766 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s767 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s768 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s769 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s770 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s771 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s772 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s773 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s774 = {73, (char[73]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32}};
static string s775 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s776 = {73, (char[73]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32}};
static string s777 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s778 = {70, (char[70]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32}};
static string s779 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s780 = {71, (char[71]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32}};
static string s781 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s782 = {79, (char[79]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32}};
static string s783 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s784 = {72, (char[72]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 32}};
static string s785 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s786 = {77, (char[77]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 32}};
static string s787 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s788 = {72, (char[72]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 32}};
static string s789 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s790 = {56, (char[56]){116, 121, 112, 101, 32, 105, 110, 32, 109, 97, 116, 99, 104, 32, 115, 117, 98, 106, 101, 99, 116, 32, 104, 97, 115, 32, 110, 111, 116, 32, 98, 101, 101, 110, 32, 114, 101, 115, 111, 108, 118, 101, 100, 32, 115, 117, 99, 99, 101, 115, 115, 102, 117, 108, 108, 121}};
static string s791 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s792 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s793 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s794 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s795 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s796 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s797 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s798 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s799 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s800 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s801 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s802 = {21, (char[21]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 104, 111, 105, 99, 101}};
static string s803 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s804 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s805 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s806 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s807 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s808 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s809 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s810 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s811 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s812 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s813 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s814 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s815 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s816 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s817 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s818 = {51, (char[51]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 32, 40, 110, 111, 116, 32, 97, 32, 116, 121, 112, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 41}};
static string s819 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s820 = {51, (char[51]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 32, 40, 110, 111, 116, 32, 97, 32, 116, 121, 112, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 41}};
static string s821 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s822 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s823 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s824 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s825 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s826 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s827 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s828 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s829 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s830 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s831 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s832 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s833 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s834 = {21, (char[21]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 104, 111, 105, 99, 101}};
static string s835 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s836 = {27, (char[27]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 32, 104, 101, 114, 101}};
static string s837 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s838 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s839 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s840 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s841 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s842 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s843 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s844 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s845 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s846 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s847 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s848 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s849 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s850 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s851 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s852 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s853 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s854 = {11, (char[11]){95, 95, 66, 85, 73, 76, 84, 73, 78, 95, 95}};
static string s855 = {27, (char[27]){85, 110, 100, 101, 102, 105, 110, 101, 100, 32, 84, 121, 112, 101, 32, 105, 110, 32, 77, 97, 116, 99, 104, 32, 97, 114, 109}};
static string s856 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s857 = {27, (char[27]){85, 110, 100, 101, 102, 105, 110, 101, 100, 32, 84, 121, 112, 101, 32, 105, 110, 32, 77, 97, 116, 99, 104, 32, 97, 114, 109}};
static string s858 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s859 = {53, (char[53]){82, 101, 115, 101, 114, 118, 101, 95, 83, 116, 97, 116, 101, 109, 101, 110, 116, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 112, 114, 101, 115, 101, 110, 116, 32, 105, 110, 32, 97, 32, 102, 111, 114, 32, 105, 110, 105, 116}};
static string s860 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s861 = {44, (char[44]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s862 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s863 = {41, (char[41]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s864 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s865 = {42, (char[42]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s866 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s867 = {50, (char[50]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s868 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s869 = {43, (char[43]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s870 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s871 = {48, (char[48]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s872 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s873 = {0, (char[0]){}};
static string s874 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s875 = {0, (char[0]){}};
static string s876 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s877 = {58, (char[58]){77, 97, 116, 99, 104, 32, 97, 114, 109, 32, 100, 111, 101, 115, 32, 110, 111, 116, 32, 110, 97, 109, 101, 32, 97, 32, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s878 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s879 = {52, (char[52]){77, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 101, 120, 104, 97, 117, 115, 116, 105, 118, 101, 32, 102, 111, 114, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s880 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s881 = {42, (char[42]){109, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 100, 111, 32, 110, 111, 116, 32, 109, 97, 116, 99, 104, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 102, 105, 101, 108, 100, 115}};
static string s882 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s883 = {84, (char[84]){77, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 101, 120, 104, 97, 117, 115, 116, 105, 118, 101, 44, 32, 110, 101, 101, 100, 115, 32, 116, 111, 32, 99, 111, 118, 101, 114, 32, 97, 108, 108, 32, 97, 114, 109, 115, 32, 111, 102, 32, 116, 104, 101, 32, 117, 110, 100, 101, 114, 108, 121, 105, 110, 103, 32, 67, 104, 111, 105, 99, 101, 32, 84, 121, 112, 101}};
static string s884 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s885 = {39, (char[39]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 97, 114, 109, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 100, 101, 102, 105, 110, 105, 116, 105, 111, 110}};
static string s886 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s887 = {34, (char[34]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 112, 114, 111, 99, 32, 40, 108, 111, 111, 107, 117, 112, 95, 110, 97, 109, 101, 41, 10}};
static string s888 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s889 = {2, (char[2]){46, 47}};
static string s890 = {1, (char[1]){58}};
static string s891 = {1, (char[1]){58}};
static string s892 = {28, (char[28]){58, 32, 87, 65, 82, 78, 73, 78, 71, 58, 32, 114, 101, 115, 117, 108, 116, 32, 102, 111, 114, 32, 99, 97, 108, 108, 32, 39}};
static string s893 = {13, (char[13]){39, 32, 105, 115, 32, 110, 111, 116, 32, 117, 115, 101, 100}};
static string s894 = {79, (char[79]){82, 101, 115, 101, 114, 118, 101, 95, 83, 116, 97, 116, 101, 109, 101, 110, 116, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 112, 114, 101, 115, 101, 110, 116, 32, 105, 110, 32, 116, 104, 101, 32, 98, 108, 111, 99, 107, 110, 111, 100, 101, 32, 100, 117, 114, 105, 110, 103, 32, 115, 116, 97, 116, 105, 99, 32, 97, 110, 97, 108, 121, 115, 105, 115}};
static string s895 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s896 = {0, (char[0]){}};
static string s897 = {0, (char[0]){}};
static string s898 = {2, (char[2]){117, 56}};
static string s899 = {3, (char[3]){117, 49, 54}};
static string s900 = {3, (char[3]){117, 51, 50}};
static string s901 = {3, (char[3]){117, 54, 52}};
static string s902 = {2, (char[2]){105, 56}};
static string s903 = {3, (char[3]){105, 49, 54}};
static string s904 = {3, (char[3]){105, 51, 50}};
static string s905 = {3, (char[3]){105, 54, 52}};
static string s906 = {4, (char[4]){98, 111, 111, 108}};
static string s907 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s908 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s909 = {2, (char[2]){117, 56}};
static string s910 = {3, (char[3]){117, 49, 54}};
static string s911 = {3, (char[3]){117, 51, 50}};
static string s912 = {3, (char[3]){117, 54, 52}};
static string s913 = {2, (char[2]){105, 56}};
static string s914 = {3, (char[3]){105, 49, 54}};
static string s915 = {3, (char[3]){105, 51, 50}};
static string s916 = {3, (char[3]){105, 54, 52}};
static string s917 = {4, (char[4]){98, 111, 111, 108}};
static string s918 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s919 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s920 = {34, (char[34]){85, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s921 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s922 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s923 = {26, (char[26]){118, 97, 114, 105, 97, 100, 105, 99, 32, 112, 114, 111, 99, 32, 116, 121, 112, 101, 32, 109, 105, 115, 115, 105, 110, 103}};
static string s924 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s925 = {57, (char[57]){84, 111, 111, 32, 102, 101, 119, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s926 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s927 = {38, (char[38]){118, 97, 114, 105, 97, 100, 105, 99, 32, 103, 101, 110, 101, 114, 97, 116, 101, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 109, 105, 115, 115, 105, 110, 103}};
static string s928 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s929 = {38, (char[38]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 105, 110, 102, 101, 114, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s930 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s931 = {20, (char[20]){85, 110, 107, 110, 111, 119, 110, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101}};
static string s932 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s933 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s934 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s935 = {47, (char[47]){87, 114, 111, 110, 103, 32, 110, 117, 109, 98, 101, 114, 32, 111, 102, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 102, 111, 114, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101}};
static string s936 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s937 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s938 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s939 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s940 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s941 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s942 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s943 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s944 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s945 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s946 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s947 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s948 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s949 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s950 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s951 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s952 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s953 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s954 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s955 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s956 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s957 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s958 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s959 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s960 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s961 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s962 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s963 = {61, (char[61]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115}};
static string s964 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s965 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32}};
static string s966 = {2, (char[2]){59, 10}};
static string s967 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s968 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s969 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32}};
static string s970 = {2, (char[2]){59, 10}};
static string s971 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s972 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s973 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s974 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s975 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s976 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s977 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s978 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s979 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s980 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s981 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s982 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s983 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s984 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s985 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s986 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s987 = {7, (char[7]){115, 116, 114, 117, 99, 116, 32}};
static string s988 = {3, (char[3]){32, 123, 10}};
static string s989 = {10, (char[10]){105, 110, 116, 32, 95, 116, 97, 103, 59, 10}};
static string s990 = {8, (char[8]){117, 110, 105, 111, 110, 32, 123, 10}};
static string s991 = {2, (char[2]){32, 95}};
static string s992 = {2, (char[2]){59, 10}};
static string s993 = {3, (char[3]){125, 59, 10}};
static string s994 = {3, (char[3]){125, 59, 10}};
static string s995 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s996 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s997 = {7, (char[7]){115, 116, 114, 117, 99, 116, 32}};
static string s998 = {3, (char[3]){32, 123, 10}};
static string s999 = {2, (char[2]){59, 10}};
static string s1000 = {3, (char[3]){125, 59, 10}};
static string s1001 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s1002 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1003 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s1004 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1005 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 101, 110, 117, 109, 32, 123, 10}};
static string s1006 = {14, (char[14]){32, 32, 32, 102, 97, 108, 115, 101, 32, 61, 32, 48, 44, 10}};
static string s1007 = {12, (char[12]){32, 32, 32, 116, 114, 117, 101, 32, 61, 32, 49, 10}};
static string s1008 = {10, (char[10]){125, 32, 95, 95, 66, 111, 111, 108, 59, 10}};
static string s1009 = {15, (char[15]){35, 100, 101, 102, 105, 110, 101, 32, 78, 85, 76, 76, 32, 48, 10}};
static string s1010 = {20, (char[20]){35, 100, 101, 102, 105, 110, 101, 32, 98, 111, 111, 108, 32, 95, 95, 66, 111, 111, 108, 10}};
static string s1011 = {20, (char[20]){35, 100, 101, 102, 105, 110, 101, 32, 102, 97, 108, 115, 101, 32, 102, 97, 108, 115, 101, 10}};
static string s1012 = {18, (char[18]){35, 100, 101, 102, 105, 110, 101, 32, 116, 114, 117, 101, 32, 116, 114, 117, 101, 10}};
static string s1013 = {17, (char[17]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32, 123, 10}};
static string s1014 = {29, (char[29]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 100, 97, 116, 97, 59, 10}};
static string s1015 = {29, (char[29]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 109, 101, 116, 97, 59, 10}};
static string s1016 = {17, (char[17]){125, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 59, 10}};
static string s1017 = {15, (char[15]){118, 111, 105, 100, 32, 95, 115, 116, 97, 114, 116, 40, 41, 59, 10}};
static string s1018 = {4, (char[4]){109, 97, 105, 110}};
static string s1019 = {16, (char[16]){118, 111, 105, 100, 32, 95, 108, 97, 99, 101, 95, 109, 97, 105, 110, 40}};
static string s1020 = {12, (char[12]){9, 95, 108, 97, 99, 101, 95, 109, 97, 105, 110, 40}};
static string s1021 = {4, (char[4]){97, 114, 103, 118}};
static string s1022 = {6, (char[6]){99, 104, 97, 114, 42, 42}};
static string s1023 = {2, (char[2]){44, 32}};
static string s1024 = {2, (char[2]){44, 32}};
static string s1025 = {3, (char[3]){41, 59, 10}};
static string s1026 = {2, (char[2]){59, 10}};
static string s1027 = {5, (char[5]){118, 111, 105, 100, 32}};
static string s1028 = {2, (char[2]){44, 32}};
static string s1029 = {2, (char[2]){44, 32}};
static string s1030 = {2, (char[2]){42, 32}};
static string s1031 = {19, (char[19]){44, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s1032 = {3, (char[3]){41, 59, 10}};
static string s1033 = {14, (char[14]){115, 116, 97, 116, 105, 99, 32, 115, 116, 114, 105, 110, 103, 32}};
static string s1034 = {4, (char[4]){32, 61, 32, 123}};
static string s1035 = {8, (char[8]){44, 32, 40, 99, 104, 97, 114, 91}};
static string s1036 = {3, (char[3]){93, 41, 123}};
static string s1037 = {2, (char[2]){44, 32}};
static string s1038 = {4, (char[4]){125, 125, 59, 10}};
static string s1039 = {34, (char[34]){105, 110, 116, 32, 109, 97, 105, 110, 40, 105, 110, 116, 32, 97, 114, 103, 99, 44, 32, 99, 104, 97, 114, 42, 42, 32, 97, 114, 103, 118, 41, 32, 123, 10}};
static string s1040 = {3, (char[3]){125, 10, 10}};
static string s1041 = {2, (char[2]){99, 99}};
static string s1042 = {8, (char[8]){45, 115, 116, 100, 61, 99, 57, 57}};
static string s1043 = {12, (char[12]){45, 102, 110, 111, 45, 98, 117, 105, 108, 116, 105, 110}};
static string s1044 = {5, (char[5]){45, 103, 103, 100, 98}};
static string s1045 = {2, (char[2]){45, 111}};
static string s1046 = {2, (char[2]){99, 99}};
static string s1047 = {4, (char[4]){32, 32, 32, 32}};
static string s1048 = {6, (char[6]){101, 120, 116, 101, 114, 110}};
static string s1049 = {6, (char[6]){115, 116, 97, 116, 105, 99}};
static string s1050 = {5, (char[5]){99, 111, 110, 115, 116}};
static string s1051 = {0, (char[0]){}};
static string s1052 = {65, (char[65]){85, 110, 107, 110, 111, 119, 110, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 32, 115, 117, 112, 112, 108, 105, 101, 100, 32, 104, 101, 114, 101, 32, 40, 116, 104, 105, 115, 32, 115, 104, 111, 117, 108, 100, 32, 104, 97, 118, 101, 32, 102, 97, 105, 108, 101, 100, 32, 101, 97, 114, 108, 105, 101, 114, 41}};
static string s1053 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1054 = {45, (char[45]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 115, 95, 101, 114, 114, 40, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 115, 41, 32, 123, 10}};
static string s1055 = {25, (char[25]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 110, 32, 61, 32, 48, 59, 10}};
static string s1056 = {37, (char[37]){32, 32, 32, 32, 119, 104, 105, 108, 101, 32, 40, 115, 91, 110, 93, 32, 33, 61, 32, 48, 41, 32, 123, 32, 110, 32, 61, 32, 110, 32, 43, 32, 49, 59, 32, 125, 10}};
static string s1057 = {47, (char[47]){32, 32, 32, 32, 40, 118, 111, 105, 100, 41, 119, 114, 105, 116, 101, 40, 50, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114, 42, 41, 115, 44, 32, 40, 105, 110, 116, 41, 110, 41, 59, 10}};
static string s1058 = {2, (char[2]){125, 10}};
static string s1059 = {40, (char[40]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 95, 105, 110, 116, 95, 101, 114, 114, 40, 105, 110, 116, 32, 118, 41, 32, 123, 10}};
static string s1060 = {18, (char[18]){32, 32, 32, 32, 99, 104, 97, 114, 32, 98, 117, 102, 91, 50, 52, 93, 59, 10}};
static string s1061 = {15, (char[15]){32, 32, 32, 32, 105, 110, 116, 32, 110, 32, 61, 32, 48, 59, 10}};
static string s1062 = {68, (char[68]){32, 32, 32, 32, 105, 102, 32, 40, 118, 32, 61, 61, 32, 48, 41, 32, 123, 32, 40, 118, 111, 105, 100, 41, 119, 114, 105, 116, 101, 40, 50, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114, 42, 41, 34, 48, 34, 44, 32, 49, 41, 59, 32, 114, 101, 116, 117, 114, 110, 59, 32, 125, 10}};
static string s1063 = {70, (char[70]){32, 32, 32, 32, 105, 102, 32, 40, 118, 32, 60, 32, 48, 41, 32, 123, 32, 40, 118, 111, 105, 100, 41, 119, 114, 105, 116, 101, 40, 50, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114, 42, 41, 34, 45, 34, 44, 32, 49, 41, 59, 32, 118, 32, 61, 32, 48, 32, 45, 32, 118, 59, 32, 125, 10}};
static string s1064 = {78, (char[78]){32, 32, 32, 32, 119, 104, 105, 108, 101, 32, 40, 118, 32, 62, 32, 48, 41, 32, 123, 32, 98, 117, 102, 91, 110, 93, 32, 61, 32, 40, 99, 104, 97, 114, 41, 40, 39, 48, 39, 32, 43, 32, 40, 118, 32, 37, 32, 49, 48, 41, 41, 59, 32, 118, 32, 61, 32, 118, 32, 47, 32, 49, 48, 59, 32, 110, 32, 61, 32, 110, 32, 43, 32, 49, 59, 32, 125, 10}};
static string s1065 = {77, (char[77]){32, 32, 32, 32, 119, 104, 105, 108, 101, 32, 40, 110, 32, 62, 32, 48, 41, 32, 123, 32, 110, 32, 61, 32, 110, 32, 45, 32, 49, 59, 32, 40, 118, 111, 105, 100, 41, 119, 114, 105, 116, 101, 40, 50, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114, 42, 41, 38, 98, 117, 102, 91, 110, 93, 44, 32, 49, 41, 59, 32, 125, 10}};
static string s1066 = {2, (char[2]){125, 10}};
static string s1067 = {98, (char[98]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 107, 105, 110, 100, 44, 32, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 105, 108, 101, 44, 32, 105, 110, 116, 32, 108, 105, 110, 101, 41, 32, 95, 95, 97, 116, 116, 114, 105, 98, 117, 116, 101, 95, 95, 40, 40, 110, 111, 114, 101, 116, 117, 114, 110, 41, 41, 59, 10}};
static string s1068 = {73, (char[73]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 107, 105, 110, 100, 44, 32, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 105, 108, 101, 44, 32, 105, 110, 116, 32, 108, 105, 110, 101, 41, 32, 123, 10}};
static string s1069 = {40, (char[40]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 115, 95, 101, 114, 114, 40, 34, 114, 117, 110, 116, 105, 109, 101, 32, 112, 97, 110, 105, 99, 58, 32, 34, 41, 59, 10}};
static string s1070 = {27, (char[27]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 115, 95, 101, 114, 114, 40, 107, 105, 110, 100, 41, 59, 10}};
static string s1071 = {29, (char[29]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 115, 95, 101, 114, 114, 40, 34, 32, 97, 116, 32, 34, 41, 59, 10}};
static string s1072 = {27, (char[27]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 115, 95, 101, 114, 114, 40, 102, 105, 108, 101, 41, 59, 10}};
static string s1073 = {26, (char[26]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 115, 95, 101, 114, 114, 40, 34, 58, 34, 41, 59, 10}};
static string s1074 = {30, (char[30]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 95, 105, 110, 116, 95, 101, 114, 114, 40, 108, 105, 110, 101, 41, 59, 10}};
static string s1075 = {27, (char[27]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 117, 116, 115, 95, 101, 114, 114, 40, 34, 92, 110, 34, 41, 59, 10}};
static string s1076 = {15, (char[15]){32, 32, 32, 32, 101, 120, 105, 116, 40, 49, 48, 49, 41, 59, 10}};
static string s1077 = {29, (char[29]){32, 32, 32, 32, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 117, 110, 114, 101, 97, 99, 104, 97, 98, 108, 101, 40, 41, 59, 10}};
static string s1078 = {2, (char[2]){125, 10}};
static string s1079 = {32, (char[32]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 66, 79, 82, 82, 79, 87, 32, 49, 85, 76, 76, 10}};
static string s1080 = {30, (char[30]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 72, 69, 65, 80, 32, 50, 85, 76, 76, 10}};
static string s1081 = {31, (char[31]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 65, 82, 69, 78, 65, 32, 51, 85, 76, 76, 10}};
static string s1082 = {29, (char[29]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 82, 65, 87, 32, 52, 85, 76, 76, 10}};
static string s1083 = {52, (char[52]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 111, 117, 110, 116, 101, 114, 32, 61, 32, 48, 59, 10}};
static string s1084 = {47, (char[47]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114, 42, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 97, 99, 116, 105, 118, 101, 32, 61, 32, 48, 59, 10}};
static string s1085 = {48, (char[48]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 32, 61, 32, 48, 59, 10}};
static string s1086 = {53, (char[53]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 101, 110, 116, 101, 114, 40, 118, 111, 105, 100, 41, 32, 123, 10}};
static string s1087 = {52, (char[52]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 32, 61, 32, 43, 43, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 111, 117, 110, 116, 101, 114, 59, 10}};
static string s1088 = {34, (char[34]){32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 32, 62, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 41, 32, 123, 10}};
static string s1089 = {87, (char[87]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 110, 101, 119, 99, 97, 112, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 32, 61, 61, 32, 48, 32, 63, 32, 54, 52, 32, 58, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 32, 42, 32, 50, 59, 10}};
static string s1090 = {48, (char[48]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 110, 101, 119, 99, 97, 112, 32, 60, 61, 32, 105, 100, 41, 32, 123, 32, 110, 101, 119, 99, 97, 112, 32, 61, 32, 105, 100, 32, 43, 32, 49, 54, 59, 32, 125, 10}};
static string s1091 = {96, (char[96]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114, 42, 32, 112, 32, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114, 42, 41, 114, 101, 97, 108, 108, 111, 99, 40, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 97, 99, 116, 105, 118, 101, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 110, 101, 119, 99, 97, 112, 41, 59, 10}};
static string s1092 = {75, (char[75]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 112, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 97, 108, 108, 111, 99, 97, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 34, 44, 32, 34, 60, 114, 117, 110, 116, 105, 109, 101, 62, 34, 44, 32, 48, 41, 59, 32, 125, 10}};
static string s1093 = {85, (char[85]){32, 32, 32, 32, 32, 32, 32, 32, 109, 101, 109, 115, 101, 116, 40, 112, 32, 43, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 44, 32, 48, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 40, 110, 101, 119, 99, 97, 112, 32, 45, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 41, 41, 59, 10}};
static string s1094 = {33, (char[33]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 97, 99, 116, 105, 118, 101, 32, 61, 32, 112, 59, 10}};
static string s1095 = {35, (char[35]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 32, 61, 32, 110, 101, 119, 99, 97, 112, 59, 10}};
static string s1096 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1097 = {33, (char[33]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 97, 99, 116, 105, 118, 101, 91, 105, 100, 93, 32, 61, 32, 49, 59, 10}};
static string s1098 = {15, (char[15]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 105, 100, 59, 10}};
static string s1099 = {2, (char[2]){125, 10}};
static string s1100 = {55, (char[55]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 101, 120, 105, 116, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 41, 32, 123, 10}};
static string s1101 = {74, (char[74]){32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 32, 62, 32, 48, 32, 38, 38, 32, 105, 100, 32, 60, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 97, 99, 116, 105, 118, 101, 91, 105, 100, 93, 32, 61, 32, 48, 59, 32, 125, 10}};
static string s1102 = {2, (char[2]){125, 10}};
static string s1103 = {59, (char[59]){115, 116, 97, 116, 105, 99, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 105, 115, 95, 97, 99, 116, 105, 118, 101, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 41, 32, 123, 10}};
static string s1104 = {31, (char[31]){32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 32, 61, 61, 32, 48, 41, 32, 123, 32, 114, 101, 116, 117, 114, 110, 32, 49, 59, 32, 125, 10}};
static string s1105 = {66, (char[66]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 105, 100, 32, 60, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 99, 97, 112, 32, 38, 38, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 97, 99, 116, 105, 118, 101, 91, 105, 100, 93, 32, 33, 61, 32, 48, 59, 10}};
static string s1106 = {2, (char[2]){125, 10}};
static string s1107 = {17, (char[17]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32, 123, 10}};
static string s1108 = {19, (char[19]){32, 32, 32, 32, 118, 111, 105, 100, 42, 32, 112, 97, 121, 108, 111, 97, 100, 59, 10}};
static string s1109 = {35, (char[35]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 59, 10}};
static string s1110 = {30, (char[30]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 111, 119, 110, 101, 114, 59, 10}};
static string s1111 = {34, (char[34]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 110, 101, 120, 116, 95, 102, 114, 101, 101, 59, 10}};
static string s1112 = {15, (char[15]){125, 32, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 59, 10}};
static string s1113 = {38, (char[38]){115, 116, 97, 116, 105, 99, 32, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 42, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 32, 61, 32, 48, 59, 10}};
static string s1114 = {49, (char[49]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 111, 117, 110, 116, 32, 61, 32, 48, 59, 10}};
static string s1115 = {47, (char[47]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 97, 112, 32, 61, 32, 48, 59, 10}};
static string s1116 = {48, (char[48]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 102, 114, 101, 101, 95, 104, 101, 97, 100, 32, 61, 32, 48, 59, 10}};
static string s1117 = {17, (char[17]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32, 123, 10}};
static string s1118 = {31, (char[31]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 42, 32, 115, 108, 111, 116, 115, 59, 10}};
static string s1119 = {30, (char[30]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 99, 111, 117, 110, 116, 59, 10}};
static string s1120 = {28, (char[28]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 99, 97, 112, 59, 10}};
static string s1121 = {26, (char[26]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114, 32, 97, 99, 116, 105, 118, 101, 59, 10}};
static string s1122 = {16, (char[16]){125, 32, 95, 95, 76, 97, 99, 101, 95, 65, 114, 101, 110, 97, 59, 10}};
static string s1123 = {40, (char[40]){115, 116, 97, 116, 105, 99, 32, 95, 95, 76, 97, 99, 101, 95, 65, 114, 101, 110, 97, 42, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 32, 61, 32, 48, 59, 10}};
static string s1124 = {50, (char[50]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 111, 117, 110, 116, 32, 61, 32, 48, 59, 10}};
static string s1125 = {48, (char[48]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 97, 112, 32, 61, 32, 48, 59, 10}};
static string s1126 = {52, (char[52]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 99, 117, 114, 114, 101, 110, 116, 95, 97, 114, 101, 110, 97, 32, 61, 32, 48, 59, 10}};
static string s1127 = {53, (char[53]){115, 116, 97, 116, 105, 99, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 101, 110, 116, 101, 114, 40, 118, 111, 105, 100, 41, 32, 123, 10}};
static string s1128 = {52, (char[52]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 111, 117, 110, 116, 32, 43, 32, 49, 59, 10}};
static string s1129 = {34, (char[34]){32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 32, 62, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 97, 112, 41, 32, 123, 10}};
static string s1130 = {87, (char[87]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 110, 101, 119, 99, 97, 112, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 97, 112, 32, 61, 61, 32, 48, 32, 63, 32, 49, 54, 32, 58, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 97, 112, 32, 42, 32, 50, 59, 10}};
static string s1131 = {47, (char[47]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 110, 101, 119, 99, 97, 112, 32, 60, 61, 32, 105, 100, 41, 32, 123, 32, 110, 101, 119, 99, 97, 112, 32, 61, 32, 105, 100, 32, 43, 32, 56, 59, 32, 125, 10}};
static string s1132 = {114, (char[114]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 76, 97, 99, 101, 95, 65, 114, 101, 110, 97, 42, 32, 110, 97, 32, 61, 32, 40, 95, 95, 76, 97, 99, 101, 95, 65, 114, 101, 110, 97, 42, 41, 114, 101, 97, 108, 108, 111, 99, 40, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 40, 110, 101, 119, 99, 97, 112, 32, 42, 32, 115, 105, 122, 101, 111, 102, 40, 95, 95, 76, 97, 99, 101, 95, 65, 114, 101, 110, 97, 41, 41, 41, 59, 10}};
static string s1133 = {76, (char[76]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 110, 97, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 97, 108, 108, 111, 99, 97, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 34, 44, 32, 34, 60, 114, 117, 110, 116, 105, 109, 101, 62, 34, 44, 32, 48, 41, 59, 32, 125, 10}};
static string s1134 = {111, (char[111]){32, 32, 32, 32, 32, 32, 32, 32, 109, 101, 109, 115, 101, 116, 40, 110, 97, 32, 43, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 97, 112, 44, 32, 48, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 40, 40, 110, 101, 119, 99, 97, 112, 32, 45, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 97, 112, 41, 32, 42, 32, 115, 105, 122, 101, 111, 102, 40, 95, 95, 76, 97, 99, 101, 95, 65, 114, 101, 110, 97, 41, 41, 41, 59, 10}};
static string s1135 = {28, (char[28]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 32, 61, 32, 110, 97, 59, 10}};
static string s1136 = {35, (char[35]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 97, 112, 32, 61, 32, 110, 101, 119, 99, 97, 112, 59, 10}};
static string s1137 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1138 = {29, (char[29]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 111, 117, 110, 116, 32, 61, 32, 105, 100, 59, 10}};
static string s1139 = {33, (char[33]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 105, 100, 93, 46, 115, 108, 111, 116, 115, 32, 61, 32, 48, 59, 10}};
static string s1140 = {33, (char[33]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 105, 100, 93, 46, 99, 111, 117, 110, 116, 32, 61, 32, 48, 59, 10}};
static string s1141 = {31, (char[31]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 105, 100, 93, 46, 99, 97, 112, 32, 61, 32, 48, 59, 10}};
static string s1142 = {34, (char[34]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 105, 100, 93, 46, 97, 99, 116, 105, 118, 101, 32, 61, 32, 49, 59, 10}};
static string s1143 = {31, (char[31]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 99, 117, 114, 114, 101, 110, 116, 95, 97, 114, 101, 110, 97, 32, 61, 32, 105, 100, 59, 10}};
static string s1144 = {15, (char[15]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 105, 100, 59, 10}};
static string s1145 = {2, (char[2]){125, 10}};
static string s1146 = {80, (char[80]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 101, 120, 105, 116, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 44, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 112, 114, 101, 118, 41, 32, 123, 10}};
static string s1147 = {75, (char[75]){32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 32, 61, 61, 32, 48, 32, 124, 124, 32, 105, 100, 32, 62, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 111, 117, 110, 116, 32, 124, 124, 32, 33, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 105, 100, 93, 46, 97, 99, 116, 105, 118, 101, 41, 32, 123, 10}};
static string s1148 = {63, (char[63]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 118, 97, 108, 105, 100, 32, 97, 114, 101, 110, 97, 32, 114, 101, 108, 101, 97, 115, 101, 34, 44, 32, 34, 60, 114, 117, 110, 116, 105, 109, 101, 62, 34, 44, 32, 48, 41, 59, 10}};
static string s1149 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1150 = {42, (char[42]){32, 32, 32, 32, 95, 95, 76, 97, 99, 101, 95, 65, 114, 101, 110, 97, 42, 32, 97, 32, 61, 32, 38, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 105, 100, 93, 59, 10}};
static string s1151 = {56, (char[56]){32, 32, 32, 32, 102, 111, 114, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 32, 61, 32, 48, 59, 32, 105, 32, 60, 32, 97, 45, 62, 99, 111, 117, 110, 116, 59, 32, 105, 43, 43, 41, 32, 123, 10}};
static string s1152 = {46, (char[46]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 120, 32, 61, 32, 97, 45, 62, 115, 108, 111, 116, 115, 91, 105, 93, 59, 10}};
static string s1153 = {84, (char[84]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 120, 32, 62, 32, 48, 32, 38, 38, 32, 105, 100, 120, 32, 60, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 111, 117, 110, 116, 32, 38, 38, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 111, 119, 110, 101, 114, 32, 61, 61, 32, 105, 100, 41, 32, 123, 10}};
static string s1154 = {85, (char[85]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 112, 97, 121, 108, 111, 97, 100, 32, 33, 61, 32, 48, 41, 32, 123, 32, 102, 114, 101, 101, 40, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 112, 97, 121, 108, 111, 97, 100, 41, 59, 32, 125, 10}};
static string s1155 = {43, (char[43]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 112, 97, 121, 108, 111, 97, 100, 32, 61, 32, 48, 59, 10}};
static string s1156 = {77, (char[77]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 32, 43, 32, 49, 59, 10}};
static string s1157 = {60, (char[60]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 110, 101, 120, 116, 95, 102, 114, 101, 101, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 102, 114, 101, 101, 95, 104, 101, 97, 100, 59, 10}};
static string s1158 = {36, (char[36]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 102, 114, 101, 101, 95, 104, 101, 97, 100, 32, 61, 32, 105, 100, 120, 59, 10}};
static string s1159 = {10, (char[10]){32, 32, 32, 32, 32, 32, 32, 32, 125, 10}};
static string s1160 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1161 = {20, (char[20]){32, 32, 32, 32, 102, 114, 101, 101, 40, 97, 45, 62, 115, 108, 111, 116, 115, 41, 59, 10}};
static string s1162 = {18, (char[18]){32, 32, 32, 32, 97, 45, 62, 115, 108, 111, 116, 115, 32, 61, 32, 48, 59, 10}};
static string s1163 = {18, (char[18]){32, 32, 32, 32, 97, 45, 62, 99, 111, 117, 110, 116, 32, 61, 32, 48, 59, 10}};
static string s1164 = {16, (char[16]){32, 32, 32, 32, 97, 45, 62, 99, 97, 112, 32, 61, 32, 48, 59, 10}};
static string s1165 = {19, (char[19]){32, 32, 32, 32, 97, 45, 62, 97, 99, 116, 105, 118, 101, 32, 61, 32, 48, 59, 10}};
static string s1166 = {33, (char[33]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 99, 117, 114, 114, 101, 110, 116, 95, 97, 114, 101, 110, 97, 32, 61, 32, 112, 114, 101, 118, 59, 10}};
static string s1167 = {2, (char[2]){125, 10}};
static string s1168 = {92, (char[92]){115, 116, 97, 116, 105, 99, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 95, 95, 108, 97, 99, 101, 95, 104, 101, 97, 112, 95, 110, 101, 119, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 115, 105, 122, 101, 44, 32, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 105, 108, 101, 44, 32, 105, 110, 116, 32, 108, 105, 110, 101, 41, 32, 123, 10}};
static string s1169 = {32, (char[32]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 120, 32, 61, 32, 48, 59, 10}};
static string s1170 = {33, (char[33]){32, 32, 32, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 102, 114, 101, 101, 95, 104, 101, 97, 100, 32, 33, 61, 32, 48, 41, 32, 123, 10}};
static string s1171 = {32, (char[32]){32, 32, 32, 32, 32, 32, 32, 32, 105, 100, 120, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 102, 114, 101, 101, 95, 104, 101, 97, 100, 59, 10}};
static string s1172 = {56, (char[56]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 102, 114, 101, 101, 95, 104, 101, 97, 100, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 110, 101, 120, 116, 95, 102, 114, 101, 101, 59, 10}};
static string s1173 = {41, (char[41]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 110, 101, 120, 116, 95, 102, 114, 101, 101, 32, 61, 32, 48, 59, 10}};
static string s1174 = {13, (char[13]){32, 32, 32, 32, 125, 32, 101, 108, 115, 101, 32, 123, 10}};
static string s1175 = {37, (char[37]){32, 32, 32, 32, 32, 32, 32, 32, 105, 100, 120, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 111, 117, 110, 116, 32, 43, 32, 49, 59, 10}};
static string s1176 = {38, (char[38]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 120, 32, 62, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 97, 112, 41, 32, 123, 10}};
static string s1177 = {89, (char[89]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 110, 101, 119, 99, 97, 112, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 97, 112, 32, 61, 61, 32, 48, 32, 63, 32, 54, 52, 32, 58, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 97, 112, 32, 42, 32, 50, 59, 10}};
static string s1178 = {54, (char[54]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 110, 101, 119, 99, 97, 112, 32, 60, 61, 32, 105, 100, 120, 41, 32, 123, 32, 110, 101, 119, 99, 97, 112, 32, 61, 32, 105, 100, 120, 32, 43, 32, 49, 54, 59, 32, 125, 10}};
static string s1179 = {114, (char[114]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 42, 32, 110, 115, 32, 61, 32, 40, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 42, 41, 114, 101, 97, 108, 108, 111, 99, 40, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 40, 110, 101, 119, 99, 97, 112, 32, 42, 32, 115, 105, 122, 101, 111, 102, 40, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 41, 41, 41, 59, 10}};
static string s1180 = {76, (char[76]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 110, 115, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 97, 108, 108, 111, 99, 97, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1181 = {112, (char[112]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 109, 101, 109, 115, 101, 116, 40, 110, 115, 32, 43, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 97, 112, 44, 32, 48, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 40, 40, 110, 101, 119, 99, 97, 112, 32, 45, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 97, 112, 41, 32, 42, 32, 115, 105, 122, 101, 111, 102, 40, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 41, 41, 41, 59, 10}};
static string s1182 = {31, (char[31]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 32, 61, 32, 110, 115, 59, 10}};
static string s1183 = {38, (char[38]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 97, 112, 32, 61, 32, 110, 101, 119, 99, 97, 112, 59, 10}};
static string s1184 = {46, (char[46]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 32, 61, 32, 49, 59, 10}};
static string s1185 = {10, (char[10]){32, 32, 32, 32, 32, 32, 32, 32, 125, 10}};
static string s1186 = {33, (char[33]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 111, 117, 110, 116, 32, 61, 32, 105, 100, 120, 59, 10}};
static string s1187 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1188 = {52, (char[52]){32, 32, 32, 32, 118, 111, 105, 100, 42, 32, 112, 97, 121, 108, 111, 97, 100, 32, 61, 32, 99, 97, 108, 108, 111, 99, 40, 49, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 115, 105, 122, 101, 41, 59, 10}};
static string s1189 = {73, (char[73]){32, 32, 32, 32, 105, 102, 32, 40, 112, 97, 121, 108, 111, 97, 100, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 97, 108, 108, 111, 99, 97, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1190 = {41, (char[41]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 112, 97, 121, 108, 111, 97, 100, 32, 61, 32, 112, 97, 121, 108, 111, 97, 100, 59, 10}};
static string s1191 = {34, (char[34]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 111, 119, 110, 101, 114, 32, 61, 32, 48, 59, 10}};
static string s1192 = {48, (char[48]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 107, 105, 110, 100, 32, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 72, 69, 65, 80, 59, 10}};
static string s1193 = {129, (char[129]){32, 32, 32, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 99, 117, 114, 114, 101, 110, 116, 95, 97, 114, 101, 110, 97, 32, 33, 61, 32, 48, 32, 38, 38, 32, 95, 95, 108, 97, 99, 101, 95, 99, 117, 114, 114, 101, 110, 116, 95, 97, 114, 101, 110, 97, 32, 60, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 111, 117, 110, 116, 32, 38, 38, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 95, 95, 108, 97, 99, 101, 95, 99, 117, 114, 114, 101, 110, 116, 95, 97, 114, 101, 110, 97, 93, 46, 97, 99, 116, 105, 118, 101, 41, 32, 123, 10}};
static string s1194 = {38, (char[38]){32, 32, 32, 32, 32, 32, 32, 32, 111, 119, 110, 101, 114, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 99, 117, 114, 114, 101, 110, 116, 95, 97, 114, 101, 110, 97, 59, 10}};
static string s1195 = {34, (char[34]){32, 32, 32, 32, 32, 32, 32, 32, 107, 105, 110, 100, 32, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 65, 82, 69, 78, 65, 59, 10}};
static string s1196 = {50, (char[50]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 76, 97, 99, 101, 95, 65, 114, 101, 110, 97, 42, 32, 97, 114, 32, 61, 32, 38, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 111, 119, 110, 101, 114, 93, 59, 10}};
static string s1197 = {36, (char[36]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 97, 114, 45, 62, 99, 111, 117, 110, 116, 32, 62, 61, 32, 97, 114, 45, 62, 99, 97, 112, 41, 32, 123, 10}};
static string s1198 = {73, (char[73]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 110, 101, 119, 99, 97, 112, 32, 61, 32, 97, 114, 45, 62, 99, 97, 112, 32, 61, 61, 32, 48, 32, 63, 32, 49, 54, 32, 58, 32, 97, 114, 45, 62, 99, 97, 112, 32, 42, 32, 50, 59, 10}};
static string s1199 = {65, (char[65]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 110, 101, 119, 99, 97, 112, 32, 60, 61, 32, 97, 114, 45, 62, 99, 111, 117, 110, 116, 41, 32, 123, 32, 110, 101, 119, 99, 97, 112, 32, 61, 32, 97, 114, 45, 62, 99, 111, 117, 110, 116, 32, 43, 32, 56, 59, 32, 125, 10}};
static string s1200 = {132, (char[132]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 42, 32, 110, 115, 32, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 42, 41, 114, 101, 97, 108, 108, 111, 99, 40, 97, 114, 45, 62, 115, 108, 111, 116, 115, 44, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 40, 110, 101, 119, 99, 97, 112, 32, 42, 32, 115, 105, 122, 101, 111, 102, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 41, 41, 59, 10}};
static string s1201 = {76, (char[76]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 110, 115, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 97, 108, 108, 111, 99, 97, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1202 = {28, (char[28]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 97, 114, 45, 62, 115, 108, 111, 116, 115, 32, 61, 32, 110, 115, 59, 10}};
static string s1203 = {30, (char[30]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 97, 114, 45, 62, 99, 97, 112, 32, 61, 32, 110, 101, 119, 99, 97, 112, 59, 10}};
static string s1204 = {10, (char[10]){32, 32, 32, 32, 32, 32, 32, 32, 125, 10}};
static string s1205 = {36, (char[36]){32, 32, 32, 32, 32, 32, 32, 32, 97, 114, 45, 62, 115, 108, 111, 116, 115, 91, 97, 114, 45, 62, 99, 111, 117, 110, 116, 93, 32, 61, 32, 105, 100, 120, 59, 10}};
static string s1206 = {35, (char[35]){32, 32, 32, 32, 32, 32, 32, 32, 97, 114, 45, 62, 99, 111, 117, 110, 116, 32, 61, 32, 97, 114, 45, 62, 99, 111, 117, 110, 116, 32, 43, 32, 49, 59, 10}};
static string s1207 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1208 = {37, (char[37]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 111, 119, 110, 101, 114, 32, 61, 32, 111, 119, 110, 101, 114, 59, 10}};
static string s1209 = {59, (char[59]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 103, 101, 110, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 59, 10}};
static string s1210 = {21, (char[21]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 104, 59, 10}};
static string s1211 = {18, (char[18]){32, 32, 32, 32, 104, 46, 100, 97, 116, 97, 32, 61, 32, 105, 100, 120, 59, 10}};
static string s1212 = {32, (char[32]){32, 32, 32, 32, 104, 46, 109, 101, 116, 97, 32, 61, 32, 107, 105, 110, 100, 32, 124, 32, 40, 103, 101, 110, 32, 60, 60, 32, 51, 41, 59, 10}};
static string s1213 = {14, (char[14]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 104, 59, 10}};
static string s1214 = {2, (char[2]){125, 10}};
static string s1215 = {61, (char[61]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 42, 32, 95, 95, 108, 97, 99, 101, 95, 104, 101, 97, 112, 95, 112, 97, 121, 108, 111, 97, 100, 95, 102, 111, 114, 95, 105, 110, 105, 116, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 104, 41, 32, 123, 10}};
static string s1216 = {37, (char[37]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 120, 32, 61, 32, 104, 46, 100, 97, 116, 97, 59, 10}};
static string s1217 = {59, (char[59]){32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 120, 32, 61, 61, 32, 48, 32, 124, 124, 32, 105, 100, 120, 32, 62, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 111, 117, 110, 116, 41, 32, 123, 32, 114, 101, 116, 117, 114, 110, 32, 48, 59, 32, 125, 10}};
static string s1218 = {38, (char[38]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 46, 112, 97, 121, 108, 111, 97, 100, 59, 10}};
static string s1219 = {2, (char[2]){125, 10}};
static string s1220 = {80, (char[80]){115, 116, 97, 116, 105, 99, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 95, 95, 108, 97, 99, 101, 95, 109, 97, 107, 101, 95, 98, 111, 114, 114, 111, 119, 40, 118, 111, 105, 100, 42, 32, 97, 100, 100, 114, 44, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 115, 99, 111, 112, 101, 41, 32, 123, 10}};
static string s1221 = {21, (char[21]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 104, 59, 10}};
static string s1222 = {54, (char[54]){32, 32, 32, 32, 104, 46, 100, 97, 116, 97, 32, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 97, 100, 100, 114, 59, 10}};
static string s1223 = {48, (char[48]){32, 32, 32, 32, 104, 46, 109, 101, 116, 97, 32, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 66, 79, 82, 82, 79, 87, 32, 124, 32, 40, 115, 99, 111, 112, 101, 32, 60, 60, 32, 51, 41, 59, 10}};
static string s1224 = {14, (char[14]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 104, 59, 10}};
static string s1225 = {2, (char[2]){125, 10}};
static string s1226 = {51, (char[51]){115, 116, 97, 116, 105, 99, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 95, 95, 108, 97, 99, 101, 95, 109, 97, 107, 101, 95, 114, 97, 119, 40, 118, 111, 105, 100, 42, 32, 97, 100, 100, 114, 41, 32, 123, 10}};
static string s1227 = {21, (char[21]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 104, 59, 10}};
static string s1228 = {54, (char[54]){32, 32, 32, 32, 104, 46, 100, 97, 116, 97, 32, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 97, 100, 100, 114, 59, 10}};
static string s1229 = {30, (char[30]){32, 32, 32, 32, 104, 46, 109, 101, 116, 97, 32, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 82, 65, 87, 59, 10}};
static string s1230 = {14, (char[14]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 104, 59, 10}};
static string s1231 = {2, (char[2]){125, 10}};
static string s1232 = {48, (char[48]){115, 116, 97, 116, 105, 99, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 112, 116, 114, 95, 105, 115, 95, 110, 105, 108, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 104, 41, 32, 123, 10}};
static string s1233 = {24, (char[24]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 104, 46, 100, 97, 116, 97, 32, 61, 61, 32, 48, 59, 10}};
static string s1234 = {2, (char[2]){125, 10}};
static string s1235 = {61, (char[61]){115, 116, 97, 116, 105, 99, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 112, 116, 114, 95, 101, 113, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 97, 44, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 98, 41, 32, 123, 10}};
static string s1236 = {49, (char[49]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 97, 46, 100, 97, 116, 97, 32, 61, 61, 32, 98, 46, 100, 97, 116, 97, 32, 38, 38, 32, 97, 46, 109, 101, 116, 97, 32, 61, 61, 32, 98, 46, 109, 101, 116, 97, 59, 10}};
static string s1237 = {2, (char[2]){125, 10}};
static string s1238 = {55, (char[55]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 42, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 104, 41, 32, 123, 10}};
static string s1239 = {45, (char[45]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 107, 105, 110, 100, 32, 61, 32, 104, 46, 109, 101, 116, 97, 32, 38, 32, 55, 85, 76, 76, 59, 10}};
static string s1240 = {65, (char[65]){32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 72, 69, 65, 80, 32, 124, 124, 32, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 65, 82, 69, 78, 65, 41, 32, 123, 10}};
static string s1241 = {41, (char[41]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 120, 32, 61, 32, 104, 46, 100, 97, 116, 97, 59, 10}};
static string s1242 = {63, (char[63]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 120, 32, 61, 61, 32, 48, 32, 124, 124, 32, 105, 100, 120, 32, 62, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 111, 117, 110, 116, 41, 32, 123, 32, 114, 101, 116, 117, 114, 110, 32, 48, 59, 32, 125, 10}};
static string s1243 = {48, (char[48]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 42, 32, 115, 108, 111, 116, 32, 61, 32, 38, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 59, 10}};
static string s1244 = {163, (char[163]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 65, 82, 69, 78, 65, 41, 32, 123, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 111, 119, 32, 61, 32, 115, 108, 111, 116, 45, 62, 111, 119, 110, 101, 114, 59, 32, 105, 102, 32, 40, 111, 119, 32, 61, 61, 32, 48, 32, 124, 124, 32, 111, 119, 32, 62, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 111, 117, 110, 116, 32, 124, 124, 32, 33, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 111, 119, 93, 46, 97, 99, 116, 105, 118, 101, 41, 32, 123, 32, 114, 101, 116, 117, 114, 110, 32, 48, 59, 32, 125, 32, 125, 10}};
static string s1245 = {46, (char[46]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 103, 101, 110, 32, 61, 32, 104, 46, 109, 101, 116, 97, 32, 62, 62, 32, 51, 59, 10}};
static string s1246 = {73, (char[73]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 115, 108, 111, 116, 45, 62, 112, 97, 121, 108, 111, 97, 100, 32, 61, 61, 32, 48, 32, 124, 124, 32, 115, 108, 111, 116, 45, 62, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 32, 33, 61, 32, 103, 101, 110, 41, 32, 123, 32, 114, 101, 116, 117, 114, 110, 32, 48, 59, 32, 125, 10}};
static string s1247 = {30, (char[30]){32, 32, 32, 32, 32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 115, 108, 111, 116, 45, 62, 112, 97, 121, 108, 111, 97, 100, 59, 10}};
static string s1248 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1249 = {41, (char[41]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 40, 118, 111, 105, 100, 42, 41, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 104, 46, 100, 97, 116, 97, 59, 10}};
static string s1250 = {2, (char[2]){125, 10}};
static string s1251 = {80, (char[80]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 42, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 100, 101, 114, 101, 102, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 104, 44, 32, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 105, 108, 101, 44, 32, 105, 110, 116, 32, 108, 105, 110, 101, 41, 32, 123, 10}};
static string s1252 = {45, (char[45]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 107, 105, 110, 100, 32, 61, 32, 104, 46, 109, 101, 116, 97, 32, 38, 32, 55, 85, 76, 76, 59, 10}};
static string s1253 = {79, (char[79]){32, 32, 32, 32, 105, 102, 32, 40, 104, 46, 100, 97, 116, 97, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 110, 117, 108, 108, 32, 112, 111, 105, 110, 116, 101, 114, 32, 100, 101, 114, 101, 102, 101, 114, 101, 110, 99, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1254 = {38, (char[38]){32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 66, 79, 82, 82, 79, 87, 41, 32, 123, 10}};
static string s1255 = {48, (char[48]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 115, 99, 111, 112, 101, 32, 61, 32, 104, 46, 109, 101, 116, 97, 32, 62, 62, 32, 51, 59, 10}};
static string s1256 = {106, (char[106]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 33, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 105, 115, 95, 97, 99, 116, 105, 118, 101, 40, 115, 99, 111, 112, 101, 41, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 115, 116, 97, 108, 101, 32, 98, 111, 114, 114, 111, 119, 32, 40, 115, 99, 111, 112, 101, 32, 101, 120, 112, 105, 114, 101, 100, 41, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1257 = {45, (char[45]){32, 32, 32, 32, 32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 40, 118, 111, 105, 100, 42, 41, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 41, 104, 46, 100, 97, 116, 97, 59, 10}};
static string s1258 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1259 = {65, (char[65]){32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 72, 69, 65, 80, 32, 124, 124, 32, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 65, 82, 69, 78, 65, 41, 32, 123, 10}};
static string s1260 = {41, (char[41]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 120, 32, 61, 32, 104, 46, 100, 97, 116, 97, 59, 10}};
static string s1261 = {95, (char[95]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 120, 32, 61, 61, 32, 48, 32, 124, 124, 32, 105, 100, 120, 32, 62, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 111, 117, 110, 116, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 115, 116, 97, 108, 101, 32, 104, 97, 110, 100, 108, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1262 = {48, (char[48]){32, 32, 32, 32, 32, 32, 32, 32, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 42, 32, 115, 108, 111, 116, 32, 61, 32, 38, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 59, 10}};
static string s1263 = {41, (char[41]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 65, 82, 69, 78, 65, 41, 32, 123, 10}};
static string s1264 = {49, (char[49]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 111, 119, 32, 61, 32, 115, 108, 111, 116, 45, 62, 111, 119, 110, 101, 114, 59, 10}};
static string s1265 = {129, (char[129]){32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 111, 119, 32, 61, 61, 32, 48, 32, 124, 124, 32, 111, 119, 32, 62, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 99, 111, 117, 110, 116, 32, 124, 124, 32, 33, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 115, 91, 111, 119, 93, 46, 97, 99, 116, 105, 118, 101, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 97, 114, 101, 110, 97, 32, 114, 101, 108, 101, 97, 115, 101, 100, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1266 = {10, (char[10]){32, 32, 32, 32, 32, 32, 32, 32, 125, 10}};
static string s1267 = {46, (char[46]){32, 32, 32, 32, 32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 103, 101, 110, 32, 61, 32, 104, 46, 109, 101, 116, 97, 32, 62, 62, 32, 51, 59, 10}};
static string s1268 = {105, (char[105]){32, 32, 32, 32, 32, 32, 32, 32, 105, 102, 32, 40, 115, 108, 111, 116, 45, 62, 112, 97, 121, 108, 111, 97, 100, 32, 61, 61, 32, 48, 32, 124, 124, 32, 115, 108, 111, 116, 45, 62, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 32, 33, 61, 32, 103, 101, 110, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 115, 116, 97, 108, 101, 32, 104, 97, 110, 100, 108, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1269 = {30, (char[30]){32, 32, 32, 32, 32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 115, 108, 111, 116, 45, 62, 112, 97, 121, 108, 111, 97, 100, 59, 10}};
static string s1270 = {6, (char[6]){32, 32, 32, 32, 125, 10}};
static string s1271 = {97, (char[97]){32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 82, 65, 87, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 114, 97, 119, 32, 112, 111, 105, 110, 116, 101, 114, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 117, 110, 99, 104, 101, 99, 107, 101, 100, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1272 = {49, (char[49]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 118, 97, 108, 105, 100, 32, 112, 111, 105, 110, 116, 101, 114, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 10}};
static string s1273 = {14, (char[14]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 48, 59, 10}};
static string s1274 = {2, (char[2]){125, 10}};
static string s1275 = {78, (char[78]){115, 116, 97, 116, 105, 99, 32, 118, 111, 105, 100, 32, 95, 95, 108, 97, 99, 101, 95, 112, 116, 114, 95, 114, 101, 108, 101, 97, 115, 101, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 104, 44, 32, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 105, 108, 101, 44, 32, 105, 110, 116, 32, 108, 105, 110, 101, 41, 32, 123, 10}};
static string s1276 = {45, (char[45]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 107, 105, 110, 100, 32, 61, 32, 104, 46, 109, 101, 116, 97, 32, 38, 32, 55, 85, 76, 76, 59, 10}};
static string s1277 = {70, (char[70]){32, 32, 32, 32, 105, 102, 32, 40, 104, 46, 100, 97, 116, 97, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 118, 97, 108, 105, 100, 32, 114, 101, 108, 101, 97, 115, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1278 = {101, (char[101]){32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 66, 79, 82, 82, 79, 87, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 99, 97, 110, 110, 111, 116, 32, 114, 101, 108, 101, 97, 115, 101, 32, 98, 111, 114, 114, 111, 119, 101, 100, 32, 112, 111, 105, 110, 116, 101, 114, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1279 = {93, (char[93]){32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 82, 65, 87, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 99, 97, 110, 110, 111, 116, 32, 114, 101, 108, 101, 97, 115, 101, 32, 114, 97, 119, 32, 112, 111, 105, 110, 116, 101, 114, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1280 = {96, (char[96]){32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 61, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 65, 82, 69, 78, 65, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 99, 97, 110, 110, 111, 116, 32, 114, 101, 108, 101, 97, 115, 101, 32, 97, 114, 101, 110, 97, 32, 111, 98, 106, 101, 99, 116, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1281 = {94, (char[94]){32, 32, 32, 32, 105, 102, 32, 40, 107, 105, 110, 100, 32, 33, 61, 32, 95, 95, 76, 65, 67, 69, 95, 75, 73, 78, 68, 95, 72, 69, 65, 80, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 99, 97, 110, 110, 111, 116, 32, 114, 101, 108, 101, 97, 115, 101, 32, 116, 104, 105, 115, 32, 104, 97, 110, 100, 108, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1282 = {37, (char[37]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 105, 100, 120, 32, 61, 32, 104, 46, 100, 97, 116, 97, 59, 10}};
static string s1283 = {91, (char[91]){32, 32, 32, 32, 105, 102, 32, 40, 105, 100, 120, 32, 61, 61, 32, 48, 32, 124, 124, 32, 105, 100, 120, 32, 62, 32, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 95, 99, 111, 117, 110, 116, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 115, 116, 97, 108, 101, 32, 104, 97, 110, 100, 108, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1284 = {44, (char[44]){32, 32, 32, 32, 95, 95, 76, 97, 99, 101, 95, 83, 108, 111, 116, 42, 32, 115, 108, 111, 116, 32, 61, 32, 38, 95, 95, 108, 97, 99, 101, 95, 115, 108, 111, 116, 115, 91, 105, 100, 120, 93, 59, 10}};
static string s1285 = {42, (char[42]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 103, 101, 110, 32, 61, 32, 104, 46, 109, 101, 116, 97, 32, 62, 62, 32, 51, 59, 10}};
static string s1286 = {101, (char[101]){32, 32, 32, 32, 105, 102, 32, 40, 115, 108, 111, 116, 45, 62, 112, 97, 121, 108, 111, 97, 100, 32, 61, 61, 32, 48, 32, 124, 124, 32, 115, 108, 111, 116, 45, 62, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 32, 33, 61, 32, 103, 101, 110, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 115, 116, 97, 108, 101, 32, 104, 97, 110, 100, 108, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 10}};
static string s1287 = {25, (char[25]){32, 32, 32, 32, 102, 114, 101, 101, 40, 115, 108, 111, 116, 45, 62, 112, 97, 121, 108, 111, 97, 100, 41, 59, 10}};
static string s1288 = {23, (char[23]){32, 32, 32, 32, 115, 108, 111, 116, 45, 62, 112, 97, 121, 108, 111, 97, 100, 32, 61, 32, 48, 59, 10}};
static string s1289 = {45, (char[45]){32, 32, 32, 32, 115, 108, 111, 116, 45, 62, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 32, 61, 32, 115, 108, 111, 116, 45, 62, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 32, 43, 32, 49, 59, 10}};
static string s1290 = {40, (char[40]){32, 32, 32, 32, 115, 108, 111, 116, 45, 62, 110, 101, 120, 116, 95, 102, 114, 101, 101, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 102, 114, 101, 101, 95, 104, 101, 97, 100, 59, 10}};
static string s1291 = {28, (char[28]){32, 32, 32, 32, 95, 95, 108, 97, 99, 101, 95, 102, 114, 101, 101, 95, 104, 101, 97, 100, 32, 61, 32, 105, 100, 120, 59, 10}};
static string s1292 = {2, (char[2]){125, 10}};
static string s1293 = {248, (char[248]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 99, 104, 101, 99, 107, 95, 105, 110, 100, 101, 120, 40, 105, 100, 120, 44, 32, 108, 101, 110, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 105, 100, 120, 41, 32, 95, 95, 108, 97, 99, 101, 95, 105, 32, 61, 32, 40, 105, 100, 120, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 108, 101, 110, 41, 32, 95, 95, 108, 97, 99, 101, 95, 110, 32, 61, 32, 40, 108, 101, 110, 41, 59, 32, 105, 102, 32, 40, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 105, 32, 62, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 110, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 100, 101, 120, 32, 111, 117, 116, 32, 111, 102, 32, 98, 111, 117, 110, 100, 115, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 105, 59, 32, 125, 41, 10}};
static string s1294 = {161, (char[161]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 99, 104, 101, 99, 107, 95, 100, 101, 114, 101, 102, 40, 112, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 112, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 32, 61, 32, 40, 112, 41, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 112, 32, 61, 61, 32, 48, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 110, 117, 108, 108, 32, 112, 111, 105, 110, 116, 101, 114, 32, 100, 101, 114, 101, 102, 101, 114, 101, 110, 99, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 112, 59, 32, 125, 41, 10}};
static string s1295 = {332, (char[332]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 100, 121, 110, 95, 97, 100, 100, 114, 40, 98, 97, 115, 101, 44, 32, 105, 100, 120, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 98, 97, 115, 101, 41, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 98, 97, 115, 101, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 105, 100, 120, 41, 32, 95, 95, 108, 97, 99, 101, 95, 105, 32, 61, 32, 40, 105, 100, 120, 41, 59, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 110, 32, 61, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 33, 61, 32, 48, 41, 32, 63, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 95, 95, 108, 97, 99, 101, 95, 98, 41, 45, 62, 115, 105, 122, 101, 32, 58, 32, 48, 59, 32, 105, 102, 32, 40, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 105, 32, 62, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 110, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 100, 101, 120, 32, 111, 117, 116, 32, 111, 102, 32, 98, 111, 117, 110, 100, 115, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 38, 95, 95, 108, 97, 99, 101, 95, 98, 91, 95, 95, 108, 97, 99, 101, 95, 105, 93, 59, 32, 125, 41, 10}};
static string s1296 = {249, (char[249]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 97, 100, 100, 40, 97, 44, 32, 98, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 98, 41, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 98, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 105, 102, 32, 40, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 97, 100, 100, 95, 111, 118, 101, 114, 102, 108, 111, 119, 40, 95, 95, 108, 97, 99, 101, 95, 97, 44, 32, 95, 95, 108, 97, 99, 101, 95, 98, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 114, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 125, 41, 10}};
static string s1297 = {249, (char[249]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 115, 117, 98, 40, 97, 44, 32, 98, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 98, 41, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 98, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 105, 102, 32, 40, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 115, 117, 98, 95, 111, 118, 101, 114, 102, 108, 111, 119, 40, 95, 95, 108, 97, 99, 101, 95, 97, 44, 32, 95, 95, 108, 97, 99, 101, 95, 98, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 114, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 125, 41, 10}};
static string s1298 = {249, (char[249]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 109, 117, 108, 40, 97, 44, 32, 98, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 98, 41, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 98, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 105, 102, 32, 40, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 109, 117, 108, 95, 111, 118, 101, 114, 102, 108, 111, 119, 40, 95, 95, 108, 97, 99, 101, 95, 97, 44, 32, 95, 95, 108, 97, 99, 101, 95, 98, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 114, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 125, 41, 10}};
static string s1299 = {231, (char[231]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 110, 101, 103, 40, 97, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 105, 102, 32, 40, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 115, 117, 98, 95, 111, 118, 101, 114, 102, 108, 111, 119, 40, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 41, 48, 44, 32, 95, 95, 108, 97, 99, 101, 95, 97, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 114, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 125, 41, 10}};
static string s1300 = {396, (char[396]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 100, 105, 118, 95, 115, 40, 97, 44, 32, 98, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 98, 41, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 48, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 100, 105, 118, 105, 115, 105, 111, 110, 32, 98, 121, 32, 122, 101, 114, 111, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 45, 49, 41, 32, 123, 32, 105, 102, 32, 40, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 115, 117, 98, 95, 111, 118, 101, 114, 102, 108, 111, 119, 40, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 41, 48, 44, 32, 95, 95, 108, 97, 99, 101, 95, 97, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 114, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 32, 101, 108, 115, 101, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 114, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 47, 32, 95, 95, 108, 97, 99, 101, 95, 98, 59, 32, 125, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 125, 41, 10}};
static string s1301 = {191, (char[191]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 100, 105, 118, 95, 117, 40, 97, 44, 32, 98, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 98, 41, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 48, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 100, 105, 118, 105, 115, 105, 111, 110, 32, 98, 121, 32, 122, 101, 114, 111, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 47, 32, 95, 95, 108, 97, 99, 101, 95, 98, 59, 32, 125, 41, 10}};
static string s1302 = {445, (char[445]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 109, 111, 100, 95, 115, 40, 97, 44, 32, 98, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 98, 41, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 48, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 100, 105, 118, 105, 115, 105, 111, 110, 32, 98, 121, 32, 122, 101, 114, 111, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 45, 49, 41, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 116, 109, 112, 59, 32, 105, 102, 32, 40, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 115, 117, 98, 95, 111, 118, 101, 114, 102, 108, 111, 119, 40, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 41, 48, 44, 32, 95, 95, 108, 97, 99, 101, 95, 97, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 116, 109, 112, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 114, 32, 61, 32, 48, 59, 32, 125, 32, 101, 108, 115, 101, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 114, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 37, 32, 95, 95, 108, 97, 99, 101, 95, 98, 59, 32, 125, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 125, 41, 10}};
static string s1303 = {191, (char[191]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 109, 111, 100, 95, 117, 40, 97, 44, 32, 98, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 98, 41, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 48, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 100, 105, 118, 105, 115, 105, 111, 110, 32, 98, 121, 32, 122, 101, 114, 111, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 37, 32, 95, 95, 108, 97, 99, 101, 95, 98, 59, 32, 125, 41, 10}};
static string s1304 = {778, (char[778]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 115, 104, 108, 95, 115, 40, 97, 44, 32, 98, 44, 32, 98, 105, 116, 115, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 62, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 98, 105, 116, 115, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 115, 104, 105, 102, 116, 32, 99, 111, 117, 110, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 114, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 59, 32, 125, 32, 101, 108, 115, 101, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 40, 98, 105, 116, 115, 41, 32, 45, 32, 49, 41, 41, 32, 123, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 114, 32, 61, 32, 48, 59, 32, 125, 32, 101, 108, 115, 101, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 61, 32, 45, 49, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 114, 32, 61, 32, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 41, 40, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 49, 32, 60, 60, 32, 40, 40, 98, 105, 116, 115, 41, 32, 45, 32, 49, 41, 41, 59, 32, 125, 32, 101, 108, 115, 101, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 32, 125, 32, 101, 108, 115, 101, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 109, 32, 61, 32, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 41, 40, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 49, 32, 60, 60, 32, 95, 95, 108, 97, 99, 101, 95, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 109, 117, 108, 95, 111, 118, 101, 114, 102, 108, 111, 119, 40, 95, 95, 108, 97, 99, 101, 95, 97, 44, 32, 95, 95, 108, 97, 99, 101, 95, 109, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 114, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 125, 41, 10}};
static string s1305 = {524, (char[524]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 115, 104, 108, 95, 117, 40, 97, 44, 32, 98, 44, 32, 98, 105, 116, 115, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 62, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 98, 105, 116, 115, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 115, 104, 105, 102, 116, 32, 99, 111, 117, 110, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 61, 32, 48, 41, 32, 123, 32, 95, 95, 108, 97, 99, 101, 95, 114, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 59, 32, 125, 32, 101, 108, 115, 101, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 109, 32, 61, 32, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 95, 95, 108, 97, 99, 101, 95, 97, 41, 41, 40, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 49, 32, 60, 60, 32, 95, 95, 108, 97, 99, 101, 95, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 98, 117, 105, 108, 116, 105, 110, 95, 109, 117, 108, 95, 111, 118, 101, 114, 102, 108, 111, 119, 40, 95, 95, 108, 97, 99, 101, 95, 97, 44, 32, 95, 95, 108, 97, 99, 101, 95, 109, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 114, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 125, 32, 95, 95, 108, 97, 99, 101, 95, 114, 59, 32, 125, 41, 10}};
static string s1306 = {254, (char[254]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 115, 104, 114, 40, 97, 44, 32, 98, 44, 32, 98, 105, 116, 115, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 97, 41, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 61, 32, 40, 97, 41, 59, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 98, 32, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 98, 41, 59, 32, 105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 98, 32, 62, 61, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 98, 105, 116, 115, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 115, 104, 105, 102, 116, 32, 99, 111, 117, 110, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 97, 32, 62, 62, 32, 95, 95, 108, 97, 99, 101, 95, 98, 59, 32, 125, 41, 10}};
static string s1307 = {231, (char[231]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 99, 97, 115, 116, 95, 115, 115, 40, 118, 44, 32, 108, 111, 44, 32, 104, 105, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 118, 41, 32, 95, 95, 108, 97, 99, 101, 95, 118, 32, 61, 32, 40, 118, 41, 59, 32, 105, 102, 32, 40, 40, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 118, 32, 60, 32, 40, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 108, 111, 41, 32, 124, 124, 32, 40, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 118, 32, 62, 32, 40, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 104, 105, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 99, 97, 115, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 118, 59, 32, 125, 41, 10}};
static string s1308 = {231, (char[231]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 99, 97, 115, 116, 95, 115, 117, 40, 118, 44, 32, 104, 105, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 118, 41, 32, 95, 95, 108, 97, 99, 101, 95, 118, 32, 61, 32, 40, 118, 41, 59, 32, 105, 102, 32, 40, 40, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 118, 32, 60, 32, 48, 32, 124, 124, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 118, 32, 62, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 104, 105, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 99, 97, 115, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 118, 59, 32, 125, 41, 10}};
static string s1309 = {204, (char[204]){35, 100, 101, 102, 105, 110, 101, 32, 95, 95, 108, 97, 99, 101, 95, 99, 97, 115, 116, 95, 117, 115, 40, 118, 44, 32, 104, 105, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 32, 40, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 118, 41, 32, 95, 95, 108, 97, 99, 101, 95, 118, 32, 61, 32, 40, 118, 41, 59, 32, 105, 102, 32, 40, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 118, 32, 62, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40, 104, 105, 41, 41, 32, 95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 116, 101, 103, 101, 114, 32, 99, 97, 115, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101, 34, 44, 32, 102, 105, 108, 101, 44, 32, 108, 105, 110, 101, 41, 59, 32, 95, 95, 108, 97, 99, 101, 95, 118, 59, 32, 125, 41, 10}};
static string s1310 = {34, (char[34]){35, 100, 101, 102, 105, 110, 101, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 49, 48, 10}};
static string s1311 = {17, (char[17]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32, 123, 10}};
static string s1312 = {29, (char[29]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 10}};
static string s1313 = {24, (char[24]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 115, 105, 122, 101, 59, 10}};
static string s1314 = {28, (char[28]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 99, 97, 112, 97, 99, 105, 116, 121, 59, 10}};
static string s1315 = {17, (char[17]){32, 32, 32, 32, 99, 104, 97, 114, 32, 100, 97, 116, 97, 91, 93, 59, 10}};
static string s1316 = {18, (char[18]){125, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 59, 10}};
static string s1317 = {926, (char[926]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100, 40, 68, 65, 44, 32, 73, 84, 69, 77, 41, 32, 100, 111, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 73, 84, 69, 77, 41, 32, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 32, 61, 32, 40, 73, 84, 69, 77, 41, 59, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 40, 68, 65, 41, 32, 33, 61, 32, 48, 41, 32, 63, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 32, 58, 32, 48, 59, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 61, 32, 48, 41, 32, 123, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 99, 97, 108, 108, 111, 99, 40, 49, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 42, 32, 115, 105, 122, 101, 111, 102, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 42, 40, 68, 65, 41, 41, 41, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 32, 61, 32, 115, 105, 122, 101, 111, 102, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 42, 40, 68, 65, 41, 41, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 61, 32, 48, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 59, 32, 40, 68, 65, 41, 32, 61, 32, 40, 118, 111, 105, 100, 42, 41, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 32, 125, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 62, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 41, 32, 123, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 61, 32, 48, 41, 32, 63, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 58, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 50, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 114, 101, 97, 108, 108, 111, 99, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 59, 32, 118, 111, 105, 100, 42, 42, 32, 116, 109, 112, 32, 61, 32, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 59, 32, 42, 116, 109, 112, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 32, 125, 32, 109, 101, 109, 99, 112, 121, 40, 40, 99, 104, 97, 114, 42, 41, 68, 65, 32, 43, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 44, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 43, 43, 59, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s1318 = {1126, (char[1126]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116, 40, 68, 65, 44, 32, 73, 84, 69, 77, 44, 32, 73, 78, 68, 69, 88, 41, 32, 100, 111, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 73, 84, 69, 77, 41, 32, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 32, 61, 32, 40, 73, 84, 69, 77, 41, 59, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 40, 68, 65, 41, 32, 33, 61, 32, 48, 41, 32, 63, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 32, 58, 32, 48, 59, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 61, 32, 48, 41, 32, 123, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 99, 97, 108, 108, 111, 99, 40, 49, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 42, 32, 115, 105, 122, 101, 111, 102, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 42, 40, 68, 65, 41, 41, 41, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 32, 61, 32, 115, 105, 122, 101, 111, 102, 40, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 42, 40, 68, 65, 41, 41, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 61, 32, 48, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 59, 32, 40, 68, 65, 41, 32, 61, 32, 40, 118, 111, 105, 100, 42, 41, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 32, 125, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 62, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 41, 32, 123, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 61, 32, 48, 41, 32, 63, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 58, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 50, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 114, 101, 97, 108, 108, 111, 99, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 59, 32, 118, 111, 105, 100, 42, 42, 32, 116, 109, 112, 32, 61, 32, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 59, 32, 42, 116, 109, 112, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 32, 125, 32, 99, 104, 97, 114, 42, 32, 100, 97, 116, 97, 32, 61, 32, 40, 99, 104, 97, 114, 42, 41, 68, 65, 59, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 32, 102, 111, 114, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 105, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 59, 32, 105, 32, 62, 32, 73, 78, 68, 69, 88, 59, 32, 105, 45, 45, 41, 32, 123, 32, 109, 101, 109, 109, 111, 118, 101, 40, 100, 97, 116, 97, 32, 43, 32, 105, 32, 42, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 44, 32, 100, 97, 116, 97, 32, 43, 32, 40, 105, 32, 45, 32, 49, 41, 32, 42, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 44, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 41, 59, 32, 125, 32, 109, 101, 109, 99, 112, 121, 40, 40, 99, 104, 97, 114, 42, 41, 68, 65, 32, 43, 32, 73, 78, 68, 69, 88, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 44, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 43, 43, 59, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s1319 = {52, (char[52]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 116, 121, 112, 101, 95, 115, 105, 122, 101, 40, 68, 65, 41, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 10}};
static string s1320 = {189, (char[189]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 102, 111, 114, 101, 97, 99, 104, 40, 84, 89, 80, 69, 44, 32, 73, 84, 69, 77, 44, 32, 68, 65, 41, 32, 102, 111, 114, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 97, 114, 114, 97, 121, 95, 105, 32, 61, 32, 48, 44, 32, 110, 101, 120, 116, 32, 61, 32, 49, 59, 32, 97, 114, 114, 97, 121, 95, 105, 32, 60, 32, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 41, 59, 32, 110, 101, 120, 116, 32, 61, 32, 33, 110, 101, 120, 116, 44, 32, 97, 114, 114, 97, 121, 95, 105, 43, 43, 41, 32, 102, 111, 114, 40, 84, 89, 80, 69, 32, 73, 84, 69, 77, 32, 61, 32, 68, 65, 91, 97, 114, 114, 97, 121, 95, 105, 93, 59, 32, 110, 101, 120, 116, 59, 32, 110, 101, 120, 116, 32, 61, 32, 33, 110, 101, 120, 116, 41, 10}};
static string s1321 = {58, (char[58]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 84, 89, 80, 69, 41, 32, 40, 84, 89, 80, 69, 42, 41, 40, 95, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 115, 105, 122, 101, 111, 102, 40, 84, 89, 80, 69, 41, 41, 41, 10}};
static string s1322 = {48, (char[48]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 68, 65, 41, 32, 95, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 41, 10}};
static string s1323 = {64, (char[64]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 68, 65, 44, 32, 83, 73, 90, 69, 41, 32, 95, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 44, 32, 83, 73, 90, 69, 41, 10}};
static string s1324 = {144, (char[144]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 102, 114, 101, 101, 40, 68, 65, 41, 32, 100, 111, 32, 123, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 40, 68, 65, 41, 32, 33, 61, 32, 48, 41, 32, 63, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 32, 58, 32, 48, 59, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 33, 61, 32, 48, 41, 32, 123, 32, 102, 114, 101, 101, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 41, 59, 32, 125, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s1325 = {42, (char[42]){118, 111, 105, 100, 42, 32, 95, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 10}};
static string s1326 = {2, (char[2]){123, 10}};
static string s1327 = {117, (char[117]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 99, 97, 108, 108, 111, 99, 40, 49, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 42, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 10}};
static string s1328 = {33, (char[33]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 32, 61, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 10}};
static string s1329 = {20, (char[20]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 61, 32, 48, 59, 10}};
static string s1330 = {24, (char[24]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 48, 59, 10}};
static string s1331 = {23, (char[23]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 10}};
static string s1332 = {2, (char[2]){125, 10}};
static string s1333 = {35, (char[35]){65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 118, 111, 105, 100, 42, 32, 100, 97, 41, 10}};
static string s1334 = {2, (char[2]){123, 10}};
static string s1335 = {66, (char[66]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 40, 40, 99, 104, 97, 114, 42, 41, 100, 97, 32, 45, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 41, 59, 10}};
static string s1336 = {2, (char[2]){125, 10}};
static string s1337 = {37, (char[37]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 95, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 118, 111, 105, 100, 42, 42, 32, 100, 97, 41, 10}};
static string s1338 = {2, (char[2]){123, 10}};
static string s1339 = {32, (char[32]){32, 32, 32, 32, 105, 102, 32, 40, 42, 100, 97, 32, 61, 61, 32, 48, 41, 32, 123, 32, 114, 101, 116, 117, 114, 110, 32, 48, 59, 32, 125, 10}};
static string s1340 = {48, (char[48]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 42, 100, 97, 41, 59, 10}};
static string s1341 = {29, (char[29]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 59, 10}};
static string s1342 = {2, (char[2]){125, 10}};
static string s1343 = {51, (char[51]){118, 111, 105, 100, 32, 95, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 118, 111, 105, 100, 42, 42, 32, 100, 97, 44, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 105, 110, 116, 32, 108, 101, 110, 103, 116, 104, 41, 10}};
static string s1344 = {2, (char[2]){123, 10}};
static string s1345 = {48, (char[48]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 42, 100, 97, 41, 59, 10}};
static string s1346 = {31, (char[31]){32, 32, 32, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 61, 32, 108, 101, 110, 103, 116, 104, 59, 10}};
static string s1347 = {2, (char[2]){125, 10}};
static string s1348 = {4, (char[4]){109, 97, 105, 110}};
static string s1349 = {5, (char[5]){118, 111, 105, 100, 32}};
static string s1350 = {1, (char[1]){40}};
static string s1351 = {2, (char[2]){44, 32}};
static string s1352 = {2, (char[2]){44, 32}};
static string s1353 = {2, (char[2]){42, 32}};
static string s1354 = {19, (char[19]){44, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s1355 = {2, (char[2]){41, 10}};
static string s1356 = {1, (char[1]){41}};
static string s1357 = {2, (char[2]){59, 10}};
static string s1358 = {1, (char[1]){48}};
static string s1359 = {5, (char[5]){49, 50, 55, 76, 76}};
static string s1360 = {7, (char[7]){51, 50, 55, 54, 55, 76, 76}};
static string s1361 = {12, (char[12]){50, 49, 52, 55, 52, 56, 51, 54, 52, 55, 76, 76}};
static string s1362 = {21, (char[21]){57, 50, 50, 51, 51, 55, 50, 48, 51, 54, 56, 53, 52, 55, 55, 53, 56, 48, 55, 76, 76}};
static string s1363 = {4, (char[4]){49, 85, 76, 76}};
static string s1364 = {6, (char[6]){50, 53, 53, 85, 76, 76}};
static string s1365 = {8, (char[8]){54, 53, 53, 51, 53, 85, 76, 76}};
static string s1366 = {13, (char[13]){52, 50, 57, 52, 57, 54, 55, 50, 57, 53, 85, 76, 76}};
static string s1367 = {23, (char[23]){49, 56, 52, 52, 54, 55, 52, 52, 48, 55, 51, 55, 48, 57, 53, 53, 49, 54, 49, 53, 85, 76, 76}};
static string s1368 = {1, (char[1]){48}};
static string s1369 = {6, (char[6]){45, 49, 50, 56, 76, 76}};
static string s1370 = {8, (char[8]){45, 51, 50, 55, 54, 56, 76, 76}};
static string s1371 = {13, (char[13]){45, 50, 49, 52, 55, 52, 56, 51, 54, 52, 56, 76, 76}};
static string s1372 = {28, (char[28]){40, 45, 57, 50, 50, 51, 51, 55, 50, 48, 51, 54, 56, 53, 52, 55, 55, 53, 56, 48, 55, 76, 76, 32, 45, 32, 49, 41}};
static string s1373 = {1, (char[1]){48}};
static string s1374 = {16, (char[16]){105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119}};
static string s1375 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1376 = {16, (char[16]){105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119}};
static string s1377 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1378 = {16, (char[16]){100, 105, 118, 105, 115, 105, 111, 110, 32, 98, 121, 32, 122, 101, 114, 111}};
static string s1379 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1380 = {16, (char[16]){100, 105, 118, 105, 115, 105, 111, 110, 32, 98, 121, 32, 122, 101, 114, 111}};
static string s1381 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1382 = {24, (char[24]){115, 104, 105, 102, 116, 32, 99, 111, 117, 110, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101}};
static string s1383 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1384 = {16, (char[16]){105, 110, 116, 101, 103, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119}};
static string s1385 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1386 = {24, (char[24]){115, 104, 105, 102, 116, 32, 99, 111, 117, 110, 116, 32, 111, 117, 116, 32, 111, 102, 32, 114, 97, 110, 103, 101}};
static string s1387 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1388 = {4, (char[4]){99, 104, 97, 114}};
static string s1389 = {5, (char[5]){115, 104, 111, 114, 116}};
static string s1390 = {3, (char[3]){105, 110, 116}};
static string s1391 = {4, (char[4]){108, 111, 110, 103}};
static string s1392 = {13, (char[13]){117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114}};
static string s1393 = {14, (char[14]){117, 110, 115, 105, 103, 110, 101, 100, 32, 115, 104, 111, 114, 116}};
static string s1394 = {12, (char[12]){117, 110, 115, 105, 103, 110, 101, 100, 32, 105, 110, 116}};
static string s1395 = {13, (char[13]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103}};
static string s1396 = {0, (char[0]){}};
static string s1397 = {2, (char[2]){41, 40}};
static string s1398 = {2, (char[2]){44, 32}};
static string s1399 = {2, (char[2]){44, 32}};
static string s1400 = {14, (char[14]){34, 60, 117, 110, 107, 110, 111, 119, 110, 62, 34, 44, 32, 48}};
static string s1401 = {1, (char[1]){40}};
static string s1402 = {3, (char[3]){41, 45, 62}};
static string s1403 = {4, (char[4]){118, 111, 105, 100}};
static string s1404 = {2, (char[2]){40, 40}};
static string s1405 = {2, (char[2]){42, 41}};
static string s1406 = {20, (char[20]){95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 100, 101, 114, 101, 102, 40}};
static string s1407 = {4, (char[4]){41, 41, 45, 62}};
static string s1408 = {23, (char[23]){95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1409 = {4, (char[4]){41, 41, 45, 62}};
static string s1410 = {1, (char[1]){40}};
static string s1411 = {2, (char[2]){41, 46}};
static string s1412 = {2, (char[2]){40, 33}};
static string s1413 = {18, (char[18]){95, 95, 108, 97, 99, 101, 95, 112, 116, 114, 95, 105, 115, 95, 110, 105, 108, 40}};
static string s1414 = {18, (char[18]){95, 95, 108, 97, 99, 101, 95, 112, 116, 114, 95, 105, 115, 95, 110, 105, 108, 40}};
static string s1415 = {14, (char[14]){95, 95, 108, 97, 99, 101, 95, 112, 116, 114, 95, 101, 113, 40}};
static string s1416 = {2, (char[2]){44, 32}};
static string s1417 = {1, (char[1]){40}};
static string s1418 = {24, (char[24]){32, 61, 32, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 41, 123, 48, 44, 48, 125, 41}};
static string s1419 = {4, (char[4]){118, 111, 105, 100}};
static string s1420 = {26, (char[26]){95, 95, 108, 97, 99, 101, 95, 109, 97, 107, 101, 95, 114, 97, 119, 40, 40, 118, 111, 105, 100, 42, 41, 40, 40, 40}};
static string s1421 = {25, (char[25]){42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1422 = {6, (char[6]){41, 41, 32, 43, 32, 40}};
static string s1423 = {3, (char[3]){41, 41, 41}};
static string s1424 = {26, (char[26]){95, 95, 108, 97, 99, 101, 95, 109, 97, 107, 101, 95, 114, 97, 119, 40, 40, 118, 111, 105, 100, 42, 41, 40, 40, 40}};
static string s1425 = {25, (char[25]){42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1426 = {6, (char[6]){41, 41, 32, 43, 32, 40}};
static string s1427 = {3, (char[3]){41, 41, 41}};
static string s1428 = {26, (char[26]){95, 95, 108, 97, 99, 101, 95, 109, 97, 107, 101, 95, 114, 97, 119, 40, 40, 118, 111, 105, 100, 42, 41, 40, 40, 40}};
static string s1429 = {25, (char[25]){42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1430 = {6, (char[6]){41, 41, 32, 45, 32, 40}};
static string s1431 = {3, (char[3]){41, 41, 41}};
static string s1432 = {39, (char[39]){40, 40, 108, 111, 110, 103, 41, 40, 40, 40, 99, 104, 97, 114, 42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1433 = {34, (char[34]){41, 32, 45, 32, 40, 99, 104, 97, 114, 42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1434 = {18, (char[18]){41, 41, 32, 47, 32, 40, 108, 111, 110, 103, 41, 115, 105, 122, 101, 111, 102, 40}};
static string s1435 = {3, (char[3]){41, 41, 41}};
static string s1436 = {0, (char[0]){}};
static string s1437 = {10, (char[10]){95, 95, 108, 97, 99, 101, 95, 97, 100, 100}};
static string s1438 = {10, (char[10]){95, 95, 108, 97, 99, 101, 95, 115, 117, 98}};
static string s1439 = {10, (char[10]){95, 95, 108, 97, 99, 101, 95, 109, 117, 108}};
static string s1440 = {12, (char[12]){95, 95, 108, 97, 99, 101, 95, 100, 105, 118, 95, 115}};
static string s1441 = {12, (char[12]){95, 95, 108, 97, 99, 101, 95, 100, 105, 118, 95, 117}};
static string s1442 = {12, (char[12]){95, 95, 108, 97, 99, 101, 95, 109, 111, 100, 95, 115}};
static string s1443 = {12, (char[12]){95, 95, 108, 97, 99, 101, 95, 109, 111, 100, 95, 117}};
static string s1444 = {12, (char[12]){95, 95, 108, 97, 99, 101, 95, 115, 104, 108, 95, 115}};
static string s1445 = {12, (char[12]){95, 95, 108, 97, 99, 101, 95, 115, 104, 108, 95, 117}};
static string s1446 = {10, (char[10]){95, 95, 108, 97, 99, 101, 95, 115, 104, 114}};
static string s1447 = {10, (char[10]){95, 95, 108, 97, 99, 101, 95, 97, 100, 100}};
static string s1448 = {10, (char[10]){95, 95, 108, 97, 99, 101, 95, 115, 117, 98}};
static string s1449 = {3, (char[3]){32, 61, 32}};
static string s1450 = {2, (char[2]){44, 32}};
static string s1451 = {2, (char[2]){41, 41}};
static string s1452 = {2, (char[2]){44, 32}};
static string s1453 = {2, (char[2]){44, 32}};
static string s1454 = {1, (char[1]){40}};
static string s1455 = {3, (char[3]){32, 43, 32}};
static string s1456 = {3, (char[3]){32, 45, 32}};
static string s1457 = {3, (char[3]){32, 42, 32}};
static string s1458 = {3, (char[3]){32, 47, 32}};
static string s1459 = {3, (char[3]){32, 124, 32}};
static string s1460 = {4, (char[4]){32, 124, 124, 32}};
static string s1461 = {4, (char[4]){32, 38, 38, 32}};
static string s1462 = {3, (char[3]){32, 62, 32}};
static string s1463 = {4, (char[4]){32, 62, 61, 32}};
static string s1464 = {3, (char[3]){32, 60, 32}};
static string s1465 = {4, (char[4]){32, 60, 61, 32}};
static string s1466 = {4, (char[4]){32, 61, 61, 32}};
static string s1467 = {4, (char[4]){32, 33, 61, 32}};
static string s1468 = {3, (char[3]){32, 38, 32}};
static string s1469 = {3, (char[3]){32, 61, 32}};
static string s1470 = {2, (char[2]){45, 62}};
static string s1471 = {1, (char[1]){46}};
static string s1472 = {42, (char[42]){65, 114, 114, 97, 121, 32, 105, 110, 100, 101, 120, 105, 110, 103, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 119, 104, 101, 114, 101}};
static string s1473 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1474 = {41, (char[41]){85, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 111, 114, 32, 39, 33, 39, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 97, 112, 112, 101, 97, 114, 32, 104, 101, 114, 101}};
static string s1475 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1476 = {41, (char[41]){85, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 111, 114, 32, 39, 38, 39, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 97, 112, 112, 101, 97, 114, 32, 104, 101, 114, 101}};
static string s1477 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1478 = {4, (char[4]){32, 60, 60, 32}};
static string s1479 = {4, (char[4]){32, 62, 62, 32}};
static string s1480 = {3, (char[3]){32, 94, 32}};
static string s1481 = {4, (char[4]){32, 43, 61, 32}};
static string s1482 = {4, (char[4]){32, 45, 61, 32}};
static string s1483 = {3, (char[3]){32, 37, 32}};
static string s1484 = {36, (char[36]){79, 112, 101, 114, 97, 116, 111, 114, 32, 99, 111, 100, 101, 103, 101, 110, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 121, 101, 116}};
static string s1485 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1486 = {1, (char[1]){41}};
static string s1487 = {10, (char[10]){97, 114, 114, 97, 121, 95, 115, 105, 122, 101}};
static string s1488 = {13, (char[13]){95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s1489 = {7, (char[7]){114, 101, 108, 101, 97, 115, 101}};
static string s1490 = {19, (char[19]){95, 95, 108, 97, 99, 101, 95, 112, 116, 114, 95, 114, 101, 108, 101, 97, 115, 101, 40}};
static string s1491 = {12, (char[12]){97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100}};
static string s1492 = {12, (char[12]){97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116}};
static string s1493 = {1, (char[1]){40}};
static string s1494 = {2, (char[2]){44, 32}};
static string s1495 = {1, (char[1]){40}};
static string s1496 = {4, (char[4]){91, 93, 41, 123}};
static string s1497 = {1, (char[1]){40}};
static string s1498 = {10, (char[10]){41, 123, 46, 95, 116, 97, 103, 32, 61, 32}};
static string s1499 = {4, (char[4]){44, 32, 46, 95}};
static string s1500 = {3, (char[3]){32, 61, 32}};
static string s1501 = {1, (char[1]){125}};
static string s1502 = {2, (char[2]){44, 32}};
static string s1503 = {3, (char[3]){125, 44, 32}};
static string s1504 = {1, (char[1]){40}};
static string s1505 = {6, (char[6]){42, 41, 48, 44, 32, 48}};
static string s1506 = {23, (char[23]){95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1507 = {20, (char[20]){40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 41, 123, 48, 44, 48, 125}};
static string s1508 = {2, (char[2]){44, 32}};
static string s1509 = {1, (char[1]){41}};
static string s1510 = {11, (char[11]){95, 95, 108, 97, 99, 101, 95, 110, 101, 103, 40}};
static string s1511 = {1, (char[1]){94}};
static string s1512 = {1, (char[1]){38}};
static string s1513 = {1, (char[1]){33}};
static string s1514 = {1, (char[1]){126}};
static string s1515 = {3, (char[3]){40, 38, 40}};
static string s1516 = {2, (char[2]){41, 41}};
static string s1517 = {28, (char[28]){95, 95, 108, 97, 99, 101, 95, 109, 97, 107, 101, 95, 98, 111, 114, 114, 111, 119, 40, 40, 118, 111, 105, 100, 42, 41, 38, 40}};
static string s1518 = {3, (char[3]){41, 44, 32}};
static string s1519 = {1, (char[1]){48}};
static string s1520 = {13, (char[13]){95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95}};
static string s1521 = {1, (char[1]){41}};
static string s1522 = {4, (char[4]){118, 111, 105, 100}};
static string s1523 = {3, (char[3]){40, 40, 40}};
static string s1524 = {25, (char[25]){42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1525 = {3, (char[3]){41, 41, 91}};
static string s1526 = {2, (char[2]){93, 41}};
static string s1527 = {18, (char[18]){40, 42, 95, 95, 108, 97, 99, 101, 95, 100, 121, 110, 95, 97, 100, 100, 114, 40}};
static string s1528 = {2, (char[2]){44, 32}};
static string s1529 = {2, (char[2]){41, 41}};
static string s1530 = {20, (char[20]){91, 95, 95, 108, 97, 99, 101, 95, 99, 104, 101, 99, 107, 95, 105, 110, 100, 101, 120, 40}};
static string s1531 = {2, (char[2]){44, 32}};
static string s1532 = {1, (char[1]){48}};
static string s1533 = {13, (char[13]){95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s1534 = {11, (char[11]){97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40}};
static string s1535 = {2, (char[2]){41, 93}};
static string s1536 = {1, (char[1]){91}};
static string s1537 = {1, (char[1]){93}};
static string s1538 = {51, (char[51]){40, 123, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 95, 95, 108, 97, 99, 101, 95, 104, 32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 104, 101, 97, 112, 95, 110, 101, 119, 40, 115, 105, 122, 101, 111, 102, 40}};
static string s1539 = {3, (char[3]){41, 44, 32}};
static string s1540 = {2, (char[2]){44, 32}};
static string s1541 = {14, (char[14]){34, 60, 117, 110, 107, 110, 111, 119, 110, 62, 34, 44, 32, 48}};
static string s1542 = {7, (char[7]){41, 59, 32, 42, 40, 40, 40}};
static string s1543 = {46, (char[46]){42, 41, 95, 95, 108, 97, 99, 101, 95, 104, 101, 97, 112, 95, 112, 97, 121, 108, 111, 97, 100, 95, 102, 111, 114, 95, 105, 110, 105, 116, 40, 95, 95, 108, 97, 99, 101, 95, 104, 41, 41, 41, 32, 61, 32, 40}};
static string s1544 = {1, (char[1]){41}};
static string s1545 = {14, (char[14]){59, 32, 95, 95, 108, 97, 99, 101, 95, 104, 59, 32, 125, 41}};
static string s1546 = {4, (char[4]){118, 111, 105, 100}};
static string s1547 = {3, (char[3]){40, 42, 40}};
static string s1548 = {2, (char[2]){41, 41}};
static string s1549 = {4, (char[4]){40, 42, 40, 40}};
static string s1550 = {22, (char[22]){42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 100, 101, 114, 101, 102, 40}};
static string s1551 = {3, (char[3]){41, 41, 41}};
static string s1552 = {4, (char[4]){40, 42, 40, 40}};
static string s1553 = {25, (char[25]){42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1554 = {3, (char[3]){41, 41, 41}};
static string s1555 = {2, (char[2]){41, 40}};
static string s1556 = {2, (char[2]){41, 40}};
static string s1557 = {2, (char[2]){41, 40}};
static string s1558 = {15, (char[15]){95, 95, 108, 97, 99, 101, 95, 99, 97, 115, 116, 95, 115, 115, 40}};
static string s1559 = {2, (char[2]){44, 32}};
static string s1560 = {2, (char[2]){44, 32}};
static string s1561 = {15, (char[15]){95, 95, 108, 97, 99, 101, 95, 99, 97, 115, 116, 95, 115, 117, 40}};
static string s1562 = {2, (char[2]){44, 32}};
static string s1563 = {15, (char[15]){95, 95, 108, 97, 99, 101, 95, 99, 97, 115, 116, 95, 117, 115, 40}};
static string s1564 = {2, (char[2]){44, 32}};
static string s1565 = {2, (char[2]){41, 41}};
static string s1566 = {44, (char[44]){95, 95, 108, 97, 99, 101, 95, 109, 97, 107, 101, 95, 114, 97, 119, 40, 40, 118, 111, 105, 100, 42, 41, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 40}};
static string s1567 = {2, (char[2]){41, 41}};
static string s1568 = {39, (char[39]){95, 95, 108, 97, 99, 101, 95, 109, 97, 107, 101, 95, 114, 97, 119, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1569 = {2, (char[2]){41, 41}};
static string s1570 = {1, (char[1]){40}};
static string s1571 = {24, (char[24]){41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1572 = {44, (char[44]){41, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 114, 97, 119, 95, 97, 100, 100, 114, 40}};
static string s1573 = {2, (char[2]){41, 40}};
static string s1574 = {62, (char[62]){110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 117, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 105, 111, 110, 32, 121, 101, 116, 32, 111, 114, 32, 105, 110, 118, 97, 108, 105, 100, 32, 117, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 105, 111, 110}};
static string s1575 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1576 = {48, (char[48]){67, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 104, 97, 118, 101, 32, 111, 110, 108, 121, 32, 111, 110, 101, 32, 118, 97, 108, 117, 101}};
static string s1577 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1578 = {8, (char[8]){46, 95, 116, 97, 103, 32, 61, 32}};
static string s1579 = {2, (char[2]){46, 95}};
static string s1580 = {5, (char[5]){123, 48, 44, 48, 125}};
static string s1581 = {3, (char[3]){123, 48, 125}};
static string s1582 = {5, (char[5]){123, 48, 44, 48, 125}};
static string s1583 = {12, (char[12]){123, 46, 95, 116, 97, 103, 32, 61, 32, 45, 49, 125}};
static string s1584 = {12, (char[12]){123, 46, 95, 116, 97, 103, 32, 61, 32, 45, 49, 125}};
static string s1585 = {1, (char[1]){123}};
static string s1586 = {2, (char[2]){44, 32}};
static string s1587 = {1, (char[1]){46}};
static string s1588 = {3, (char[3]){32, 61, 32}};
static string s1589 = {2, (char[2]){32, 125}};
static string s1590 = {3, (char[3]){123, 48, 125}};
static string s1591 = {3, (char[3]){123, 48, 125}};
static string s1592 = {3, (char[3]){123, 48, 125}};
static string s1593 = {2, (char[2]){123, 32}};
static string s1594 = {2, (char[2]){44, 32}};
static string s1595 = {2, (char[2]){32, 125}};
static string s1596 = {3, (char[3]){123, 48, 125}};
static string s1597 = {3, (char[3]){123, 48, 125}};
static string s1598 = {3, (char[3]){123, 48, 125}};
static string s1599 = {3, (char[3]){123, 48, 125}};
static string s1600 = {3, (char[3]){32, 61, 32}};
static string s1601 = {30, (char[30]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 119, 97, 108, 107, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s1602 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1603 = {59, (char[59]){116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 105, 110, 32, 116, 104, 101, 32, 108, 105, 115, 116, 32, 111, 102, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116, 115, 32, 105, 110, 32, 97, 110, 121, 32, 98, 108, 111, 99, 107, 115}};
static string s1604 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1605 = {60, (char[60]){97, 110, 32, 117, 110, 114, 101, 115, 111, 108, 118, 101, 100, 32, 116, 121, 112, 101, 32, 111, 102, 32, 96, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 96, 32, 104, 97, 115, 32, 97, 112, 112, 101, 97, 114, 101, 100, 32, 105, 110, 32, 99, 111, 100, 101, 103, 101, 110}};
static string s1606 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1607 = {8, (char[8]){32, 61, 32, 123, 48, 44, 48, 125}};
static string s1608 = {3, (char[3]){32, 61, 32}};
static string s1609 = {13, (char[13]){32, 61, 32, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40}};
static string s1610 = {2, (char[2]){59, 10}};
static string s1611 = {2, (char[2]){59, 10}};
static string s1612 = {2, (char[2]){59, 10}};
static string s1613 = {2, (char[2]){59, 10}};
static string s1614 = {2, (char[2]){59, 10}};
static string s1615 = {2, (char[2]){59, 10}};
static string s1616 = {2, (char[2]){59, 10}};
static string s1617 = {2, (char[2]){59, 10}};
static string s1618 = {5, (char[5]){101, 108, 115, 101, 10}};
static string s1619 = {4, (char[4]){105, 102, 32, 40}};
static string s1620 = {2, (char[2]){41, 10}};
static string s1621 = {57, (char[57]){110, 111, 110, 32, 101, 108, 115, 101, 32, 112, 97, 114, 116, 32, 111, 102, 32, 116, 104, 101, 32, 73, 102, 32, 78, 111, 100, 101, 32, 99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 97, 32, 110, 117, 108, 108, 32, 99, 111, 110, 100, 105, 116, 105, 111, 110}};
static string s1622 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1623 = {4, (char[4]){102, 111, 114, 40}};
static string s1624 = {41, (char[41]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1625 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1626 = {41, (char[41]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 99, 111, 110, 100, 105, 116, 105, 111, 110, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1627 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1628 = {47, (char[47]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 112, 111, 115, 116, 45, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1629 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1630 = {1, (char[1]){59}};
static string s1631 = {2, (char[2]){41, 10}};
static string s1632 = {6, (char[6]){119, 104, 105, 108, 101, 40}};
static string s1633 = {4, (char[4]){116, 114, 117, 101}};
static string s1634 = {2, (char[2]){41, 10}};
static string s1635 = {7, (char[7]){115, 119, 105, 116, 99, 104, 40}};
static string s1636 = {2, (char[2]){40, 40}};
static string s1637 = {3, (char[3]){42, 41, 40}};
static string s1638 = {12, (char[12]){41, 41, 45, 62, 95, 116, 97, 103, 41, 32, 123, 10}};
static string s1639 = {2, (char[2]){40, 40}};
static string s1640 = {22, (char[22]){42, 41, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 95, 100, 101, 114, 101, 102, 40}};
static string s1641 = {12, (char[12]){41, 41, 45, 62, 95, 116, 97, 103, 41, 32, 123, 10}};
static string s1642 = {9, (char[9]){46, 95, 116, 97, 103, 41, 32, 123, 10}};
static string s1643 = {5, (char[5]){99, 97, 115, 101, 32}};
static string s1644 = {4, (char[4]){58, 32, 123, 10}};
static string s1645 = {7, (char[7]){98, 114, 101, 97, 107, 59, 10}};
static string s1646 = {2, (char[2]){125, 10}};
static string s1647 = {11, (char[11]){100, 101, 102, 97, 117, 108, 116, 58, 32, 123, 10}};
static string s1648 = {33, (char[33]){95, 95, 108, 97, 99, 101, 95, 112, 97, 110, 105, 99, 40, 34, 105, 110, 118, 97, 108, 105, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 97, 103, 34}};
static string s1649 = {3, (char[3]){41, 59, 10}};
static string s1650 = {7, (char[7]){98, 114, 101, 97, 107, 59, 10}};
static string s1651 = {2, (char[2]){125, 10}};
static string s1652 = {2, (char[2]){125, 10}};
static string s1653 = {34, (char[34]){95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 101, 120, 105, 116, 40, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 105, 100, 95}};
static string s1654 = {21, (char[21]){44, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 115, 97, 118, 101, 100, 95}};
static string s1655 = {2, (char[2]){41, 59}};
static string s1656 = {1, (char[1]){32}};
static string s1657 = {1, (char[1]){10}};
static string s1658 = {34, (char[34]){95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 101, 120, 105, 116, 40, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 105, 100, 95}};
static string s1659 = {21, (char[21]){44, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 115, 97, 118, 101, 100, 95}};
static string s1660 = {3, (char[3]){41, 59, 32}};
static string s1661 = {31, (char[31]){95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 101, 120, 105, 116, 40, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95}};
static string s1662 = {2, (char[2]){41, 59}};
static string s1663 = {1, (char[1]){32}};
static string s1664 = {1, (char[1]){10}};
static string s1665 = {31, (char[31]){95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 101, 120, 105, 116, 40, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95}};
static string s1666 = {3, (char[3]){41, 59, 32}};
static string s1667 = {9, (char[9]){95, 95, 108, 97, 99, 101, 95, 100, 95}};
static string s1668 = {1, (char[1]){95}};
static string s1669 = {9, (char[9]){32, 61, 32, 116, 114, 117, 101, 59, 10}};
static string s1670 = {13, (char[13]){105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 100, 95}};
static string s1671 = {1, (char[1]){95}};
static string s1672 = {4, (char[4]){41, 32, 123, 32}};
static string s1673 = {3, (char[3]){59, 32, 125}};
static string s1674 = {1, (char[1]){32}};
static string s1675 = {1, (char[1]){10}};
static string s1676 = {2, (char[2]){59, 10}};
static string s1677 = {2, (char[2]){123, 32}};
static string s1678 = {10, (char[10]){114, 101, 116, 117, 114, 110, 59, 32, 125, 10}};
static string s1679 = {51, (char[51]){123, 32, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 32, 95, 95, 108, 97, 99, 101, 95, 114, 101, 116, 32, 61, 32, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 41, 123, 48, 44, 48, 125, 59, 32}};
static string s1680 = {13, (char[13]){123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40}};
static string s1681 = {15, (char[15]){41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 101, 116, 32, 61, 32}};
static string s1682 = {2, (char[2]){59, 32}};
static string s1683 = {21, (char[21]){114, 101, 116, 117, 114, 110, 32, 95, 95, 108, 97, 99, 101, 95, 114, 101, 116, 59, 32, 125, 10}};
static string s1684 = {7, (char[7]){114, 101, 116, 117, 114, 110, 59}};
static string s1685 = {29, (char[29]){114, 101, 116, 117, 114, 110, 32, 40, 95, 95, 108, 97, 99, 101, 95, 97, 99, 99, 101, 115, 115, 41, 123, 48, 44, 48, 125, 59, 10}};
static string s1686 = {7, (char[7]){114, 101, 116, 117, 114, 110, 32}};
static string s1687 = {2, (char[2]){59, 10}};
static string s1688 = {10, (char[10]){99, 111, 110, 116, 105, 110, 117, 101, 59, 10}};
static string s1689 = {7, (char[7]){98, 114, 101, 97, 107, 59, 10}};
static string s1690 = {38, (char[38]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 115, 97, 118, 101, 100, 95}};
static string s1691 = {25, (char[25]){32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 99, 117, 114, 114, 101, 110, 116, 95, 97, 114, 101, 110, 97, 59, 10}};
static string s1692 = {35, (char[35]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 105, 100, 95}};
static string s1693 = {25, (char[25]){32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 101, 110, 116, 101, 114, 40, 41, 59, 10}};
static string s1694 = {34, (char[34]){95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 101, 120, 105, 116, 40, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 105, 100, 95}};
static string s1695 = {21, (char[21]){44, 32, 95, 95, 108, 97, 99, 101, 95, 97, 114, 101, 110, 97, 95, 115, 97, 118, 101, 100, 95}};
static string s1696 = {3, (char[3]){41, 59, 10}};
static string s1697 = {2, (char[2]){123, 10}};
static string s1698 = {32, (char[32]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 108, 111, 110, 103, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95}};
static string s1699 = {25, (char[25]){32, 61, 32, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 101, 110, 116, 101, 114, 40, 41, 59, 10}};
static string s1700 = {14, (char[14]){98, 111, 111, 108, 32, 95, 95, 108, 97, 99, 101, 95, 100, 95}};
static string s1701 = {1, (char[1]){95}};
static string s1702 = {10, (char[10]){32, 61, 32, 102, 97, 108, 115, 101, 59, 10}};
static string s1703 = {31, (char[31]){95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95, 101, 120, 105, 116, 40, 95, 95, 108, 97, 99, 101, 95, 115, 99, 111, 112, 101, 95}};
static string s1704 = {3, (char[3]){41, 59, 10}};
static string s1705 = {2, (char[2]){125, 10}};
static string s1706 = {2, (char[2]){46, 99}};
static string s1707 = {21, (char[21]){116, 111, 111, 32, 109, 97, 110, 121, 32, 115, 111, 117, 114, 99, 101, 32, 102, 105, 108, 101, 115}};
static string s1708 = {10, (char[10]){101, 114, 114, 111, 114, 46, 108, 97, 99, 101}};
static string s1709 = {8, (char[8]){78, 79, 95, 67, 79, 76, 79, 82}};
static string s1710 = {7, (char[7]){91, 48, 49, 59, 51, 49, 109}};
static string s1711 = {7, (char[7]){69, 114, 114, 111, 114, 58, 32}};
static string s1712 = {3, (char[3]){91, 48, 109}};
static string s1713 = {7, (char[7]){91, 48, 49, 59, 51, 49, 109}};
static string s1714 = {3, (char[3]){91, 48, 109}};
static string s1715 = {3, (char[3]){32, 124, 32}};
static string s1716 = {4, (char[4]){91, 51, 49, 109}};
static string s1717 = {3, (char[3]){91, 48, 109}};
static string s1718 = {1, (char[1]){58}};
static string s1719 = {18, (char[18]){58, 32, 99, 111, 109, 112, 105, 108, 101, 114, 95, 101, 114, 114, 111, 114, 58, 32}};
static string s1720 = {4, (char[4]){108, 97, 99, 101}};
static string s1721 = {7, (char[7]){85, 115, 97, 103, 101, 58, 32}};
static string s1722 = {33, (char[33]){32, 91, 45, 111, 32, 79, 85, 84, 80, 85, 84, 93, 32, 91, 45, 73, 32, 68, 73, 82, 93, 46, 46, 46, 32, 70, 73, 76, 69, 78, 65, 77, 69}};
static string s1723 = {3, (char[3]){111, 117, 116}};
static string s1724 = {0, (char[0]){}};
static string s1725 = {2, (char[2]){45, 111}};
static string s1726 = {2, (char[2]){45, 73}};
static string s1727 = {16, (char[16]){85, 110, 107, 110, 111, 119, 110, 32, 111, 112, 116, 105, 111, 110, 58, 32}};
static string s1728 = {27, (char[27]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 101, 120, 116, 114, 97, 32, 97, 114, 103, 117, 109, 101, 110, 116, 58, 32}};
static string s1729 = {9, (char[9]){76, 65, 67, 69, 95, 80, 65, 84, 72}};
int main(int argc, char** argv) {
	_lace_main(argc, argv);
}

static void __lace_puts_err(const char* s) {
    unsigned long n = 0;
    while (s[n] != 0) { n = n + 1; }
    (void)write(2, (unsigned char*)s, (int)n);
}
static void __lace_put_int_err(int v) {
    char buf[24];
    int n = 0;
    if (v == 0) { (void)write(2, (unsigned char*)"0", 1); return; }
    if (v < 0) { (void)write(2, (unsigned char*)"-", 1); v = 0 - v; }
    while (v > 0) { buf[n] = (char)('0' + (v % 10)); v = v / 10; n = n + 1; }
    while (n > 0) { n = n - 1; (void)write(2, (unsigned char*)&buf[n], 1); }
}
static void __lace_panic(const char* kind, const char* file, int line) __attribute__((noreturn));
static void __lace_panic(const char* kind, const char* file, int line) {
    __lace_puts_err("runtime panic: ");
    __lace_puts_err(kind);
    __lace_puts_err(" at ");
    __lace_puts_err(file);
    __lace_puts_err(":");
    __lace_put_int_err(line);
    __lace_puts_err("\n");
    exit(101);
    __builtin_unreachable();
}
#define __LACE_KIND_BORROW 1ULL
#define __LACE_KIND_HEAP 2ULL
#define __LACE_KIND_ARENA 3ULL
#define __LACE_KIND_RAW 4ULL
static unsigned long long __lace_scope_counter = 0;
static unsigned char* __lace_scope_active = 0;
static unsigned long long __lace_scope_cap = 0;
static unsigned long long __lace_scope_enter(void) {
    unsigned long long id = ++__lace_scope_counter;
    if (id >= __lace_scope_cap) {
        unsigned long long newcap = __lace_scope_cap == 0 ? 64 : __lace_scope_cap * 2;
        if (newcap <= id) { newcap = id + 16; }
        unsigned char* p = (unsigned char*)realloc(__lace_scope_active, (unsigned long)newcap);
        if (p == 0) { __lace_panic("allocation failed", "<runtime>", 0); }
        memset(p + __lace_scope_cap, 0, (unsigned long)(newcap - __lace_scope_cap));
        __lace_scope_active = p;
        __lace_scope_cap = newcap;
    }
    __lace_scope_active[id] = 1;
    return id;
}
static void __lace_scope_exit(unsigned long long id) {
    if (id > 0 && id < __lace_scope_cap) { __lace_scope_active[id] = 0; }
}
static int __lace_scope_is_active(unsigned long long id) {
    if (id == 0) { return 1; }
    return id < __lace_scope_cap && __lace_scope_active[id] != 0;
}
typedef struct {
    void* payload;
    unsigned long long generation;
    unsigned long long owner;
    unsigned long long next_free;
} __Lace_Slot;
static __Lace_Slot* __lace_slots = 0;
static unsigned long long __lace_slot_count = 0;
static unsigned long long __lace_slot_cap = 0;
static unsigned long long __lace_free_head = 0;
typedef struct {
    unsigned long long* slots;
    unsigned long long count;
    unsigned long long cap;
    unsigned char active;
} __Lace_Arena;
static __Lace_Arena* __lace_arenas = 0;
static unsigned long long __lace_arena_count = 0;
static unsigned long long __lace_arena_cap = 0;
static unsigned long long __lace_current_arena = 0;
static unsigned long long __lace_arena_enter(void) {
    unsigned long long id = __lace_arena_count + 1;
    if (id >= __lace_arena_cap) {
        unsigned long long newcap = __lace_arena_cap == 0 ? 16 : __lace_arena_cap * 2;
        if (newcap <= id) { newcap = id + 8; }
        __Lace_Arena* na = (__Lace_Arena*)realloc(__lace_arenas, (unsigned long)(newcap * sizeof(__Lace_Arena)));
        if (na == 0) { __lace_panic("allocation failed", "<runtime>", 0); }
        memset(na + __lace_arena_cap, 0, (unsigned long)((newcap - __lace_arena_cap) * sizeof(__Lace_Arena)));
        __lace_arenas = na;
        __lace_arena_cap = newcap;
    }
    __lace_arena_count = id;
    __lace_arenas[id].slots = 0;
    __lace_arenas[id].count = 0;
    __lace_arenas[id].cap = 0;
    __lace_arenas[id].active = 1;
    __lace_current_arena = id;
    return id;
}
static void __lace_arena_exit(unsigned long long id, unsigned long long prev) {
    if (id == 0 || id > __lace_arena_count || !__lace_arenas[id].active) {
        __lace_panic("invalid arena release", "<runtime>", 0);
    }
    __Lace_Arena* a = &__lace_arenas[id];
    for (unsigned long long i = 0; i < a->count; i++) {
        unsigned long long idx = a->slots[i];
        if (idx > 0 && idx <= __lace_slot_count && __lace_slots[idx].owner == id) {
            if (__lace_slots[idx].payload != 0) { free(__lace_slots[idx].payload); }
            __lace_slots[idx].payload = 0;
            __lace_slots[idx].generation = __lace_slots[idx].generation + 1;
            __lace_slots[idx].next_free = __lace_free_head;
            __lace_free_head = idx;
        }
    }
    free(a->slots);
    a->slots = 0;
    a->count = 0;
    a->cap = 0;
    a->active = 0;
    __lace_current_arena = prev;
}
static __lace_access __lace_heap_new(unsigned long long size, const char* file, int line) {
    unsigned long long idx = 0;
    if (__lace_free_head != 0) {
        idx = __lace_free_head;
        __lace_free_head = __lace_slots[idx].next_free;
        __lace_slots[idx].next_free = 0;
    } else {
        idx = __lace_slot_count + 1;
        if (idx >= __lace_slot_cap) {
            unsigned long long newcap = __lace_slot_cap == 0 ? 64 : __lace_slot_cap * 2;
            if (newcap <= idx) { newcap = idx + 16; }
            __Lace_Slot* ns = (__Lace_Slot*)realloc(__lace_slots, (unsigned long)(newcap * sizeof(__Lace_Slot)));
            if (ns == 0) { __lace_panic("allocation failed", file, line); }
            memset(ns + __lace_slot_cap, 0, (unsigned long)((newcap - __lace_slot_cap) * sizeof(__Lace_Slot)));
            __lace_slots = ns;
            __lace_slot_cap = newcap;
            __lace_slots[idx].generation = 1;
        }
        __lace_slot_count = idx;
    }
    void* payload = calloc(1, (unsigned long)size);
    if (payload == 0) { __lace_panic("allocation failed", file, line); }
    __lace_slots[idx].payload = payload;
    unsigned long long owner = 0;
    unsigned long long kind = __LACE_KIND_HEAP;
    if (__lace_current_arena != 0 && __lace_current_arena <= __lace_arena_count && __lace_arenas[__lace_current_arena].active) {
        owner = __lace_current_arena;
        kind = __LACE_KIND_ARENA;
        __Lace_Arena* ar = &__lace_arenas[owner];
        if (ar->count >= ar->cap) {
            unsigned long long newcap = ar->cap == 0 ? 16 : ar->cap * 2;
            if (newcap <= ar->count) { newcap = ar->count + 8; }
            unsigned long long* ns = (unsigned long long*)realloc(ar->slots, (unsigned long)(newcap * sizeof(unsigned long long)));
            if (ns == 0) { __lace_panic("allocation failed", file, line); }
            ar->slots = ns;
            ar->cap = newcap;
        }
        ar->slots[ar->count] = idx;
        ar->count = ar->count + 1;
    }
    __lace_slots[idx].owner = owner;
    unsigned long long gen = __lace_slots[idx].generation;
    __lace_access h;
    h.data = idx;
    h.meta = kind | (gen << 3);
    return h;
}
static void* __lace_heap_payload_for_init(__lace_access h) {
    unsigned long long idx = h.data;
    if (idx == 0 || idx > __lace_slot_count) { return 0; }
    return __lace_slots[idx].payload;
}
static __lace_access __lace_make_borrow(void* addr, unsigned long long scope) {
    __lace_access h;
    h.data = (unsigned long long)(unsigned long)addr;
    h.meta = __LACE_KIND_BORROW | (scope << 3);
    return h;
}
static __lace_access __lace_make_raw(void* addr) {
    __lace_access h;
    h.data = (unsigned long long)(unsigned long)addr;
    h.meta = __LACE_KIND_RAW;
    return h;
}
static int __lace_ptr_is_nil(__lace_access h) {
    return h.data == 0;
}
static int __lace_ptr_eq(__lace_access a, __lace_access b) {
    return a.data == b.data && a.meta == b.meta;
}
static void* __lace_access_raw_addr(__lace_access h) {
    unsigned long long kind = h.meta & 7ULL;
    if (kind == __LACE_KIND_HEAP || kind == __LACE_KIND_ARENA) {
        unsigned long long idx = h.data;
        if (idx == 0 || idx > __lace_slot_count) { return 0; }
        __Lace_Slot* slot = &__lace_slots[idx];
        if (kind == __LACE_KIND_ARENA) { unsigned long long ow = slot->owner; if (ow == 0 || ow > __lace_arena_count || !__lace_arenas[ow].active) { return 0; } }
        unsigned long long gen = h.meta >> 3;
        if (slot->payload == 0 || slot->generation != gen) { return 0; }
        return slot->payload;
    }
    return (void*)(unsigned long)h.data;
}
static void* __lace_access_deref(__lace_access h, const char* file, int line) {
    unsigned long long kind = h.meta & 7ULL;
    if (h.data == 0) { __lace_panic("null pointer dereference", file, line); }
    if (kind == __LACE_KIND_BORROW) {
        unsigned long long scope = h.meta >> 3;
        if (!__lace_scope_is_active(scope)) { __lace_panic("stale borrow (scope expired)", file, line); }
        return (void*)(unsigned long)h.data;
    }
    if (kind == __LACE_KIND_HEAP || kind == __LACE_KIND_ARENA) {
        unsigned long long idx = h.data;
        if (idx == 0 || idx > __lace_slot_count) { __lace_panic("stale handle", file, line); }
        __Lace_Slot* slot = &__lace_slots[idx];
        if (kind == __LACE_KIND_ARENA) {
            unsigned long long ow = slot->owner;
            if (ow == 0 || ow > __lace_arena_count || !__lace_arenas[ow].active) { __lace_panic("arena released", file, line); }
        }
        unsigned long long gen = h.meta >> 3;
        if (slot->payload == 0 || slot->generation != gen) { __lace_panic("stale handle", file, line); }
        return slot->payload;
    }
    if (kind == __LACE_KIND_RAW) { __lace_panic("raw pointer requires unchecked", file, line); }
    __lace_panic("invalid pointer", file, line);
    return 0;
}
static void __lace_ptr_release(__lace_access h, const char* file, int line) {
    unsigned long long kind = h.meta & 7ULL;
    if (h.data == 0) { __lace_panic("invalid release", file, line); }
    if (kind == __LACE_KIND_BORROW) { __lace_panic("cannot release borrowed pointer", file, line); }
    if (kind == __LACE_KIND_RAW) { __lace_panic("cannot release raw pointer", file, line); }
    if (kind == __LACE_KIND_ARENA) { __lace_panic("cannot release arena object", file, line); }
    if (kind != __LACE_KIND_HEAP) { __lace_panic("cannot release this handle", file, line); }
    unsigned long long idx = h.data;
    if (idx == 0 || idx > __lace_slot_count) { __lace_panic("stale handle", file, line); }
    __Lace_Slot* slot = &__lace_slots[idx];
    unsigned long long gen = h.meta >> 3;
    if (slot->payload == 0 || slot->generation != gen) { __lace_panic("stale handle", file, line); }
    free(slot->payload);
    slot->payload = 0;
    slot->generation = slot->generation + 1;
    slot->next_free = __lace_free_head;
    __lace_free_head = idx;
}
#define __lace_check_index(idx, len, file, line) ({ __typeof__(idx) __lace_i = (idx); __typeof__(len) __lace_n = (len); if ((unsigned long long)__lace_i >= (unsigned long long)__lace_n) __lace_panic("index out of bounds", file, line); __lace_i; })
#define __lace_check_deref(p, file, line) ({ __typeof__(p) __lace_p = (p); if (__lace_p == 0) __lace_panic("null pointer dereference", file, line); __lace_p; })
#define __lace_dyn_addr(base, idx, file, line) ({ __typeof__(base) __lace_b = (base); __typeof__(idx) __lace_i = (idx); unsigned long __lace_n = (__lace_b != 0) ? get_meta(__lace_b)->size : 0; if ((unsigned long long)__lace_i >= (unsigned long long)__lace_n) __lace_panic("index out of bounds", file, line); &__lace_b[__lace_i]; })
#define __lace_add(a, b, file, line) ({ __typeof__(a) __lace_a = (a); __typeof__(b) __lace_b = (b); __typeof__(__lace_a) __lace_r; if (__builtin_add_overflow(__lace_a, __lace_b, &__lace_r)) __lace_panic("integer overflow", file, line); __lace_r; })
#define __lace_sub(a, b, file, line) ({ __typeof__(a) __lace_a = (a); __typeof__(b) __lace_b = (b); __typeof__(__lace_a) __lace_r; if (__builtin_sub_overflow(__lace_a, __lace_b, &__lace_r)) __lace_panic("integer overflow", file, line); __lace_r; })
#define __lace_mul(a, b, file, line) ({ __typeof__(a) __lace_a = (a); __typeof__(b) __lace_b = (b); __typeof__(__lace_a) __lace_r; if (__builtin_mul_overflow(__lace_a, __lace_b, &__lace_r)) __lace_panic("integer overflow", file, line); __lace_r; })
#define __lace_neg(a, file, line) ({ __typeof__(a) __lace_a = (a); __typeof__(__lace_a) __lace_r; if (__builtin_sub_overflow((__typeof__(__lace_a))0, __lace_a, &__lace_r)) __lace_panic("integer overflow", file, line); __lace_r; })
#define __lace_div_s(a, b, file, line) ({ __typeof__(a) __lace_a = (a); __typeof__(b) __lace_b = (b); if (__lace_b == 0) __lace_panic("division by zero", file, line); __typeof__(__lace_a) __lace_r; if (__lace_b == -1) { if (__builtin_sub_overflow((__typeof__(__lace_a))0, __lace_a, &__lace_r)) __lace_panic("integer overflow", file, line); } else { __lace_r = __lace_a / __lace_b; } __lace_r; })
#define __lace_div_u(a, b, file, line) ({ __typeof__(a) __lace_a = (a); __typeof__(b) __lace_b = (b); if (__lace_b == 0) __lace_panic("division by zero", file, line); __lace_a / __lace_b; })
#define __lace_mod_s(a, b, file, line) ({ __typeof__(a) __lace_a = (a); __typeof__(b) __lace_b = (b); if (__lace_b == 0) __lace_panic("division by zero", file, line); __typeof__(__lace_a) __lace_r; if (__lace_b == -1) { __typeof__(__lace_a) __lace_tmp; if (__builtin_sub_overflow((__typeof__(__lace_a))0, __lace_a, &__lace_tmp)) __lace_panic("integer overflow", file, line); __lace_r = 0; } else { __lace_r = __lace_a % __lace_b; } __lace_r; })
#define __lace_mod_u(a, b, file, line) ({ __typeof__(a) __lace_a = (a); __typeof__(b) __lace_b = (b); if (__lace_b == 0) __lace_panic("division by zero", file, line); __lace_a % __lace_b; })
#define __lace_shl_s(a, b, bits, file, line) ({ __typeof__(a) __lace_a = (a); unsigned long long __lace_b = (unsigned long long)(b); if (__lace_b >= (unsigned long long)(bits)) __lace_panic("shift count out of range", file, line); __typeof__(__lace_a) __lace_r; if (__lace_b == 0) { __lace_r = __lace_a; } else if (__lace_b == (unsigned long long)((bits) - 1)) { if (__lace_a == 0) { __lace_r = 0; } else if (__lace_a == -1) { __lace_r = (__typeof__(__lace_a))((unsigned long long)1 << ((bits) - 1)); } else { __lace_panic("integer overflow", file, line); } } else { __typeof__(__lace_a) __lace_m = (__typeof__(__lace_a))((unsigned long long)1 << __lace_b); if (__builtin_mul_overflow(__lace_a, __lace_m, &__lace_r)) __lace_panic("integer overflow", file, line); } __lace_r; })
#define __lace_shl_u(a, b, bits, file, line) ({ __typeof__(a) __lace_a = (a); unsigned long long __lace_b = (unsigned long long)(b); if (__lace_b >= (unsigned long long)(bits)) __lace_panic("shift count out of range", file, line); __typeof__(__lace_a) __lace_r; if (__lace_b == 0) { __lace_r = __lace_a; } else { __typeof__(__lace_a) __lace_m = (__typeof__(__lace_a))((unsigned long long)1 << __lace_b); if (__builtin_mul_overflow(__lace_a, __lace_m, &__lace_r)) __lace_panic("integer overflow", file, line); } __lace_r; })
#define __lace_shr(a, b, bits, file, line) ({ __typeof__(a) __lace_a = (a); unsigned long long __lace_b = (unsigned long long)(b); if (__lace_b >= (unsigned long long)(bits)) __lace_panic("shift count out of range", file, line); __lace_a >> __lace_b; })
#define __lace_cast_ss(v, lo, hi, file, line) ({ __typeof__(v) __lace_v = (v); if ((long long)__lace_v < (long long)(lo) || (long long)__lace_v > (long long)(hi)) __lace_panic("integer cast out of range", file, line); __lace_v; })
#define __lace_cast_su(v, hi, file, line) ({ __typeof__(v) __lace_v = (v); if ((long long)__lace_v < 0 || (unsigned long long)__lace_v > (unsigned long long)(hi)) __lace_panic("integer cast out of range", file, line); __lace_v; })
#define __lace_cast_us(v, hi, file, line) ({ __typeof__(v) __lace_v = (v); if ((unsigned long long)__lace_v > (unsigned long long)(hi)) __lace_panic("integer cast out of range", file, line); __lace_v; })
#define ARRAY_INITIAL_CAPACITY 10
typedef struct {
    unsigned long type_size;
    unsigned long size;
    unsigned long capacity;
    char data[];
} Array_Metadata;
#define array_append(DA, ITEM) do { __typeof__(ITEM) __lace_item = (ITEM); Array_Metadata* array_meta = ((DA) != 0) ? get_meta(DA) : 0; if (array_meta == 0) { array_meta = (Array_Metadata*) calloc(1, sizeof(Array_Metadata) + ARRAY_INITIAL_CAPACITY * sizeof(__typeof__(*(DA)))); array_meta->type_size = sizeof(__typeof__(*(DA))); array_meta->size = 0; array_meta->capacity = ARRAY_INITIAL_CAPACITY; (DA) = (void*)array_meta->data; } if (array_meta->size >= array_meta->capacity) { unsigned long new_capacity = (array_meta->capacity == 0) ? ARRAY_INITIAL_CAPACITY : array_meta->capacity * 2; array_meta = (Array_Metadata*) realloc(array_meta, sizeof(Array_Metadata) + new_capacity * array_meta->type_size); array_meta->capacity = new_capacity; void** tmp = (void**)&DA; *tmp = array_meta->data; } memcpy((char*)DA + array_meta->size * array_meta->type_size, &__lace_item, array_meta->type_size); array_meta->size++; } while(0);
#define array_insert(DA, ITEM, INDEX) do { __typeof__(ITEM) __lace_item = (ITEM); Array_Metadata* array_meta = ((DA) != 0) ? get_meta(DA) : 0; if (array_meta == 0) { array_meta = (Array_Metadata*) calloc(1, sizeof(Array_Metadata) + ARRAY_INITIAL_CAPACITY * sizeof(__typeof__(*(DA)))); array_meta->type_size = sizeof(__typeof__(*(DA))); array_meta->size = 0; array_meta->capacity = ARRAY_INITIAL_CAPACITY; (DA) = (void*)array_meta->data; } if (array_meta->size >= array_meta->capacity) { unsigned long new_capacity = (array_meta->capacity == 0) ? ARRAY_INITIAL_CAPACITY : array_meta->capacity * 2; array_meta = (Array_Metadata*) realloc(array_meta, sizeof(Array_Metadata) + new_capacity * array_meta->type_size); array_meta->capacity = new_capacity; void** tmp = (void**)&DA; *tmp = array_meta->data; } char* data = (char*)DA; unsigned long item_size = array_meta->type_size; for (unsigned long i = array_meta->size; i > INDEX; i--) { memmove(data + i * item_size, data + (i - 1) * item_size, item_size); } memcpy((char*)DA + INDEX * array_meta->type_size, &__lace_item, array_meta->type_size); array_meta->size++; } while(0);
#define array_type_size(DA) get_meta(DA)->type_size
#define array_foreach(TYPE, ITEM, DA) for (unsigned long array_i = 0, next = 1; array_i < array_size((void**)&DA); next = !next, array_i++) for(TYPE ITEM = DA[array_i]; next; next = !next)
#define array_new(TYPE) (TYPE*)(_array_new(sizeof(TYPE)))
#define array_size(DA) _array_size((void**)&DA)
#define array_resize(DA, SIZE) _array_resize((void**)&DA, SIZE)
#define array_free(DA) do { Array_Metadata* array_meta = ((DA) != 0) ? get_meta(DA) : 0; if (array_meta != 0) { free(array_meta); } } while(0);
void* _array_new(unsigned long type_size)
{
    Array_Metadata* meta = (Array_Metadata*) calloc(1, sizeof(Array_Metadata) + ARRAY_INITIAL_CAPACITY * type_size);
    meta->type_size = type_size;
    meta->size = 0;
    meta->capacity = 0;
    return meta->data;
}
Array_Metadata* get_meta(void* da)
{
    return (Array_Metadata*)((char*)da - sizeof(Array_Metadata));
}
unsigned long _array_size(void** da)
{
    if (*da == 0) { return 0; }
    Array_Metadata* array_meta = get_meta(*da);
    return array_meta->size;
}
void _array_resize(void** da, unsigned int length)
{
    Array_Metadata* array_meta = get_meta(*da);
    array_meta->size = length;
}
bool DEBUG_MODE = false;
extern int write(int fd, unsigned char* buf, int count);
extern void exit(int code);
extern void abort();
extern void* calloc(unsigned long n, unsigned long size);
extern void* malloc(unsigned long size);
extern void* realloc(void* ptr, unsigned long size);
extern void free(void* ptr);
extern void* memset(void* ptr, int c, unsigned long n);
extern int read(int fd, void* buf, unsigned int count);
extern int open(unsigned char* pathname, int flags, unsigned int mode);
extern int close(int fd);
extern void* memcpy(void* dest, void* src, unsigned int n);
extern void* memmove(void* dest, void* src, unsigned int n);
extern int strlen(unsigned char* s);
extern int fork();
extern int execvp(unsigned char* file, unsigned char** argv);
extern int wait3(int* wstatus, int options, void* rusage);
extern int wait4(int pid, int* wstatus, int options, void* rusage);
int O_RDONLY = 0;
int O_WRONLY = 1;
int O_CREAT = 64;
int O_TRUNC = 512;
void unreachable(string msg, string file, unsigned int line)
    {
        eprintln((__lace_variadic_eprintln[]){(__lace_variadic_eprintln){._tag = 0, ._0 = s0}, (__lace_variadic_eprintln){._tag = 0, ._0 = msg}, (__lace_variadic_eprintln){._tag = 0, ._0 = s1}, (__lace_variadic_eprintln){._tag = 0, ._0 = file}, (__lace_variadic_eprintln){._tag = 0, ._0 = s2}, (__lace_variadic_eprintln){._tag = 1, ._1 = line}}, 6);
        exit(101);
    }
void todo(string msg, string file, unsigned int line)
    {
        eprintln((__lace_variadic_eprintln[]){(__lace_variadic_eprintln){._tag = 0, ._0 = s3}, (__lace_variadic_eprintln){._tag = 0, ._0 = msg}, (__lace_variadic_eprintln){._tag = 0, ._0 = s4}, (__lace_variadic_eprintln){._tag = 0, ._0 = file}, (__lace_variadic_eprintln){._tag = 0, ._0 = s5}, (__lace_variadic_eprintln){._tag = 1, ._1 = line}}, 6);
        exit(101);
    }
void panic(string msg, string file, unsigned int line)
    {
        eprintln((__lace_variadic_eprintln[]){(__lace_variadic_eprintln){._tag = 0, ._0 = s6}, (__lace_variadic_eprintln){._tag = 0, ._0 = msg}, (__lace_variadic_eprintln){._tag = 0, ._0 = s7}, (__lace_variadic_eprintln){._tag = 0, ._0 = file}, (__lace_variadic_eprintln){._tag = 0, ._0 = s8}, (__lace_variadic_eprintln){._tag = 1, ._1 = line}}, 6);
        exit(101);
    }
void assert(bool condition, string msg, string file, unsigned int line)
    {
        if (!condition)
        {
            eprintln((__lace_variadic_eprintln[]){(__lace_variadic_eprintln){._tag = 0, ._0 = s9}, (__lace_variadic_eprintln){._tag = 0, ._0 = msg}, (__lace_variadic_eprintln){._tag = 0, ._0 = s10}, (__lace_variadic_eprintln){._tag = 0, ._0 = file}, (__lace_variadic_eprintln){._tag = 0, ._0 = s11}, (__lace_variadic_eprintln){._tag = 1, ._1 = line}}, 6);
            exit(101);
        }
    }
bool is_valid_utf8(string s)
    {
        int len = (s).length;
        for(int i = 0;
(i < len);i)
        {
            unsigned char c = (s).ptr[i];
            if ((c < 128))
            {
                (i = __lace_add((int)(i), (int)(1), "core.lace", 61));
                continue;
            }
            if ((c >= 192))
            {
                if ((c <= 223))
                {
                    int tmp_next = __lace_add((int)(i), (int)(1), "core.lace", 68);
                    if ((tmp_next >= len))
                    {
                        return false;
                    }
                    unsigned char cont = ((s).ptr[tmp_next] & 192);
                    if ((cont != 128))
                    {
                        return false;
                    }
                    unsigned char over = (c & 254);
                    if ((over == 192))
                    {
                        return false;
                    }
                    (i = __lace_add((int)(tmp_next), (int)(1), "core.lace", 81));
                    continue;
                }
            }
            if ((c >= 224))
            {
                if ((c <= 239))
                {
                    int tmp_next = __lace_add((int)(i), (int)(2), "core.lace", 89);
                    if ((tmp_next >= len))
                    {
                        return false;
                    }
                    unsigned char cont1 = ((s).ptr[__lace_add((int)(i), (int)(1), "core.lace", 93)] & 192);
                    if ((cont1 != 128))
                    {
                        return false;
                    }
                    unsigned char cont2 = ((s).ptr[__lace_add((int)(i), (int)(2), "core.lace", 97)] & 192);
                    if ((cont2 != 128))
                    {
                        return false;
                    }
                    (i = __lace_add((int)(tmp_next), (int)(1), "core.lace", 103));
                    continue;
                }
            }
            if ((c >= 240))
            {
                if ((c <= 247))
                {
                    int tmp_next = __lace_add((int)(i), (int)(3), "core.lace", 111);
                    if ((tmp_next >= len))
                    {
                        return false;
                    }
                    unsigned char cont1 = ((s).ptr[__lace_add((int)(i), (int)(1), "core.lace", 115)] & 192);
                    if ((cont1 != 128))
                    {
                        return false;
                    }
                    unsigned char cont2 = ((s).ptr[__lace_add((int)(i), (int)(2), "core.lace", 119)] & 192);
                    if ((cont2 != 128))
                    {
                        return false;
                    }
                    unsigned char cont3 = ((s).ptr[__lace_add((int)(i), (int)(3), "core.lace", 123)] & 192);
                    if ((cont3 != 128))
                    {
                        return false;
                    }
                    (i = __lace_add((int)(tmp_next), (int)(1), "core.lace", 128));
                    continue;
                }
            }
            return false;
        }
        return true;
    }
string read_file_to_string(string filename)
    {
        String_Builder sb = {0};
        int fd = open((filename).ptr, O_RDONLY, 0);
        if ((fd < 0))
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s12}, (__lace_variadic_println){._tag = 0, ._0 = filename}, (__lace_variadic_println){._tag = 0, ._0 = s13}}, 3);
            panic(s14, s15, 145);
        }
        unsigned char c[1] = {0};
        int len = 0;
        int bytes_read = read(fd, (&(c)), sizeof(c));
        if ((bytes_read > 0))
        {
            sb_push((&(sb)), c[0]);
            (len = __lace_add((int)(len), (int)(1), "core.lace", 152));
        }
        while((bytes_read > 0))
        {
            (bytes_read = read(fd, (&(c)), sizeof(c)));
            sb_push((&(sb)), c[0]);
            (len = __lace_add((int)(len), (int)(1), "core.lace", 157));
        }
        string ret = (string){len,(sb).chars};
        close(fd);
        return ret;
    }
void write_string_to_file(string content, string filename)
    {
        int fd = open((filename).ptr, (O_WRONLY | (O_CREAT | O_TRUNC)), 420);
        write(fd, (content).ptr, (content).length);
        close(fd);
    }
void write_string_builder_to_file(String_Builder* sb, string filename)
    {
        if (((sb)->chars[__lace_sub((unsigned int)((sb)->length), (unsigned int)(1), "core.lace", 172)] != 0))
        {
            sb_push(sb, 0);
        }
        string tmp_str = (string){__lace_sub((unsigned int)((sb)->length), (unsigned int)(1), "core.lace", 175),(sb)->chars};
        write_string_to_file(tmp_str, filename);
    }
unsigned char fgetc(int fd)
    {
        unsigned char c[1] = {0};
        int bytes_read = read(fd, (&(c)), sizeof(c));
        if ((bytes_read > 0))
        {
            return c[0];
        }
        else
        {
            return 0;
        }
    }
void putc(unsigned char c)
    {
        unsigned char buf[1] = {c};
        write(1, buf, 1);
    }
unsigned int SB_INITIAL_CAPACITY = 10;
void sb_push(String_Builder* sb, unsigned char c)
    {
        if ((__lace_add((unsigned int)((sb)->length), (unsigned int)(1), "core.lace", 203) >= (sb)->capacity))
        {
            unsigned int new_capacity = 0;
            if (((sb)->capacity == 0))
            {
                (new_capacity = SB_INITIAL_CAPACITY);
            }
            else
            {
                (new_capacity = __lace_mul((unsigned int)((sb)->capacity), (unsigned int)(2), "core.lace", 208));
            }
            unsigned char* p = realloc((sb)->chars, __lace_mul((unsigned int)(new_capacity), (unsigned int)(sizeof(char)), "core.lace", 210));
            if ((p == 0))
            {
                write(1, (s16).ptr, 18);
                exit(1);
            }
            memset((p + (sb)->length), 0, (sb)->capacity);
            ((sb)->chars = p);
            ((sb)->capacity = new_capacity);
        }
        ((sb)->chars[(sb)->length] = c);
        ((sb)->chars[__lace_add((unsigned int)((sb)->length), (unsigned int)(1), "core.lace", 220)] = 0);
        ((sb)->length = __lace_add((unsigned int)((sb)->length), (unsigned int)(1), "core.lace", 221));
    }
void sb_push_str(String_Builder* sb, string str)
    {
        for(int i = 0;
(i < (str).length);(i = __lace_add((long)(i), (long)(1), "core.lace", 225)))
        {
            if (((str).ptr[i] == 0))
            {
                break;
            }
            sb_push(sb, (str).ptr[i]);
        }
    }
void sb_push_int(String_Builder* sb, long num)
    {
        if ((num == 0))
        {
            sb_push(sb, 48);
            return;        }
        unsigned char buf[20] = {0};
        int len = 0;
        int remainder = 0;
        for(int i = 0;
(num > 0);(i = __lace_add((long)(i), (long)(1), "core.lace", 241)))
        {
            assert((i != 20), s17, s18, 242);
            (remainder = __lace_mod_s((long)(num), (long)(10), "core.lace", 243));
            (buf[__lace_check_index(i, 20, "core.lace", 244)] = __lace_add((long)(48), (long)(remainder), "core.lace", 244));
            (num = __lace_div_s((long)(num), (long)(10), "core.lace", 245));
            (len = __lace_add((int)(len), (int)(1), "core.lace", 246));
        }
        for(int i = __lace_sub((int)(len), (int)(1), "core.lace", 249);
(i >= 0);(i = __lace_sub((long)(i), (long)(1), "core.lace", 249)))
        {
            sb_push(sb, buf[__lace_check_index(i, 20, "core.lace", 250)]);
        }
    }
string sb_to_string(String_Builder* sb)
    {
        unsigned char* ptr = 0;
        (ptr = calloc(__lace_add((unsigned int)((sb)->length), (unsigned int)(1), "core.lace", 256), sizeof(char)));
        for(int i = 0;
(i < (sb)->length);(i = __lace_add((long)(i), (long)(1), "core.lace", 257)))
        {
            (ptr[i] = (sb)->chars[i]);
        }
        (ptr[(sb)->length] = 0);
        string ret = (string){(sb)->length,ptr};
        return ret;
    }
void sb_clear(String_Builder* sb)
    {
        ((sb)->length = 0);
    }
void sb_free(String_Builder* sb)
    {
        free((sb)->chars);
        ((sb)->length = 0);
        ((sb)->chars = 0);
        ((sb)->capacity = 0);
    }
bool strcmp(string a, string b)
    {
        if (((a).length != (b).length))
        {
            return false;
        }
        for(int i = 0;
(i < (a).length);(i = __lace_add((long)(i), (long)(1), "core.lace", 281)))
        {
            if (((a).ptr[i] != (b).ptr[i]))
            {
                return false;
            }
        }
        return true;
    }
string string_copy(string str)
    {
        unsigned char* ret_ptr = calloc((str).length, sizeof(char));
        memcpy(ret_ptr, (str).ptr, (str).length);
        string ret = (string){(str).length,ret_ptr};
        return ret;
    }
int run_process(string name, unsigned char** args)
    {
        int pid = fork();
        if ((pid == 0))
        {
            execvp((s19).ptr, args);
        }
        int status = 0;
        int ret = wait4(pid, (&(status)), 0, 0);
        return status;
    }
void sb_push_string(String_Builder* sb, string value)
    {
        for(int i = 0;
(i < (value).length);(i = __lace_add((long)(i), (long)(1), "core.lace", 312)))
        {
            unsigned char c = (value).ptr[i];
            if ((c == 0))
            {
                break;
            }
            sb_push(sb, c);
        }
    }
void sb_push_i64(String_Builder* sb, long value)
    {
        if ((value == 0))
        {
            sb_push(sb, 48);
            return;        }
        if ((value < 0))
        {
            sb_push(sb, 45);
            (value = __lace_sub((long)(0), (long)(value), "core.lace", 328));
        }
        unsigned char buf[20] = {0};
        int len = 0;
        for(int i = 0;
(value > 0);(i = __lace_add((long)(i), (long)(1), "core.lace", 332)))
        {
            long remainder = __lace_mod_s((long)(value), (long)(10), "core.lace", 333);
            (buf[__lace_check_index(i, 20, "core.lace", 334)] = __lace_add((long)(48), (long)(remainder), "core.lace", 334));
            (value = __lace_div_s((long)(value), (long)(10), "core.lace", 335));
            (len = __lace_add((int)(len), (int)(1), "core.lace", 336));
        }
        for(int i = __lace_sub((int)(len), (int)(1), "core.lace", 338);
(i >= 0);(i = __lace_sub((long)(i), (long)(1), "core.lace", 338)))
        {
            sb_push(sb, buf[__lace_check_index(i, 20, "core.lace", 339)]);
        }
    }
void sb_push_u64(String_Builder* sb, unsigned long value)
    {
        if ((value == 0))
        {
            sb_push(sb, 48);
            return;        }
        unsigned char buf[20] = {0};
        int len = 0;
        for(int i = 0;
(value > 0);(i = __lace_add((long)(i), (long)(1), "core.lace", 350)))
        {
            unsigned long remainder = __lace_mod_u((unsigned long)(value), (unsigned long)(10), "core.lace", 351);
            (buf[__lace_check_index(i, 20, "core.lace", 352)] = __lace_add((long)(48), (long)(remainder), "core.lace", 352));
            (value = __lace_div_u((unsigned long)(value), (unsigned long)(10), "core.lace", 353));
            (len = __lace_add((int)(len), (int)(1), "core.lace", 354));
        }
        for(int i = __lace_sub((int)(len), (int)(1), "core.lace", 356);
(i >= 0);(i = __lace_sub((long)(i), (long)(1), "core.lace", 356)))
        {
            sb_push(sb, buf[__lace_check_index(i, 20, "core.lace", 357)]);
        }
    }
void sb_push_bool(String_Builder* sb, bool value)
    {
        if (value)
        {
            sb_push_string(sb, s20);
        }
        else
        {
            sb_push_string(sb, s21);
        }
    }
void print(__lace_variadic_print* args, int __lace_count_args)
    {
        String_Builder sb = {0};
        for(int i = 0;
(i < __lace_count_args);(i = __lace_add((long)(i), (long)(1), "core.lace", 371)))
        {
            switch(args[__lace_check_index(i, __lace_count_args, "core.lace", 372)]._tag) {
            case 1: {
                char v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._1;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 2: {
                short v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._2;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 3: {
                int v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._3;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 4: {
                long v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._4;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 5: {
                unsigned char v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._5;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 6: {
                unsigned short v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._6;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 7: {
                unsigned int v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._7;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 8: {
                unsigned long v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._8;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 9: {
                bool v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._9;
                sb_push_bool((&(sb)), v);
                break;
            }
            case 0: {
                string v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 372)])._0;
                sb_push_string((&(sb)), v);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "core.lace", 372);
                break;
            }
            }
        }
        if (((sb).length > 0))
        {
            write(1, (sb).chars, (sb).length);
        }
        sb_free((&(sb)));
    }
void println(__lace_variadic_println* args, int __lace_count_args)
    {
        String_Builder sb = {0};
        for(int i = 0;
(i < __lace_count_args);(i = __lace_add((long)(i), (long)(1), "core.lace", 413)))
        {
            switch(args[__lace_check_index(i, __lace_count_args, "core.lace", 414)]._tag) {
            case 3: {
                char v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._3;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 4: {
                short v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._4;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 2: {
                int v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._2;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 5: {
                long v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._5;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 1: {
                unsigned char v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._1;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 6: {
                unsigned short v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._6;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 7: {
                unsigned int v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._7;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 8: {
                unsigned long v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._8;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 9: {
                bool v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._9;
                sb_push_bool((&(sb)), v);
                break;
            }
            case 0: {
                string v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 414)])._0;
                sb_push_string((&(sb)), v);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "core.lace", 414);
                break;
            }
            }
        }
        sb_push((&(sb)), 10);
        write(1, (sb).chars, (sb).length);
        sb_free((&(sb)));
    }
void eprintln(__lace_variadic_eprintln* args, int __lace_count_args)
    {
        String_Builder sb = {0};
        for(int i = 0;
(i < __lace_count_args);(i = __lace_add((long)(i), (long)(1), "core.lace", 455)))
        {
            switch(args[__lace_check_index(i, __lace_count_args, "core.lace", 456)]._tag) {
            case 2: {
                char v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._2;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 3: {
                short v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._3;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 4: {
                int v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._4;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 5: {
                long v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._5;
                sb_push_i64((&(sb)), v);
                break;
            }
            case 6: {
                unsigned char v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._6;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 7: {
                unsigned short v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._7;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 1: {
                unsigned int v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._1;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 8: {
                unsigned long v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._8;
                sb_push_u64((&(sb)), v);
                break;
            }
            case 9: {
                bool v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._9;
                sb_push_bool((&(sb)), v);
                break;
            }
            case 0: {
                string v = (args[__lace_check_index(i, __lace_count_args, "core.lace", 456)])._0;
                sb_push_string((&(sb)), v);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "core.lace", 456);
                break;
            }
            }
        }
        sb_push((&(sb)), 10);
        write(2, (sb).chars, (sb).length);
        sb_free((&(sb)));
    }
unsigned char TK_UNKNOWN = 1;
unsigned char TK_AT = 2;
unsigned char TK_PLUS = 3;
unsigned char TK_SUB = 4;
unsigned char TK_STAR = 5;
unsigned char TK_SLASH = 6;
unsigned char TK_PERCENT = 7;
unsigned char TK_SEMICOLON = 8;
unsigned char TK_ARROW = 9;
unsigned char TK_COLON = 10;
unsigned char TK_DOUBLE_COLON = 11;
unsigned char TK_AMPERSAND = 12;
unsigned char TK_DOUBLE_QUOTE = 13;
unsigned char TK_SINGLE_QUOTE = 14;
unsigned char TK_DOT = 15;
unsigned char TK_HAT = 16;
unsigned char TK_COMMA = 17;
unsigned char TK_OR = 18;
unsigned char TK_LOGICAL_OR = 19;
unsigned char TK_EQUAL = 20;
unsigned char TK_NOT_EQUAL = 21;
unsigned char TK_LT = 22;
unsigned char TK_LTE = 23;
unsigned char TK_SHORT_ASSIGN = 24;
unsigned char TK_ASSIGN = 25;
unsigned char TK_GT = 26;
unsigned char TK_GTE = 27;
unsigned char TK_NOT = 28;
unsigned char TK_OPEN_PAREN = 29;
unsigned char TK_CLOSE_PAREN = 30;
unsigned char TK_OPEN_CURLY = 31;
unsigned char TK_CLOSE_CURLY = 32;
unsigned char TK_OPEN_SQUARE = 33;
unsigned char TK_CLOSE_SQUARE = 34;
unsigned char TK_TYPE = 35;
unsigned char TK_STRUCT = 36;
unsigned char TK_IMPORT = 37;
unsigned char TK_DEFER = 38;
unsigned char TK_FOR = 39;
unsigned char TK_IN = 40;
unsigned char TK_IF = 41;
unsigned char TK_ELSE = 42;
unsigned char TK_PROC = 43;
unsigned char TK_RETURN = 44;
unsigned char TK_INCLUDE = 45;
unsigned char TK_WORD = 46;
unsigned char TK_NUMBER = 47;
unsigned char TK_BREAK = 48;
unsigned char TK_FAT_ARROW = 49;
unsigned char TK_CHOICE = 50;
unsigned char TK_MATCH = 51;
unsigned char TK_LOGICAL_AND = 52;
unsigned char TK_LEFT_SHIFT = 53;
unsigned char TK_RIGHT_SHIFT = 54;
unsigned char TK_TILDE = 55;
unsigned char TK_ADD_ASSIGN = 56;
unsigned char TK_SUB_ASSIGN = 57;
unsigned char TK_DEREF = 58;
unsigned char TK_CONTINUE = 59;
unsigned char TK_CAST = 60;
unsigned char TK_ELLIPSIS = 61;
string clone_string(string str)
    {
        unsigned char* ptr = 0;
        (ptr = calloc(__lace_add((unsigned int)((str).length), (unsigned int)(1), "tokenize.lace", 75), sizeof(char)));
        for(int i = 0;
(i < (str).length);(i = __lace_add((long)(i), (long)(1), "tokenize.lace", 76)))
        {
            (ptr[i] = (str).ptr[i]);
        }
        (ptr[(str).length] = 0);
        string ret = (string){(str).length,ptr};
        return ret;
    }
Token create_token(int x, int y, string str, string filename)
    {
        unsigned char tt = get_tt(str);
        Token ret = (Token){x,y,clone_string(str),tt,filename};
        return ret;
    }
int is_whitespace(unsigned char c)
    {
        if (((c == 32) || ((c == 10) || (c == 9))))
        {
            return true;
        }
        return false;
    }
unsigned char get_delim_tt(unsigned char c)
    {
        if ((c == 64))
        {
            return TK_AT;
        }
        else
if ((c == 43))
        {
            return TK_PLUS;
        }
        else
if ((c == 45))
        {
            return TK_SUB;
        }
        else
if ((c == 42))
        {
            return TK_STAR;
        }
        else
if ((c == 94))
        {
            return TK_HAT;
        }
        else
if ((c == 47))
        {
            return TK_SLASH;
        }
        else
if ((c == 37))
        {
            return TK_PERCENT;
        }
        else
if ((c == 59))
        {
            return TK_SEMICOLON;
        }
        else
if ((c == 34))
        {
            return TK_DOUBLE_QUOTE;
        }
        else
if ((c == 44))
        {
            return TK_COMMA;
        }
        else
if ((c == 33))
        {
            return TK_NOT;
        }
        else
if ((c == 40))
        {
            return TK_OPEN_PAREN;
        }
        else
if ((c == 41))
        {
            return TK_CLOSE_PAREN;
        }
        else
if ((c == 58))
        {
            return TK_COLON;
        }
        else
if ((c == 61))
        {
            return TK_ASSIGN;
        }
        else
if ((c == 60))
        {
            return TK_LT;
        }
        else
if ((c == 62))
        {
            return TK_GT;
        }
        else
if ((c == 38))
        {
            return TK_AMPERSAND;
        }
        else
if ((c == 91))
        {
            return TK_OPEN_SQUARE;
        }
        else
if ((c == 93))
        {
            return TK_CLOSE_SQUARE;
        }
        else
if ((c == 123))
        {
            return TK_OPEN_CURLY;
        }
        else
if ((c == 125))
        {
            return TK_CLOSE_CURLY;
        }
        else
if ((c == 124))
        {
            return TK_OR;
        }
        else
if ((c == 39))
        {
            return TK_SINGLE_QUOTE;
        }
        else
if ((c == 46))
        {
            return TK_DOT;
        }
        else
if ((c == 126))
        {
            return TK_TILDE;
        }
        return TK_UNKNOWN;
    }
unsigned char get_keyword_tt(string str)
    {
        if (strcmp(str, s22))
        {
            return TK_FOR;
        }
        else
if (strcmp(str, s23))
        {
            return TK_IF;
        }
        else
if (strcmp(str, s24))
        {
            return TK_ELSE;
        }
        else
if (strcmp(str, s25))
        {
            return TK_PROC;
        }
        else
if (strcmp(str, s26))
        {
            return TK_RETURN;
        }
        else
if (strcmp(str, s27))
        {
            return TK_IN;
        }
        else
if (strcmp(str, s28))
        {
            return TK_INCLUDE;
        }
        else
if (strcmp(str, s29))
        {
            return TK_DEFER;
        }
        else
if (strcmp(str, s30))
        {
            return TK_TYPE;
        }
        else
if (strcmp(str, s31))
        {
            return TK_STRUCT;
        }
        else
if (strcmp(str, s32))
        {
            return TK_IMPORT;
        }
        else
if (strcmp(str, s33))
        {
            return TK_MATCH;
        }
        else
if (strcmp(str, s34))
        {
            return TK_CHOICE;
        }
        else
if (strcmp(str, s35))
        {
            return TK_CONTINUE;
        }
        else
if (strcmp(str, s36))
        {
            return TK_CAST;
        }
        else
if (strcmp(str, s37))
        {
            return TK_BREAK;
        }
        else
        {
            return TK_UNKNOWN;
        }
    }
unsigned char get_double_delim_tt(unsigned char c, unsigned char p)
    {
        if (((c == 58) && (p == 61)))
        {
            return TK_SHORT_ASSIGN;
        }
        else
if (((c == 58) && (p == 58)))
        {
            return TK_DOUBLE_COLON;
        }
        else
if (((c == 61) && (p == 61)))
        {
            return TK_EQUAL;
        }
        else
if (((c == 45) && (p == 62)))
        {
            return TK_ARROW;
        }
        else
if (((c == 60) && (p == 61)))
        {
            return TK_LTE;
        }
        else
if (((c == 62) && (p == 61)))
        {
            return TK_GTE;
        }
        else
if (((c == 33) && (p == 61)))
        {
            return TK_NOT_EQUAL;
        }
        else
if (((c == 124) && (p == 124)))
        {
            return TK_LOGICAL_OR;
        }
        else
if (((c == 38) && (p == 38)))
        {
            return TK_LOGICAL_AND;
        }
        else
if (((c == 61) && (p == 62)))
        {
            return TK_FAT_ARROW;
        }
        else
if (((c == 62) && (p == 62)))
        {
            return TK_RIGHT_SHIFT;
        }
        else
if (((c == 60) && (p == 60)))
        {
            return TK_LEFT_SHIFT;
        }
        else
if (((c == 43) && (p == 61)))
        {
            return TK_ADD_ASSIGN;
        }
        else
if (((c == 45) && (p == 61)))
        {
            return TK_SUB_ASSIGN;
        }
        else
if (((c == 46) && (p == 42)))
        {
            return TK_DEREF;
        }
        else
        {
            return TK_UNKNOWN;
        }
    }
unsigned char is_double_delim(unsigned char c, unsigned char p)
    {
        if (((c == 58) && (p == 61)))
        {
            return true;
        }
        else
if (((c == 58) && (p == 58)))
        {
            return true;
        }
        else
if (((c == 61) && (p == 61)))
        {
            return true;
        }
        else
if (((c == 45) && (p == 62)))
        {
            return true;
        }
        else
if (((c == 60) && (p == 61)))
        {
            return true;
        }
        else
if (((c == 62) && (p == 61)))
        {
            return true;
        }
        else
if (((c == 33) && (p == 61)))
        {
            return true;
        }
        else
if (((c == 124) && (p == 124)))
        {
            return true;
        }
        else
if (((c == 38) && (p == 38)))
        {
            return true;
        }
        else
if (((c == 61) && (p == 62)))
        {
            return true;
        }
        else
if (((c == 62) && (p == 62)))
        {
            return true;
        }
        else
if (((c == 60) && (p == 60)))
        {
            return true;
        }
        else
if (((c == 43) && (p == 61)))
        {
            return true;
        }
        else
if (((c == 45) && (p == 61)))
        {
            return true;
        }
        else
if (((c == 46) && (p == 42)))
        {
            return true;
        }
        else
        {
            return false;
        }
    }
bool is_digit(unsigned char c)
    {
        if ((c == 48))
        {
            return true;
        }
        else
if ((c == 49))
        {
            return true;
        }
        else
if ((c == 50))
        {
            return true;
        }
        else
if ((c == 51))
        {
            return true;
        }
        else
if ((c == 52))
        {
            return true;
        }
        else
if ((c == 53))
        {
            return true;
        }
        else
if ((c == 54))
        {
            return true;
        }
        else
if ((c == 55))
        {
            return true;
        }
        else
if ((c == 56))
        {
            return true;
        }
        else
if ((c == 57))
        {
            return true;
        }
        return false;
    }
bool is_hex_digit(unsigned char c)
    {
        if (((c >= 48) && (c <= 57)))
        {
            return true;
        }
        else
if (((c >= 65) && (c <= 70)))
        {
            return true;
        }
        else
if (((c >= 97) && (c <= 102)))
        {
            return true;
        }
        else
        {
            return false;
        }
    }
bool is_number(string str)
    {
        if ((((str).length > 2) && (((str).ptr[0] == 48) && ((str).ptr[1] == 120))))
        {
            for(int i = 2;
(i < (str).length);(i = __lace_add((long)(i), (long)(1), "tokenize.lace", 306)))
            {
                if (!is_hex_digit((str).ptr[i]))
                {
                    return false;
                }
            }
        }
        else
        {
            for(int i = 0;
(i < (str).length);(i = __lace_add((long)(i), (long)(1), "tokenize.lace", 312)))
            {
                if (!is_digit((str).ptr[i]))
                {
                    return false;
                }
            }
        }
        return true;
    }
unsigned char get_tt(string tok)
    {
        if (((tok).length == 1))
        {
            unsigned char tt = get_delim_tt((tok).ptr[0]);
            if ((tt != TK_UNKNOWN))
            {
                return tt;
            }
        }
        else
if (((tok).length == 2))
        {
            unsigned char c = (tok).ptr[0];
            unsigned char p = (tok).ptr[1];
            unsigned char tt = get_double_delim_tt(c, p);
            if ((tt != TK_UNKNOWN))
            {
                return tt;
            }
        }
        if (strcmp(tok, s38))
        {
            return TK_ELLIPSIS;
        }
        if (is_number(tok))
        {
            return TK_NUMBER;
        }
        else
if (is_valid_utf8(tok))
        {
            unsigned char tt = get_keyword_tt(tok);
            if ((tt != TK_UNKNOWN))
            {
                return tt;
            }
            else
            {
                return TK_WORD;
            }
        }
        else
        {
            return TK_UNKNOWN;
        }
    }
bool is_delim(unsigned char c)
    {
        if ((c == 64))
        {
            return true;
        }
        else
if ((c == 43))
        {
            return true;
        }
        else
if ((c == 45))
        {
            return true;
        }
        else
if ((c == 42))
        {
            return true;
        }
        else
if ((c == 94))
        {
            return true;
        }
        else
if ((c == 47))
        {
            return true;
        }
        else
if ((c == 37))
        {
            return true;
        }
        else
if ((c == 59))
        {
            return true;
        }
        else
if ((c == 34))
        {
            return true;
        }
        else
if ((c == 44))
        {
            return true;
        }
        else
if ((c == 33))
        {
            return true;
        }
        else
if ((c == 40))
        {
            return true;
        }
        else
if ((c == 41))
        {
            return true;
        }
        else
if ((c == 58))
        {
            return true;
        }
        else
if ((c == 61))
        {
            return true;
        }
        else
if ((c == 60))
        {
            return true;
        }
        else
if ((c == 62))
        {
            return true;
        }
        else
if ((c == 38))
        {
            return true;
        }
        else
if ((c == 91))
        {
            return true;
        }
        else
if ((c == 93))
        {
            return true;
        }
        else
if ((c == 123))
        {
            return true;
        }
        else
if ((c == 125))
        {
            return true;
        }
        else
if ((c == 124))
        {
            return true;
        }
        else
if ((c == 39))
        {
            return true;
        }
        else
if ((c == 46))
        {
            return true;
        }
        else
if ((c == 126))
        {
            return true;
        }
        return false;
    }
Token* tokenize(string* src, string filename)
    {
        int x = 0;
        int y = 1;
        int token_start_x = 0;
        String_Builder current_string = {0};
        Token* ret = array_new(Token);
        for(int i = 0;
(i < (src)->length);(i = __lace_add((long)(i), (long)(1), "tokenize.lace", 417)))
        {
            unsigned char c = (src)->ptr[i];
            unsigned char p = 0;
            if ((__lace_add((int)(i), (int)(1), "tokenize.lace", 420) >= (src)->length))
            {
                if (((current_string).length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                if (is_delim(c))
                {
                    (token_start_x = x);
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                }
                break;
            }
            else
            {
                (p = (src)->ptr[__lace_add((int)(i), (int)(1), "tokenize.lace", 433)]);
            }
            if ((c == 10))
            {
                if (((current_string).length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                (x = 0);
                (y = __lace_add((int)(y), (int)(1), "tokenize.lace", 443));
            }
            else
if (is_whitespace(c))
            {
                if (((current_string).length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 451));
            }
            else
if ((c == 35))
            {
                if (((current_string).length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 459));
                (c = (src)->ptr[i]);
                (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 461));
                (token_start_x = x);
                (p = (src)->ptr[__lace_add((int)(i), (int)(1), "tokenize.lace", 463)]);
                while((!is_delim(p) && !is_whitespace(p)))
                {
                    sb_push((&(current_string)), c);
                    (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 466));
                    (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 467));
                    (c = (src)->ptr[i]);
                    if ((i >= __lace_add((unsigned int)((src)->length), (unsigned int)(1), "tokenize.lace", 469)))
                    {
                        panic(s39, s40, 470);
                    }
                    (p = (src)->ptr[__lace_add((int)(i), (int)(1), "tokenize.lace", 472)]);
                }
                sb_push((&(current_string)), c);
                string tmp = sb_to_string((&(current_string)));
                if (strcmp(tmp, s41))
                {
                    Token token = create_token(token_start_x, y, filename, filename);
                    ((token).tt = TK_DOUBLE_QUOTE);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                else
if (strcmp(tmp, s42))
                {
                    String_Builder num_sb = {0};
                    sb_push_i64((&(num_sb)), y);
                    string buf_string = sb_to_string((&(num_sb)));
                    Token token = create_token(token_start_x, y, buf_string, filename);
                    array_append((ret), (token));
                    free((buf_string).ptr);
                    sb_free((&(num_sb)));
                    sb_clear((&(current_string)));
                }
                else
                {
                    string dir_s = (string){(current_string).length,(current_string).chars};
                    print((__lace_variadic_print[]){(__lace_variadic_print){._tag = 0, ._0 = dir_s}}, 1);
                    panic(s43, s44, 493);
                }
                free((tmp).ptr);
                (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 496));
            }
            else
if (is_delim(c))
            {
                if (((current_string).length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                if (((c == 47) && (p == 47)))
                {
                    (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 505));
                    while(((i < (src)->length) && (c != 10)))
                    {
                        (c = (src)->ptr[i]);
                        (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 508));
                    }
                    if ((c == 10))
                    {
                        (i = __lace_sub((int)(i), (int)(1), "tokenize.lace", 511));
                        (y = __lace_add((int)(y), (int)(1), "tokenize.lace", 512));
                        (x = 0);
                    }
                    continue;
                }
                if (((c == 46) && ((p == 46) && ((__lace_add((int)(i), (int)(2), "tokenize.lace", 517) < (src)->length) && ((src)->ptr[__lace_add((int)(i), (int)(2), "tokenize.lace", 517)] == 46)))))
                {
                    (token_start_x = x);
                    sb_push((&(current_string)), 46);
                    sb_push((&(current_string)), 46);
                    sb_push((&(current_string)), 46);
                    (x = __lace_add((int)(x), (int)(3), "tokenize.lace", 522));
                    (i = __lace_add((int)(i), (int)(2), "tokenize.lace", 523));
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                else
if (is_double_delim(c, p))
                {
                    (token_start_x = x);
                    sb_push((&(current_string)), c);
                    sb_push((&(current_string)), p);
                    (x = __lace_add((int)(x), (int)(2), "tokenize.lace", 531));
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                    (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 536));
                }
                else
if ((c == 34))
                {
                    (token_start_x = x);
                    (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 539));
                    (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 539));
                    (c = (src)->ptr[i]);
                    while((c != 34))
                    {
                        if ((c == 92))
                        {
                            (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 543));
                            (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 543));
                            (c = (src)->ptr[i]);
                            if ((c == 110))
                            {
                                sb_push((&(current_string)), 10);
                            }
                            else
if ((c == 116))
                            {
                                sb_push((&(current_string)), 9);
                            }
                            else
if ((c == 114))
                            {
                                sb_push((&(current_string)), 13);
                            }
                            else
if ((c == 48))
                            {
                                sb_push((&(current_string)), 0);
                            }
                            else
if ((c == 92))
                            {
                                sb_push((&(current_string)), 92);
                            }
                            else
if ((c == 39))
                            {
                                sb_push((&(current_string)), 39);
                            }
                            else
if ((c == 34))
                            {
                                sb_push((&(current_string)), 34);
                            }
                            else
                            {
                                sb_push((&(current_string)), c);
                            }
                            (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 562));
                            (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 562));
                            (c = (src)->ptr[i]);
                        }
                        else
                        {
                            sb_push((&(current_string)), c);
                            (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 566));
                            (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 566));
                            (c = (src)->ptr[i]);
                        }
                    }
                    (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 570));
                    Token token = (Token){token_start_x,y,sb_to_string((&(current_string))),TK_DOUBLE_QUOTE,filename};
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                else
if ((c == 39))
                {
                    (token_start_x = x);
                    (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 576));
                    (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 576));
                    (c = (src)->ptr[i]);
                    while((c != 39))
                    {
                        if ((c == 92))
                        {
                            sb_push((&(current_string)), c);
                            (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 581));
                            (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 581));
                            (c = (src)->ptr[i]);
                            sb_push((&(current_string)), c);
                            (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 584));
                            (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 584));
                            (c = (src)->ptr[i]);
                        }
                        else
                        {
                            sb_push((&(current_string)), c);
                            (i = __lace_add((int)(i), (int)(1), "tokenize.lace", 588));
                            (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 588));
                            (c = (src)->ptr[i]);
                        }
                    }
                    (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 592));
                    Token token = (Token){token_start_x,y,sb_to_string((&(current_string))),TK_SINGLE_QUOTE,filename};
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
                else
                {
                    (token_start_x = x);
                    sb_push((&(current_string)), c);
                    (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 599));
                    Token token = create_token(token_start_x, y, sb_to_string((&(current_string))), filename);
                    array_append((ret), (token));
                    sb_clear((&(current_string)));
                }
            }
            else
            {
                if (((current_string).length == 0))
                {
                    (token_start_x = x);
                }
                sb_push((&(current_string)), c);
                (x = __lace_add((int)(x), (int)(1), "tokenize.lace", 609));
            }
        }
        sb_free((&(current_string)));
        return ret;
    }
string get_tt_string_repr(unsigned char tt)
    {
        if ((tt == TK_UNKNOWN))
        {
            return s45;
        }
        else
if ((tt == TK_AT))
        {
            return s46;
        }
        else
if ((tt == TK_PLUS))
        {
            return s47;
        }
        else
if ((tt == TK_SUB))
        {
            return s48;
        }
        else
if ((tt == TK_STAR))
        {
            return s49;
        }
        else
if ((tt == TK_SLASH))
        {
            return s50;
        }
        else
if ((tt == TK_PERCENT))
        {
            return s51;
        }
        else
if ((tt == TK_SEMICOLON))
        {
            return s52;
        }
        else
if ((tt == TK_ARROW))
        {
            return s53;
        }
        else
if ((tt == TK_COLON))
        {
            return s54;
        }
        else
if ((tt == TK_DOUBLE_COLON))
        {
            return s55;
        }
        else
if ((tt == TK_AMPERSAND))
        {
            return s56;
        }
        else
if ((tt == TK_DOUBLE_QUOTE))
        {
            return s57;
        }
        else
if ((tt == TK_SINGLE_QUOTE))
        {
            return s58;
        }
        else
if ((tt == TK_DOT))
        {
            return s59;
        }
        else
if ((tt == TK_HAT))
        {
            return s60;
        }
        else
if ((tt == TK_COMMA))
        {
            return s61;
        }
        else
if ((tt == TK_OR))
        {
            return s62;
        }
        else
if ((tt == TK_LOGICAL_OR))
        {
            return s63;
        }
        else
if ((tt == TK_LOGICAL_AND))
        {
            return s64;
        }
        else
if ((tt == TK_EQUAL))
        {
            return s65;
        }
        else
if ((tt == TK_NOT_EQUAL))
        {
            return s66;
        }
        else
if ((tt == TK_LT))
        {
            return s67;
        }
        else
if ((tt == TK_LTE))
        {
            return s68;
        }
        else
if ((tt == TK_SHORT_ASSIGN))
        {
            return s69;
        }
        else
if ((tt == TK_ASSIGN))
        {
            return s70;
        }
        else
if ((tt == TK_GT))
        {
            return s71;
        }
        else
if ((tt == TK_GTE))
        {
            return s72;
        }
        else
if ((tt == TK_NOT))
        {
            return s73;
        }
        else
if ((tt == TK_OPEN_PAREN))
        {
            return s74;
        }
        else
if ((tt == TK_CLOSE_PAREN))
        {
            return s75;
        }
        else
if ((tt == TK_OPEN_CURLY))
        {
            return s76;
        }
        else
if ((tt == TK_CLOSE_CURLY))
        {
            return s77;
        }
        else
if ((tt == TK_OPEN_SQUARE))
        {
            return s78;
        }
        else
if ((tt == TK_CLOSE_SQUARE))
        {
            return s79;
        }
        else
if ((tt == TK_TYPE))
        {
            return s80;
        }
        else
if ((tt == TK_STRUCT))
        {
            return s81;
        }
        else
if ((tt == TK_IMPORT))
        {
            return s82;
        }
        else
if ((tt == TK_DEFER))
        {
            return s83;
        }
        else
if ((tt == TK_FOR))
        {
            return s84;
        }
        else
if ((tt == TK_IN))
        {
            return s85;
        }
        else
if ((tt == TK_IF))
        {
            return s86;
        }
        else
if ((tt == TK_ELSE))
        {
            return s87;
        }
        else
if ((tt == TK_PROC))
        {
            return s88;
        }
        else
if ((tt == TK_RETURN))
        {
            return s89;
        }
        else
if ((tt == TK_INCLUDE))
        {
            return s90;
        }
        else
if ((tt == TK_WORD))
        {
            return s91;
        }
        else
if ((tt == TK_NUMBER))
        {
            return s92;
        }
        else
if ((tt == TK_BREAK))
        {
            return s93;
        }
        else
if ((tt == TK_CHOICE))
        {
            return s94;
        }
        else
if ((tt == TK_MATCH))
        {
            return s95;
        }
        else
if ((tt == TK_LEFT_SHIFT))
        {
            return s96;
        }
        else
if ((tt == TK_RIGHT_SHIFT))
        {
            return s97;
        }
        else
if ((tt == TK_TILDE))
        {
            return s98;
        }
        else
if ((tt == TK_ADD_ASSIGN))
        {
            return s99;
        }
        else
if ((tt == TK_SUB_ASSIGN))
        {
            return s100;
        }
        else
if ((tt == TK_DEREF))
        {
            return s101;
        }
        else
if ((tt == TK_CONTINUE))
        {
            return s102;
        }
        else
if ((tt == TK_CAST))
        {
            return s103;
        }
        else
if ((tt == TK_ELLIPSIS))
        {
            return s104;
        }
        else
if ((tt == TK_FAT_ARROW))
        {
            return s105;
        }
        else
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 1, ._1 = tt}}, 1);
            panic(s106, s107, 742);
        }
    }
void print_token(Token* token)
    {
        string t = (token)->tok;
        string tt_str = get_tt_string_repr((token)->tt);
        string filename = (token)->filename;
        if (DEBUG_MODE)
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s108}, (__lace_variadic_println){._tag = 0, ._0 = t}, (__lace_variadic_println){._tag = 0, ._0 = s109}, (__lace_variadic_println){._tag = 0, ._0 = tt_str}, (__lace_variadic_println){._tag = 0, ._0 = s110}, (__lace_variadic_println){._tag = 2, ._2 = (token)->y}, (__lace_variadic_println){._tag = 0, ._0 = s111}, (__lace_variadic_println){._tag = 2, ._2 = (token)->x}, (__lace_variadic_println){._tag = 0, ._0 = s112}, (__lace_variadic_println){._tag = 0, ._0 = filename}, (__lace_variadic_println){._tag = 0, ._0 = s113}}, 11);
        }
    }
void print_tokens(Token* tokens)
    {
        unsigned int len = array_size(tokens);
        for(int i = 0;
(i < len);(i = __lace_add((long)(i), (long)(1), "tokenize.lace", 757)))
        {
            Token token = (*__lace_dyn_addr(tokens, i, "tokenize.lace", 758));
            string tt_str = get_tt_string_repr((token).tt);
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s114}, (__lace_variadic_println){._tag = 0, ._0 = (token).tok}, (__lace_variadic_println){._tag = 0, ._0 = s115}, (__lace_variadic_println){._tag = 0, ._0 = tt_str}, (__lace_variadic_println){._tag = 0, ._0 = s116}, (__lace_variadic_println){._tag = 2, ._2 = (token).y}, (__lace_variadic_println){._tag = 0, ._0 = s117}, (__lace_variadic_println){._tag = 2, ._2 = (token).x}, (__lace_variadic_println){._tag = 0, ._0 = s118}, (__lace_variadic_println){._tag = 0, ._0 = (token).filename}, (__lace_variadic_println){._tag = 0, ._0 = s119}}, 11);
        }
    }
unsigned char TYPE_U8 = 1;
unsigned char TYPE_U16 = 2;
unsigned char TYPE_U32 = 3;
unsigned char TYPE_U64 = 4;
unsigned char TYPE_I8 = 5;
unsigned char TYPE_I16 = 6;
unsigned char TYPE_I32 = 7;
unsigned char TYPE_I64 = 8;
unsigned char TYPE_BOOL = 9;
unsigned char TYPE_VOID_PTR = 10;
unsigned char TYPE_STRING = 11;
unsigned char TYPE_CUSTOM = 12;
unsigned char TYPE_CUSTOM_DECLARATION = 13;
unsigned char TYPE_VOID = 14;
unsigned char TYPE_UNKNOWN = 15;
unsigned char ATTRIBUTE_EXTERN = 1;
unsigned char ATTRIBUTE_STATIC = 2;
unsigned char ATTRIBUTE_CONST = 3;
unsigned char ATTRIBUTE_UNKNOWN = 4;
unsigned char ATTRIBUTE_UNCHECKED = 5;
int OP_ADD = 10;
int OP_SUB = 11;
int OP_MUL = 12;
int OP_DIV = 13;
int OP_OR = 14;
int OP_LOGICAL_OR = 15;
int OP_GT = 16;
int OP_GTE = 17;
int OP_LT = 18;
int OP_LTE = 19;
int OP_EQUAL = 20;
int OP_NOT_EQUAL = 21;
int OP_REFERENCE = 22;
int OP_ASSIGN = 23;
int OP_ARRAY_INDEX = 24;
int OP_ACCESS = 25;
int OP_NOT = 26;
int OP_AND = 27;
int OP_LOGICAL_AND = 28;
int OP_LEFT_SHIFT = 29;
int OP_RIGHT_SHIFT = 30;
int OP_BITWISE_XOR = 31;
int OP_BITWISE_NOT = 32;
int OP_ADD_ASSIGN = 33;
int OP_SUB_ASSIGN = 34;
int OP_DEREF = 35;
int OP_MOD = 36;
int OP_CAST = 37;
int OP_NEG = 38;
int OP_NEW = 39;
unsigned char MATCH_SWITCH = 0;
unsigned char MATCH_CHOICE = 1;
unsigned char MATCH_UNKNOWN = 2;
Variable_Decl_Node* find_name_in_scope(Ast* ast, int scope_id, string name)
    {
        int size = array_size((ast)->scopes);
        if (((scope_id < 0) || (scope_id >= size)))
        {
            return 0;
        }
        Scope scope = (ast)->scopes[scope_id];
        for(int i = 0;
(i < size);(i = __lace_add((long)(i), (long)(1), "ast.lace", 398)))
        {
        }
        return 0;
    }
int create_new_scope(Ast* ast, int parent_scope)
    {
        Scope scope = (Scope){parent_scope,array_size((ast)->scopes),array_new(Variable_Decl_Node)};
        array_append(((ast)->scopes), (scope));
        return __lace_sub((int)(array_size((ast)->scopes)), (int)(1), "ast.lace", 410);
    }
Token* get_current_token(Ast* ast)
    {
        if (((ast)->index >= array_size((ast)->tokens)))
        {
            return 0;
        }
        return (&((ast)->tokens[(ast)->index]));
    }
Token* get_peek(Ast* ast)
    {
        if ((__lace_add((unsigned int)((ast)->index), (unsigned int)(1), "ast.lace", 421) >= array_size((ast)->tokens)))
        {
            return 0;
        }
        return (&((ast)->tokens[__lace_add((unsigned int)((ast)->index), (unsigned int)(1), "ast.lace", 424)]));
    }
void ast_match(Ast* ast, unsigned char tt, string file, int line)
    {
        Token* current_token = get_current_token(ast);
        string current_token_str = (current_token)->tok;
        string tt_str = get_tt_string_repr((current_token)->tt);
        string tt_expected = get_tt_string_repr(tt);
        if (((current_token)->tt != tt))
        {
            String_Builder sb = {0};
            sb_push_str((&(sb)), s120);
            sb_push_str((&(sb)), tt_expected);
            sb_push_str((&(sb)), s121);
            sb_push_str((&(sb)), tt_str);
            sb_push_str((&(sb)), s122);
            sb_push_str((&(sb)), current_token_str);
            sb_push_str((&(sb)), s123);
            string msg = sb_to_string((&(sb)));
            if (DEBUG_MODE)
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s124}, (__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s125}, (__lace_variadic_println){._tag = 2, ._2 = line}}, 4);
            }
            compile_error(current_token, msg, s126, 446);
        }
    }
void advance(Ast* ast)
    {
        ((ast)->index = __lace_add((unsigned int)((ast)->index), (unsigned int)(1), "ast.lace", 451));
    }
string get_type_string(Type type__)
    {
        Type type_ = type__;
        switch(type_._tag) {
        case 0: {
            Type_Builtin* x = (&((type_)._0));
            int kind = (x)->kind;
            if ((kind == TYPE_U8))
            {
                return s127;
            }
            else
if ((kind == TYPE_U16))
            {
                return s128;
            }
            else
if ((kind == TYPE_U32))
            {
                return s129;
            }
            else
if ((kind == TYPE_U64))
            {
                return s130;
            }
            else
if ((kind == TYPE_I8))
            {
                return s131;
            }
            else
if ((kind == TYPE_I16))
            {
                return s132;
            }
            else
if ((kind == TYPE_I32))
            {
                return s133;
            }
            else
if ((kind == TYPE_I64))
            {
                return s134;
            }
            else
if ((kind == TYPE_STRING))
            {
                return s135;
            }
            else
if ((kind == TYPE_BOOL))
            {
                return s136;
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                return s137;
            }
            else
            {
                println((__lace_variadic_println*)0, 0);
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 2, ._2 = kind}}, 1);
                todo(s138, s139, 489);
            }
            break;
        }
        case 1: {
            Type_Pointer* x = (&((type_)._1));
            Type* inner = (x)->inner;
            string inner_string = get_type_string(inner[0]);
            String_Builder sb = {0};
            sb_push_str((&(sb)), inner_string);
            sb_push((&(sb)), 42);
            string ret = sb_to_string((&(sb)));
            sb_free((&(sb)));
            return ret;
            break;
        }
        case 2: {
            Type_Proc* x = (&((type_)._2));
            todo(s140, s141, 503);
            break;
        }
        case 3: {
            Type_Array* x = (&((type_)._3));
            todo(s142, s143, 506);
            break;
        }
        case 4: {
            Type_Dynamic_Array* x = (&((type_)._4));
            Type* inner = (x)->array_type;
            string inner_string = get_type_string(inner[0]);
            String_Builder sb = {0};
            sb_push_str((&(sb)), inner_string);
            sb_push((&(sb)), 42);
            string ret = sb_to_string((&(sb)));
            sb_free((&(sb)));
            return ret;
            break;
        }
        case 5: {
            Type_Choice* x = (&((type_)._5));
            todo(s144, s145, 519);
            break;
        }
        case 6: {
            Type_Custom_Decl* x = (&((type_)._6));
            todo(s146, s147, 522);
            break;
        }
        case 7: {
            Type_Custom* x = (&((type_)._7));
            Token* name = (x)->name;
            return (name)->tok;
            break;
        }
        case 8: {
            Type_Unknown* x = (&((type_)._8));
            return s148;
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "ast.lace", 461);
            break;
        }
        }
    }
Type get_type(Token* token)
    {
        if (strcmp((token)->tok, s149))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U8,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s150))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U16,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s151))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U32,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s152))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U64,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s153))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I8,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s154))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I16,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s155))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I32,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s156))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I64,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s157))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_BOOL,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s158))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_VOID_PTR,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s159))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_STRING,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp((token)->tok, s160))
        {
            unreachable(s161, s162, 580);
            Type_Proc inner = {0};
            ((inner).attributes = array_new(Attribute));
            ((inner).args = array_new(Variable_Decl_Node));
            ((inner).return_type = 0);
            ((inner).name = 0);
            ((inner).default_vals = array_new(Expression));
            Type ret = (Type){._tag = 2,._2=inner};
            return ret;
        }
        else
        {
            Type_Custom inner = (Type_Custom){token,array_new(Attribute)};
            Type ret = (Type){._tag = 7,._7=inner};
            return ret;
        }
    }
Attribute* extract_attributes(Ast* ast)
    {
        Attribute* ret = array_new(Attribute);
        while(true)
        {
            Token* current_token = get_current_token(ast);
            if (((current_token)->tt == TK_AT))
            {
                Attribute tmp = (Attribute){ATTRIBUTE_UNKNOWN};
                advance(ast);
                (current_token = get_current_token(ast));
                assert(((current_token)->tt == TK_WORD), s163, s164, 606);
                if (strcmp((current_token)->tok, s165))
                {
                    ((tmp).kind = ATTRIBUTE_EXTERN);
                    array_append((ret), (tmp));
                }
                else
if (strcmp((current_token)->tok, s166))
                {
                    ((tmp).kind = ATTRIBUTE_STATIC);
                    array_append((ret), (tmp));
                }
                else
if (strcmp((current_token)->tok, s167))
                {
                    ((tmp).kind = ATTRIBUTE_CONST);
                    array_append((ret), (tmp));
                }
                else
if (strcmp((current_token)->tok, s168))
                {
                    ((tmp).kind = ATTRIBUTE_UNCHECKED);
                    array_append((ret), (tmp));
                }
                else
                {
                    compile_error(current_token, s169, s170, 620);
                }
                advance(ast);
            }
            else
            {
                break;
            }
        }
        return ret;
    }
string type_mangle_string(Type t)
    {
        String_Builder sb = {0};
        switch(t._tag) {
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            unsigned char kind = (tt)->kind;
            if ((kind == TYPE_U8))
            {
                sb_push_str((&(sb)), s171);
            }
            else
if ((kind == TYPE_U16))
            {
                sb_push_str((&(sb)), s172);
            }
            else
if ((kind == TYPE_U32))
            {
                sb_push_str((&(sb)), s173);
            }
            else
if ((kind == TYPE_U64))
            {
                sb_push_str((&(sb)), s174);
            }
            else
if ((kind == TYPE_I8))
            {
                sb_push_str((&(sb)), s175);
            }
            else
if ((kind == TYPE_I16))
            {
                sb_push_str((&(sb)), s176);
            }
            else
if ((kind == TYPE_I32))
            {
                sb_push_str((&(sb)), s177);
            }
            else
if ((kind == TYPE_I64))
            {
                sb_push_str((&(sb)), s178);
            }
            else
if ((kind == TYPE_BOOL))
            {
                sb_push_str((&(sb)), s179);
            }
            else
if ((kind == TYPE_STRING))
            {
                sb_push_str((&(sb)), s180);
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                sb_push_str((&(sb)), s181);
            }
            else
            {
                sb_push_str((&(sb)), s182);
            }
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            Token* name_tok = (tt)->name;
            sb_push_str((&(sb)), (name_tok)->tok);
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            Type* inner = (tt)->inner;
            sb_push_str((&(sb)), s183);
            string inner_s = type_mangle_string(inner[0]);
            sb_push_str((&(sb)), inner_s);
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            Type* inner = (tt)->array_type;
            sb_push_str((&(sb)), s184);
            string inner_s = type_mangle_string(inner[0]);
            sb_push_str((&(sb)), inner_s);
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            Type* inner = (tt)->array_type;
            sb_push_str((&(sb)), s185);
            string inner_s = type_mangle_string(inner[0]);
            sb_push_str((&(sb)), inner_s);
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            sb_push_str((&(sb)), s186);
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)._5));
            sb_push_str((&(sb)), s187);
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            sb_push_str((&(sb)), s188);
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            sb_push_str((&(sb)), s189);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "ast.lace", 632);
            break;
        }
        }
        string ret = sb_to_string((&(sb)));
        sb_free((&(sb)));
        return ret;
    }
Token* make_generic_type_name(Token* base_name, Type* args)
    {
        String_Builder sb = {0};
        sb_push_str((&(sb)), s190);
        sb_push_str((&(sb)), (base_name)->tok);
        for(int i = 0;
(i < array_size(args));(i = __lace_add((long)(i), (long)(1), "ast.lace", 697)))
        {
            sb_push_str((&(sb)), s191);
            string arg_s = type_mangle_string((*__lace_dyn_addr(args, i, "ast.lace", 699)));
            sb_push_str((&(sb)), arg_s);
        }
        string name_s = sb_to_string((&(sb)));
        sb_free((&(sb)));
        Token tok_tmp = create_token(__lace_sub((long)(0), (long)(1), "ast.lace", 704), __lace_sub((long)(0), (long)(1), "ast.lace", 704), name_s, s192);
        Token* ret = calloc(1, sizeof(Token));
        memcpy(ret, (&(tok_tmp)), sizeof(Token));
        return ret;
    }
Type parse_generic_type_application(Ast* ast, Token* base_name)
    {
        advance(ast);
        ast_match(ast, TK_OPEN_SQUARE, s193, 712);
        advance(ast);
        Type* args = array_new(Type);
        while(true)
        {
            Token* current = get_current_token(ast);
            if (((current)->tt == TK_CLOSE_SQUARE))
            {
                compile_error(current, s194, s195, 718);
            }
            Type arg_t = extract_type(ast);
            array_append((args), (arg_t));
            (current = get_current_token(ast));
            if (((current)->tt == TK_COMMA))
            {
                advance(ast);
            }
            else
if (((current)->tt == TK_CLOSE_SQUARE))
            {
                break;
            }
            else
            {
                compile_error(current, s196, s197, 728);
            }
        }
        ast_match(ast, TK_CLOSE_SQUARE, s198, 731);
        advance(ast);
        Token* concrete_tok = make_generic_type_name(base_name, args);
        Generic_Type_Request req = (Generic_Type_Request){base_name,concrete_tok,args,(ast)->parsing_generic_scope};
        array_append(((ast)->generic_requests), (req));
        Type_Custom inner = (Type_Custom){concrete_tok,array_new(Attribute)};
        Type ret = (Type){._tag = 7,._7=inner};
        return ret;
    }
bool looks_like_generic_struct_init(Ast* ast)
    {
        Token* tokens = (ast)->tokens;
        int size = array_size(tokens);
        int idx = (ast)->index;
        if ((__lace_add((int)(idx), (int)(1), "ast.lace", 745) >= size))
        {
            return false;
        }
        if ((((*__lace_dyn_addr(tokens, __lace_add((int)(idx), (int)(1), "ast.lace", 748), "ast.lace", 748))).tt != TK_OPEN_SQUARE))
        {
            return false;
        }
        int depth = 0;
        int j = __lace_add((int)(idx), (int)(1), "ast.lace", 752);
        while((j < size))
        {
            unsigned char tt = ((*__lace_dyn_addr(tokens, j, "ast.lace", 754))).tt;
            if ((tt == TK_OPEN_SQUARE))
            {
                (depth = __lace_add((int)(depth), (int)(1), "ast.lace", 756));
            }
            else
if ((tt == TK_CLOSE_SQUARE))
            {
                (depth = __lace_sub((int)(depth), (int)(1), "ast.lace", 758));
                if ((depth == 0))
                {
                    (j = __lace_add((int)(j), (int)(1), "ast.lace", 760));
                    break;
                }
            }
            else
if (((tt == TK_SEMICOLON) || ((tt == TK_OPEN_CURLY) || (tt == TK_CLOSE_CURLY))))
            {
                return false;
            }
            (j = __lace_add((int)(j), (int)(1), "ast.lace", 766));
        }
        if ((depth != 0))
        {
            return false;
        }
        if ((j >= size))
        {
            return false;
        }
        return (((*__lace_dyn_addr(tokens, j, "ast.lace", 774))).tt == TK_OPEN_CURLY);
    }
Type extract_type(Ast* ast)
    {
        Token* current_token = get_current_token(ast);
        if (((current_token)->tt == TK_WORD))
        {
            Token* peek_tok = get_peek(ast);
            if ((strcmp((current_token)->tok, s199) && ((peek_tok != 0) && ((peek_tok)->tt == TK_OPEN_SQUARE))))
            {
                advance(ast);
                ast_match(ast, TK_OPEN_SQUARE, s200, 786);
                advance(ast);
                Type inner_t = extract_type(ast);
                Type* inner_ptr = calloc(1, sizeof(Type));
                memcpy(inner_ptr, (&(inner_t)), sizeof(Type));
                ast_match(ast, TK_CLOSE_SQUARE, s201, 791);
                advance(ast);
                Type_Pointer raw_ptr_type = (Type_Pointer){inner_ptr,array_new(Attribute),true};
                Type ret_type = (Type){._tag = 1,._1=raw_ptr_type};
                return ret_type;
            }
            if (((peek_tok != 0) && ((peek_tok)->tt == TK_OPEN_SQUARE)))
            {
                return parse_generic_type_application(ast, current_token);
            }
            Type t = get_type(current_token);
            switch(t._tag) {
            case 0: {
                Type_Builtin* _x = (&((t)._0));
                advance(ast);
                return t;
                break;
            }
            case 1: {
                Type_Pointer* _x = (&((t)._1));
                todo(s202, s203, 808);
                break;
            }
            case 2: {
                Type_Proc* _x = (&((t)._2));
                unreachable(s204, s205, 811);
                break;
            }
            case 3: {
                Type_Array* _x = (&((t)._3));
                todo(s206, s207, 814);
                break;
            }
            case 4: {
                Type_Dynamic_Array* _x = (&((t)._4));
                todo(s208, s209, 817);
                break;
            }
            case 5: {
                Type_Choice* _x = (&((t)._5));
                todo(s210, s211, 820);
                break;
            }
            case 6: {
                Type_Custom_Decl* _x = (&((t)._6));
                unreachable(s212, s213, 823);
                break;
            }
            case 7: {
                Type_Custom* _x = (&((t)._7));
                advance(ast);
                return t;
                break;
            }
            case 8: {
                Type_Unknown* _x = (&((t)._8));
                unreachable(s214, s215, 831);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "ast.lace", 802);
                break;
            }
            }
        }
        else
if (((current_token)->tt == TK_PROC))
        {
            Token** generic_type_symbols = array_new(Token*);
            advance(ast);
            Token* current_token = get_current_token(ast);
            bool is_generic = false;
            if (((current_token)->tt == TK_OPEN_SQUARE))
            {
                advance(ast);
                bool start = true;
                (is_generic = true);
                while(true)
                {
                    (current_token = get_current_token(ast));
                    if ((((current_token)->tt == TK_CLOSE_SQUARE) && start))
                    {
                        compile_error(current_token, s216, s217, 847);
                    }
                    ast_match(ast, TK_WORD, s218, 849);
                    array_append((generic_type_symbols), (current_token));
                    advance(ast);
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt == TK_COMMA))
                    {
                        (start = false);
                        advance(ast);
                    }
                    else
if (((current_token)->tt == TK_CLOSE_SQUARE))
                    {
                        advance(ast);
                        break;
                    }
                    else
                    {
                        compile_error(current_token, s219, s220, 860);
                    }
                }
            }
            bool saved_proc_generic_scope = (ast)->parsing_generic_scope;
            if (is_generic)
            {
                ((ast)->parsing_generic_scope = true);
            }
            (current_token = get_current_token(ast));
            if (((current_token)->tt == TK_OPEN_PAREN))
            {
                advance(ast);
                (current_token = get_current_token(ast));
            }
            else
            {
                compile_error(current_token, s221, s222, 874);
            }
            Attribute* attributes = array_new(Attribute);
            Expression* default_vals = array_new(Expression);
            Variable_Decl_Node* args = array_new(Variable_Decl_Node);
            bool is_variadic = false;
            Token* variadic_param = 0;
            while(true)
            {
                (current_token = get_current_token(ast));
                if (((current_token)->tt == TK_CLOSE_PAREN))
                {
                    break;
                }
                else
if (((current_token)->tt == TK_COMMA))
                {
                    advance(ast);
                    (current_token = get_current_token(ast));
                }
                Token* symbol = current_token;
                advance(ast);
                ast_match(ast, TK_COLON, s223, 892);
                advance(ast);
                (current_token = get_current_token(ast));
                if (((current_token)->tt == TK_ELLIPSIS))
                {
                    (is_variadic = true);
                    (variadic_param = symbol);
                    advance(ast);
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt != TK_CLOSE_PAREN))
                    {
                        compile_error(current_token, s224, s225, 901);
                    }
                }
                else
                {
                    Variable_Decl_Node var_decl = (Variable_Decl_Node){symbol,0,extract_type(ast),true,false};
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt == TK_ASSIGN))
                    {
                        advance(ast);
                        Expression default_val = ast_create_expr(ast, (ast)->current_scope, false);
                        array_append((default_vals), (default_val));
                    }
                    array_append((args), (var_decl));
                }
            }
            ast_match(ast, TK_CLOSE_PAREN, s226, 914);
            advance(ast);
            (current_token = get_current_token(ast));
            Type* return_type = 0;
            if (((current_token)->tt == TK_ARROW))
            {
                (return_type = calloc(1, sizeof(Type)));
                advance(ast);
                Type type_ = extract_type(ast);
                memcpy(return_type, (&(type_)), sizeof(Type));
            }
            (current_token = get_current_token(ast));
            Block_Node* proc_block_alloc = 0;
            if (((current_token)->tt == TK_OPEN_CURLY))
            {
                advance(ast);
                Block_Node proc_block = create_block(ast, false, (ast)->current_scope, 0);
                Scope* scopes_tmp = (ast)->scopes;
                Scope* proc_scope = (&((*__lace_dyn_addr(scopes_tmp, (proc_block).scope, "ast.lace", 937))));
                for(int arg_i = 0;
(arg_i < array_size(args));(arg_i = __lace_add((long)(arg_i), (long)(1), "ast.lace", 938)))
                {
                    array_append(((proc_scope)->map), ((*__lace_dyn_addr(args, arg_i, "ast.lace", 939))));
                }
                (proc_block_alloc = calloc(1, sizeof(Block_Node)));
                memcpy(proc_block_alloc, (&(proc_block)), sizeof(Block_Node));
                ast_match(ast, TK_CLOSE_CURLY, s227, 943);
            }
            else
if (((current_token)->tt == TK_SEMICOLON))
            {
            }
            else
            {
                print_token(current_token);
                panic(s228, s229, 948);
            }
            ((ast)->parsing_generic_scope = saved_proc_generic_scope);
            Type_Proc proc_type = (Type_Proc){attributes,args,return_type,0,proc_block_alloc,default_vals,is_generic,generic_type_symbols,0,is_variadic,variadic_param,0};
            Type ret = (Type){._tag = 2,._2=proc_type};
            return ret;
        }
        else
if (((current_token)->tt == TK_TYPE))
        {
            bool is_generic = false;
            advance(ast);
            Token* current_token = get_current_token(ast);
            Token* new_name = 0;
            Token** generic_type_symbols = array_new(Token*);
            bool start = true;
            if (((current_token)->tt == TK_STRUCT))
            {
                Field* fields = array_new(Field);
                advance(ast);
                Token* current_token = get_current_token(ast);
                (current_token = get_current_token(ast));
                if (((current_token)->tt == TK_OPEN_SQUARE))
                {
                    advance(ast);
                    (is_generic = true);
                    while(true)
                    {
                        (current_token = get_current_token(ast));
                        if ((((current_token)->tt == TK_CLOSE_SQUARE) && start))
                        {
                            compile_error(current_token, s230, s231, 989);
                        }
                        ast_match(ast, TK_WORD, s232, 991);
                        array_append((generic_type_symbols), (current_token));
                        advance(ast);
                        (current_token = get_current_token(ast));
                        if (((current_token)->tt == TK_COMMA))
                        {
                            (start = false);
                            advance(ast);
                        }
                        else
if (((current_token)->tt == TK_CLOSE_SQUARE))
                        {
                            advance(ast);
                            break;
                        }
                        else
                        {
                            compile_error(current_token, s233, s234, 1002);
                        }
                    }
                }
                ast_match(ast, TK_OPEN_CURLY, s235, 1006);
                advance(ast);
                bool saved_struct_generic_scope = (ast)->parsing_generic_scope;
                if (is_generic)
                {
                    ((ast)->parsing_generic_scope = true);
                }
                unsigned char tag = 0;
                while(true)
                {
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt == TK_CLOSE_CURLY))
                    {
                        break;
                    }
                    ast_match(ast, TK_WORD, s236, 1018);
                    Token* name = current_token;
                    advance(ast);
                    ast_match(ast, TK_COLON, s237, 1021);
                    advance(ast);
                    Type field_type = extract_type(ast);
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                    else
if (((current_token)->tt != TK_CLOSE_CURLY))
                    {
                        string current_token_str = (current_token)->tok;
                        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = current_token_str}}, 1);
                        panic(s238, s239, 1031);
                    }
                    Field field = (Field){name,field_type,tag};
                    array_append((fields), (field));
                    (tag = __lace_add((unsigned char)(tag), (unsigned char)(1), "ast.lace", 1035));
                }
                ((ast)->parsing_generic_scope = saved_struct_generic_scope);
                Type_Custom_Decl struct_type = (Type_Custom_Decl){0,fields,array_new(Attribute),is_generic,generic_type_symbols,new_name};
                Type ret = (Type){._tag = 6,._6=struct_type};
                return ret;
            }
            else
if (((current_token)->tt == TK_CHOICE))
            {
                advance(ast);
                ast_match(ast, TK_OPEN_CURLY, s240, 1045);
                advance(ast);
                unsigned char tag = 0;
                Field* fields = array_new(Field);
                while(true)
                {
                    Token* current_token = get_current_token(ast);
                    if (((current_token)->tt == TK_CLOSE_CURLY))
                    {
                        break;
                    }
                    ast_match(ast, TK_WORD, s241, 1055);
                    Token* name = current_token;
                    Type t = extract_type(ast);
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                    else
if (((current_token)->tt != TK_CLOSE_CURLY))
                    {
                        string tmp_str = (current_token)->tok;
                        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = tmp_str}}, 1);
                        panic(s242, s243, 1065);
                    }
                    Field field = (Field){name,t,tag};
                    array_append((fields), (field));
                    (tag = __lace_add((unsigned char)(tag), (unsigned char)(1), "ast.lace", 1069));
                }
                ast_match(ast, TK_CLOSE_CURLY, s244, 1071);
                Type_Choice choice_type = (Type_Choice){0,fields,array_new(Attribute),false};
                Type ret = (Type){._tag = 5,._5=choice_type};
                return ret;
            }
            else
            {
                panic(s245, s246, 1077);
            }
        }
        else
if (((current_token)->tt == TK_STAR))
        {
            advance(ast);
            Type* inner_type = calloc(1, sizeof(Type));
            Type tmp = extract_type(ast);
            memcpy(inner_type, (&(tmp)), sizeof(Type));
            Type_Pointer ptr = (Type_Pointer){inner_type,array_new(Attribute),false};
            Type ret = (Type){._tag = 1,._1=ptr};
            return ret;
        }
        else
if (((current_token)->tt == TK_OPEN_SQUARE))
        {
            advance(ast);
            (current_token = get_current_token(ast));
            if (((current_token)->tt == TK_PLUS))
            {
                advance(ast);
                ast_match(ast, TK_CLOSE_SQUARE, s247, 1094);
                advance(ast);
                Type array_type_tmp = extract_type(ast);
                Type* array_type = calloc(1, sizeof(Type));
                memcpy(array_type, (&(array_type_tmp)), sizeof(Type));
                Type_Dynamic_Array array = (Type_Dynamic_Array){array_type,array_new(Attribute),false};
                Type ret = (Type){._tag = 4,._4=array};
                return ret;
            }
            else
if (((current_token)->tt == TK_CLOSE_SQUARE))
            {
                todo(s248, s249, 1103);
            }
            else
if ((((current_token)->tt == TK_WORD) || (((current_token)->tt == TK_NUMBER) || is_operator(current_token))))
            {
                Expression size_tmp = ast_create_expr(ast, (ast)->current_scope, false);
                Expression* size = calloc(1, sizeof(Expression));
                memcpy(size, (&(size_tmp)), sizeof(Expression));
                ast_match(ast, TK_CLOSE_SQUARE, s250, 1109);
                advance(ast);
                Type array_type_tmp = extract_type(ast);
                Type* array_type = calloc(1, sizeof(Type));
                memcpy(array_type, (&(array_type_tmp)), sizeof(Type));
                Type_Array array = (Type_Array){size,array_type,array_new(Attribute)};
                Type ret = (Type){._tag = 3,._3=array};
                return ret;
            }
        }
        else
if (((current_token)->tt == TK_AT))
        {
            Attribute* attributes = extract_attributes(ast);
            Token* tmp = get_current_token(ast);
            print_token(tmp);
            Type type_ = extract_type(ast);
            switch(type_._tag) {
            case 0: {
                Type_Builtin* t = (&((type_)._0));
                ((t)->attributes = attributes);
                break;
            }
            case 1: {
                Type_Pointer* t = (&((type_)._1));
                ((t)->attributes = attributes);
                break;
            }
            case 2: {
                Type_Proc* t = (&((type_)._2));
                ((t)->attributes = attributes);
                break;
            }
            case 3: {
                Type_Array* t = (&((type_)._3));
                ((t)->attributes = attributes);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((type_)._4));
                ((t)->attributes = attributes);
                break;
            }
            case 5: {
                Type_Choice* t = (&((type_)._5));
                todo(s251, s252, 1140);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = (&((type_)._6));
                todo(s253, s254, 1141);
                break;
            }
            case 7: {
                Type_Custom* t = (&((type_)._7));
                ((t)->attributes = attributes);
                break;
            }
            case 8: {
                Type_Unknown* t = (&((type_)._8));
                todo(s255, s256, 1145);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "ast.lace", 1124);
                break;
            }
            }
            return type_;
        }
        else
        {
            string current_token_str = (current_token)->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = current_token_str}}, 1);
            todo(s257, s258, 1151);
        }
    }
long pow(long base, long exponent)
    {
        if ((exponent < 0))
        {
            panic(s259, s260, 1157);
        }
        long num = 1;
        for(int i = 0;
(i < exponent);(i = __lace_add((long)(i), (long)(1), "ast.lace", 1160)))
        {
            (num = __lace_mul((long)(base), (long)(num), "ast.lace", 1161));
        }
        return num;
    }
long strtoi(string str)
    {
        if ((((str).length > 2) && (((str).ptr[0] == 48) && ((str).ptr[1] == 120))))
        {
            long num = 0;
            int base = 16;
            for(int i = __lace_sub((unsigned int)((str).length), (unsigned int)(1), "ast.lace", 1175);
(i > 1);(i = __lace_sub((long)(i), (long)(1), "ast.lace", 1175)))
            {
                unsigned char c = (str).ptr[i];
                long c_num = 0;
                if (((c >= 48) && (c <= 57)))
                {
                    (c_num = __lace_sub((unsigned char)(c), (unsigned char)(48), "ast.lace", 1180));
                }
                else
if (((c >= 65) && (c <= 70)))
                {
                    (c_num = __lace_sub((unsigned char)(c), (unsigned char)(55), "ast.lace", 1182));
                }
                else
if (((c >= 97) && (c <= 102)))
                {
                    (c_num = __lace_sub((unsigned char)(c), (unsigned char)(87), "ast.lace", 1184));
                }
                else
                {
                    putc(c);
                    putc(10);
                    unreachable(s261, s262, 1188);
                }
                (num = __lace_add((long)(num), (long)(__lace_mul((long)(c_num), (long)(pow(base, __lace_sub((unsigned int)((str).length), (unsigned int)(__lace_add((int)(i), (int)(1), "ast.lace", 1190)), "ast.lace", 1190))), "ast.lace", 1190)), "ast.lace", 1190));
            }
            return num;
        }
        else
        {
            long num = 0;
            long base = 1;
            for(int i = __lace_sub((unsigned int)((str).length), (unsigned int)(1), "ast.lace", 1197);
(i >= 0);(i = __lace_sub((long)(i), (long)(1), "ast.lace", 1197)))
            {
                unsigned char c = (str).ptr[i];
                long c_num = __lace_sub((unsigned char)(c), (unsigned char)(48), "ast.lace", 1200);
                if (((c_num < 0) || (c_num > 9)))
                {
                    println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 1, ._1 = c}}, 1);
                    panic(s263, s264, 1203);
                }
                (num = __lace_add((long)(__lace_mul((long)(c_num), (long)(base), "ast.lace", 1206)), (long)(num), "ast.lace", 1206));
                (base = __lace_mul((long)(base), (long)(10), "ast.lace", 1207));
            }
            return num;
        }
    }
unsigned long validate_char(Token* t)
    {
        string char_str = (t)->tok;
        assert(((char_str).length <= 2), s265, s266, 1217);
        if (((char_str).length == 2))
        {
            if (((char_str).ptr[0] == 92))
            {
                unsigned char c1 = (char_str).ptr[1];
                if ((c1 == 48))
                {
                    return 0;
                }
                else
if ((c1 == 116))
                {
                    return 9;
                }
                else
if ((c1 == 110))
                {
                    return 10;
                }
                else
if ((c1 == 114))
                {
                    return 13;
                }
                else
if ((c1 == 92))
                {
                    return 92;
                }
                else
if ((c1 == 39))
                {
                    return 39;
                }
                else
                {
                    print((__lace_variadic_print[]){(__lace_variadic_print){._tag = 0, ._0 = s267}}, 1);
                    putc(92);
                    putc(c1);
                    putc(39);
                    putc(10);
                    todo(s268, s269, 1239);
                }
            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s270}, (__lace_variadic_println){._tag = 0, ._0 = char_str}, (__lace_variadic_println){._tag = 0, ._0 = s271}}, 3);
                todo(s272, s273, 1243);
            }
        }
        else
        {
            return (char_str).ptr[0];
        }
    }
Expression parse_primary(Ast* ast, unsigned int scope, bool in_if)
    {
        Token* current_token = get_current_token(ast);
        if (((current_token)->tt == TK_NUMBER))
        {
            Number_Node num = (Number_Node){strtoi((current_token)->tok)};
            Expression ret = (Expression){._tag = 1,._1=num};
            advance(ast);
            return ret;
        }
        else
if (((current_token)->tt == TK_SINGLE_QUOTE))
        {
            unsigned long val = validate_char(current_token);
            Number_Node num = (Number_Node){val};
            Expression ret = (Expression){._tag = 1,._1=num};
            advance(ast);
            return ret;
        }
        else
if (((current_token)->tt == TK_WORD))
        {
            Token* peek = get_peek(ast);
            if ((strcmp((current_token)->tok, s274) && ((peek != 0) && ((peek)->tt == TK_WORD))))
            {
                Token* new_tok = current_token;
                advance(ast);
                Type target = extract_type(ast);
                Type* target_ptr = calloc(1, sizeof(Type));
                memcpy(target_ptr, (&(target)), sizeof(Type));
                Unary_Node unary = (Unary_Node){OP_NEW,0,0,target_ptr,new_tok,0,0,0,0,false,0,false,false,0};
                Expression ret = (Expression){._tag = 5,._5=unary};
                return ret;
            }
            if (((peek)->tt == TK_OPEN_PAREN))
            {
                Token* name = current_token;
                advance(ast);
                advance(ast);
                Expression* args = array_new(Expression);
                while(true)
                {
                    Token* current_token = get_current_token(ast);
                    if (((current_token)->tt == TK_CLOSE_PAREN))
                    {
                        break;
                    }
                    Expression arg = ast_create_expr(ast, scope, false);
                    array_append((args), (arg));
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt == TK_CLOSE_PAREN))
                    {
                        break;
                    }
                    else
if (((current_token)->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                }
                ast_match(ast, TK_CLOSE_PAREN, s275, 1294);
                advance(ast);
                Call_Node call = (Call_Node){name,args,0,0,0,0,array_new(int)};
                Expression ret = (Expression){._tag = 3,._3=call};
                return ret;
            }
            else
if ((((peek)->tt == TK_OPEN_CURLY) && !in_if))
            {
                Token* name = current_token;
                advance(ast);
                advance(ast);
                (current_token = get_current_token(ast));
                Struct_Init_Node custom = (Struct_Init_Node){name,array_new(Expression),false,0};
                while(((current_token)->tt != TK_CLOSE_CURLY))
                {
                    Expression value = ast_create_expr(ast, scope, false);
                    (current_token = get_current_token(ast));
                    array_append(((custom).exprs), (value));
                    if (((current_token)->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                }
                advance(ast);
                Expression ret = (Expression){._tag = 6,._6=custom};
                return ret;
            }
            else
if ((!in_if && looks_like_generic_struct_init(ast)))
            {
                Token* base_name = current_token;
                Type init_type = parse_generic_type_application(ast, base_name);
                Token* concrete_name = 0;
                switch(init_type._tag) {
                case 0: {
                    Type_Builtin* it = (&((init_type)._0));
                    break;
                }
                case 1: {
                    Type_Pointer* it = (&((init_type)._1));
                    break;
                }
                case 2: {
                    Type_Proc* it = (&((init_type)._2));
                    break;
                }
                case 3: {
                    Type_Array* it = (&((init_type)._3));
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* it = (&((init_type)._4));
                    break;
                }
                case 5: {
                    Type_Choice* it = (&((init_type)._5));
                    break;
                }
                case 6: {
                    Type_Custom_Decl* it = (&((init_type)._6));
                    break;
                }
                case 7: {
                    Type_Custom* it = (&((init_type)._7));
                    (concrete_name = (it)->name);
                    break;
                }
                case 8: {
                    Type_Unknown* it = (&((init_type)._8));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "ast.lace", 1323);
                    break;
                }
                }
                ast_match(ast, TK_OPEN_CURLY, s276, 1334);
                advance(ast);
                (current_token = get_current_token(ast));
                Struct_Init_Node custom = (Struct_Init_Node){concrete_name,array_new(Expression),false,0};
                while(((current_token)->tt != TK_CLOSE_CURLY))
                {
                    Expression value = ast_create_expr(ast, scope, false);
                    (current_token = get_current_token(ast));
                    array_append(((custom).exprs), (value));
                    if (((current_token)->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                }
                advance(ast);
                Expression ret = (Expression){._tag = 6,._6=custom};
                return ret;
            }
            else
if (((peek)->tt == TK_OPEN_SQUARE))
            {
                Variable_Node variable = (Variable_Node){get_current_token(ast),false};
                Expression base_tmp = (Expression){._tag = 2,._2=variable};
                Expression* base_alloc = calloc(1, sizeof(Expression));
                memcpy(base_alloc, (&(base_tmp)), sizeof(Expression));
                Expression* expr_alloc = calloc(1, sizeof(Expression));
                int op = get_op(peek);
                advance(ast);
                ast_match(ast, TK_OPEN_SQUARE, s277, 1357);
                advance(ast);
                Expression expr = ast_create_expr(ast, scope, in_if);
                ast_match(ast, TK_CLOSE_SQUARE, s278, 1360);
                advance(ast);
                memcpy(expr_alloc, (&(expr)), sizeof(Expression));
                ((expr_alloc)->_tag = get_expr_tag((&(expr))));
                string tmp_str = (current_token)->tok;
                Unary_Node unary = (Unary_Node){op,base_alloc,expr_alloc,0,current_token,0,0,0,0,false,0,false,false,0};
                Expression ret = (Expression){._tag = 5,._5=unary};
                return ret;
            }
            else
            {
                print_token(get_current_token(ast));
                Variable_Node variable = (Variable_Node){get_current_token(ast),false};
                Expression ret = (Expression){._tag = 2,._2=variable};
                advance(ast);
                Token* tok = get_current_token(ast);
                return ret;
            }
        }
        else
if (((current_token)->tt == TK_DOUBLE_QUOTE))
        {
            String_Literal string_literal = (String_Literal){(current_token)->tok,(ast)->strings_index};
            array_append(((ast)->strings), (string_literal));
            Expression ret = (Expression){._tag = 4,._4=string_literal};
            ((ast)->strings_index = __lace_add((int)((ast)->strings_index), (int)(1), "ast.lace", 1381));
            advance(ast);
            return ret;
        }
        else
if (((current_token)->tt == TK_OPEN_PAREN))
        {
            advance(ast);
            Expression expr = ast_create_expr(ast, scope, false);
            ast_match(ast, TK_CLOSE_PAREN, s279, 1387);
            advance(ast);
            return expr;
        }
        else
if ((((current_token)->tt == TK_TILDE) || (((current_token)->tt == TK_AMPERSAND) || (((current_token)->tt == TK_NOT) || ((current_token)->tt == TK_SUB)))))
        {
            Expression* base_alloc = calloc(1, sizeof(Expression));
            Token* op_tok = current_token;
            int op = 0;
            if (((current_token)->tt == TK_SUB))
            {
                (op = OP_NEG);
            }
            else
            {
                (op = get_op(current_token));
            }
            advance(ast);
            Expression expr = ast_create_expr_with_prec(ast, 14, scope, in_if);
            memcpy(base_alloc, (&(expr)), sizeof(Expression));
            ((base_alloc)->_tag = get_expr_tag((&(expr))));
            Unary_Node unary = (Unary_Node){op,base_alloc,0,0,op_tok,0,0,0,0,false,0,false,false,0};
            Expression ret = (Expression){._tag = 5,._5=unary};
            return ret;
        }
        else
if (((current_token)->tt == TK_CAST))
        {
            Expression* base_alloc = calloc(1, sizeof(Expression));
            Token* cast_tok = current_token;
            int op = get_op(current_token);
            advance(ast);
            ast_match(ast, TK_OPEN_PAREN, s280, 1417);
            advance(ast);
            Type type_ = extract_type(ast);
            ast_match(ast, TK_CLOSE_PAREN, s281, 1420);
            advance(ast);
            Expression expr = ast_create_expr_with_prec(ast, 14, scope, in_if);
            memcpy(base_alloc, (&(expr)), sizeof(Expression));
            Unary_Node unary = (Unary_Node){op,base_alloc,0,calloc(1, sizeof(Type)),cast_tok,0,0,0,0,false,0,false,false,0};
            memcpy((unary).cast_to, (&(type_)), sizeof(Type));
            Expression ret = (Expression){._tag = 5,._5=unary};
            return ret;
        }
        else
if (((current_token)->tt == TK_OPEN_SQUARE))
        {
            ast_match(ast, TK_OPEN_SQUARE, s282, 1430);
            advance(ast);
            Array_Literal array_lit = {0};
            ((array_lit).elements = array_new(Expression));
            Token* current_token = get_current_token(ast);
            while(true)
            {
                if (((current_token)->tt == TK_CLOSE_SQUARE))
                {
                    break;
                }
                else
if (((current_token)->tt == TK_COMMA))
                {
                    advance(ast);
                }
                Expression element = ast_create_expr(ast, scope, false);
                array_append(((array_lit).elements), (element));
                (current_token = get_current_token(ast));
            }
            ast_match(ast, TK_CLOSE_SQUARE, s283, 1445);
            advance(ast);
            Expression ret = (Expression){._tag = 7,._7=array_lit};
            return ret;
        }
        else
        {
            compile_error(current_token, s284, s285, 1450);
        }
    }
string get_op_string(int op)
    {
        if ((op == OP_ADD))
        {
            return s286;
        }
        else
if ((op == OP_SUB))
        {
            return s287;
        }
        else
if ((op == OP_MUL))
        {
            return s288;
        }
        else
if ((op == OP_DIV))
        {
            return s289;
        }
        else
if ((op == OP_OR))
        {
            return s290;
        }
        else
if ((op == OP_LOGICAL_OR))
        {
            return s291;
        }
        else
if ((op == OP_LOGICAL_AND))
        {
            return s292;
        }
        else
if ((op == OP_GT))
        {
            return s293;
        }
        else
if ((op == OP_GTE))
        {
            return s294;
        }
        else
if ((op == OP_LT))
        {
            return s295;
        }
        else
if ((op == OP_LTE))
        {
            return s296;
        }
        else
if ((op == OP_EQUAL))
        {
            return s297;
        }
        else
if ((op == OP_NOT_EQUAL))
        {
            return s298;
        }
        else
if ((op == OP_REFERENCE))
        {
            return s299;
        }
        else
if ((op == OP_ASSIGN))
        {
            return s300;
        }
        else
if ((op == OP_ARRAY_INDEX))
        {
            return s301;
        }
        else
if ((op == OP_ACCESS))
        {
            return s302;
        }
        else
if ((op == OP_NOT))
        {
            return s303;
        }
        else
if ((op == OP_AND))
        {
            return s304;
        }
        else
if ((op == OP_LEFT_SHIFT))
        {
            return s305;
        }
        else
if ((op == OP_RIGHT_SHIFT))
        {
            return s306;
        }
        else
if ((op == OP_BITWISE_XOR))
        {
            return s307;
        }
        else
if ((op == OP_BITWISE_NOT))
        {
            return s308;
        }
        else
if ((op == OP_ADD_ASSIGN))
        {
            return s309;
        }
        else
if ((op == OP_SUB_ASSIGN))
        {
            return s310;
        }
        else
if ((op == OP_DEREF))
        {
            return s311;
        }
        else
if ((op == OP_MOD))
        {
            return s312;
        }
        else
        {
            todo(s313, s314, 1510);
        }
    }
int PREC_SENTINEL = 1024;
int get_op(Token* token)
    {
        if (((token)->tt == TK_PLUS))
        {
            return OP_ADD;
        }
        else
if (((token)->tt == TK_SUB))
        {
            return OP_SUB;
        }
        else
if (((token)->tt == TK_STAR))
        {
            return OP_MUL;
        }
        else
if (((token)->tt == TK_SLASH))
        {
            return OP_DIV;
        }
        else
if (((token)->tt == TK_OR))
        {
            return OP_OR;
        }
        else
if (((token)->tt == TK_LOGICAL_OR))
        {
            return OP_LOGICAL_OR;
        }
        else
if (((token)->tt == TK_LOGICAL_AND))
        {
            return OP_LOGICAL_AND;
        }
        else
if (((token)->tt == TK_GT))
        {
            return OP_GT;
        }
        else
if (((token)->tt == TK_GTE))
        {
            return OP_GTE;
        }
        else
if (((token)->tt == TK_LT))
        {
            return OP_LT;
        }
        else
if (((token)->tt == TK_LTE))
        {
            return OP_LTE;
        }
        else
if (((token)->tt == TK_EQUAL))
        {
            return OP_EQUAL;
        }
        else
if (((token)->tt == TK_NOT_EQUAL))
        {
            return OP_NOT_EQUAL;
        }
        else
if (((token)->tt == TK_AMPERSAND))
        {
            return OP_REFERENCE;
        }
        else
if (((token)->tt == TK_ASSIGN))
        {
            return OP_ASSIGN;
        }
        else
if (((token)->tt == TK_OPEN_SQUARE))
        {
            return OP_ARRAY_INDEX;
        }
        else
if (((token)->tt == TK_DOT))
        {
            return OP_ACCESS;
        }
        else
if (((token)->tt == TK_NOT))
        {
            return OP_NOT;
        }
        else
if (((token)->tt == TK_LEFT_SHIFT))
        {
            return OP_LEFT_SHIFT;
        }
        else
if (((token)->tt == TK_RIGHT_SHIFT))
        {
            return OP_RIGHT_SHIFT;
        }
        else
if (((token)->tt == TK_HAT))
        {
            return OP_BITWISE_XOR;
        }
        else
if (((token)->tt == TK_TILDE))
        {
            return OP_BITWISE_NOT;
        }
        else
if (((token)->tt == TK_ADD_ASSIGN))
        {
            return OP_ADD_ASSIGN;
        }
        else
if (((token)->tt == TK_SUB_ASSIGN))
        {
            return OP_SUB_ASSIGN;
        }
        else
if (((token)->tt == TK_DEREF))
        {
            return OP_DEREF;
        }
        else
if (((token)->tt == TK_PERCENT))
        {
            return OP_MOD;
        }
        else
if (((token)->tt == TK_CAST))
        {
            return OP_CAST;
        }
        else
        {
            string str = (token)->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = str}}, 1);
            panic(s315, s316, 1575);
        }
    }
int get_prec(Ast* ast, Token* token)
    {
        if ((((token)->tt == TK_OPEN_SQUARE) || ((token)->tt == TK_DOT)))
        {
            return 14;
        }
        else
if ((((token)->tt == TK_DEREF) || (((token)->tt == TK_AMPERSAND) || ((token)->tt == TK_CAST))))
        {
            return 13;
        }
        else
if (((token)->tt == TK_TILDE))
        {
            return 12;
        }
        else
if ((((token)->tt == TK_STAR) || (((token)->tt == TK_SLASH) || ((token)->tt == TK_PERCENT))))
        {
            return 11;
        }
        else
if ((((token)->tt == TK_PLUS) || ((token)->tt == TK_SUB)))
        {
            return 10;
        }
        else
if ((((token)->tt == TK_LEFT_SHIFT) || ((token)->tt == TK_RIGHT_SHIFT)))
        {
            return 9;
        }
        else
if ((((token)->tt == TK_GT) || ((token)->tt == TK_GTE)))
        {
            return 8;
        }
        else
if ((((token)->tt == TK_LT) || ((token)->tt == TK_LTE)))
        {
            return 8;
        }
        else
if ((((token)->tt == TK_EQUAL) || ((token)->tt == TK_NOT_EQUAL)))
        {
            return 7;
        }
        else
if (((token)->tt == TK_HAT))
        {
            return 6;
        }
        else
if (((token)->tt == TK_OR))
        {
            return 5;
        }
        else
if (((token)->tt == TK_LOGICAL_AND))
        {
            return 4;
        }
        else
if (((token)->tt == TK_LOGICAL_OR))
        {
            return 3;
        }
        else
if ((((token)->tt == TK_ASSIGN) || (((token)->tt == TK_ADD_ASSIGN) || ((token)->tt == TK_SUB_ASSIGN))))
        {
            return 2;
        }
        else
if ((((token)->tt == TK_SEMICOLON) || (((token)->tt == TK_COMMA) || (((token)->tt == TK_CLOSE_PAREN) || (((token)->tt == TK_CLOSE_SQUARE) || (((token)->tt == TK_OPEN_CURLY) || ((token)->tt == TK_CLOSE_CURLY)))))))
        {
            return PREC_SENTINEL;
        }
        else
        {
            string str = (token)->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s317}, (__lace_variadic_println){._tag = 0, ._0 = str}, (__lace_variadic_println){._tag = 0, ._0 = s318}}, 3);
            panic(s319, s320, 1623);
        }
    }
int get_expr_tag(Expression* expr_)
    {
        Expression* expr = expr_;
        switch(((Expression*)(expr))->_tag) {
        case 0: {
            Binary_Node* _e = (&((expr)->_0));
            return 0;
            break;
        }
        case 1: {
            Number_Node* _e = (&((expr)->_1));
            return 1;
            break;
        }
        case 2: {
            Variable_Node* _e = (&((expr)->_2));
            return 2;
            break;
        }
        case 3: {
            Call_Node* _e = (&((expr)->_3));
            return 3;
            break;
        }
        case 4: {
            String_Literal* _e = (&((expr)->_4));
            return 4;
            break;
        }
        case 5: {
            Unary_Node* _e = (&((expr)->_5));
            return 5;
            break;
        }
        case 6: {
            Struct_Init_Node* _e = (&((expr)->_6));
            return 6;
            break;
        }
        case 7: {
            Array_Literal* _e = (&((expr)->_7));
            return 7;
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "ast.lace", 1631);
            break;
        }
        }
    }
Binary_Node ast_create_binary(int op, Expression lhs, Expression rhs)
    {
        Expression* lhs_alloc = calloc(1, sizeof(Expression));
        Expression* rhs_alloc = calloc(1, sizeof(Expression));
        memcpy(lhs_alloc, (&(lhs)), sizeof(Expression));
        memcpy(rhs_alloc, (&(rhs)), sizeof(Expression));
        ((lhs_alloc)->_tag = get_expr_tag((&(lhs))));
        ((rhs_alloc)->_tag = get_expr_tag((&(rhs))));
        Binary_Node ret = (Binary_Node){op,lhs_alloc,rhs_alloc,false,0,0,0,false,0,false,0,0,false};
        return ret;
    }
Expression ast_create_expr_with_prec(Ast* ast, int min_prec, unsigned int scope, bool in_if)
    {
        Expression lhs = parse_primary(ast, scope, in_if);
        while(true)
        {
            Token* op_token = get_current_token(ast);
            if ((op_token == 0))
            {
                break;
            }
            if (((op_token)->tt == TK_DEREF))
            {
                Expression* base_alloc = calloc(1, sizeof(Expression));
                int op = get_op(op_token);
                memcpy(base_alloc, (&(lhs)), sizeof(Expression));
                ((base_alloc)->_tag = get_expr_tag((&(lhs))));
                Unary_Node unary = (Unary_Node){op,base_alloc,0,0,op_token,0,0,0,0,false,0,false,false,0};
                Expression lhs_new = (Expression){._tag = 5,._5=unary};
                (lhs = lhs_new);
                advance(ast);
                (op_token = get_current_token(ast));
            }
            int prec = get_prec(ast, op_token);
            if (((prec == PREC_SENTINEL) || (prec < min_prec)))
            {
                break;
            }
            advance(ast);
            Expression rhs = ast_create_expr_with_prec(ast, prec, scope, in_if);
            Binary_Node bin = ast_create_binary(get_op(op_token), lhs, rhs);
            ((bin).token = op_token);
            Expression tmp = (Expression){._tag = 0,._0=bin};
            (lhs = tmp);
        }
        return lhs;
    }
Expression ast_create_expr(Ast* ast, unsigned int scope, bool in_if)
    {
        return ast_create_expr_with_prec(ast, 0, scope, in_if);
    }
For_Node ast_create_for(Ast* ast, unsigned int scope)
    {
        ast_match(ast, TK_FOR, s321, 1721);
        advance(ast);
        Token* peek = get_peek(ast);
        bool is_classic_for = false;
        Expression* expr = 0;
        Statement* init = 0;
        Expression* post = 0;
        unsigned int for_scope = scope;
        Token* current_token = get_current_token(ast);
        if (((current_token)->tt == TK_OPEN_CURLY))
        {
            advance(ast);
            Block_Node block = create_block(ast, false, scope, 0);
            For_Node for_node = (For_Node){block,is_classic_for,init,expr,post};
            return for_node;
        }
        if (((peek)->tt == TK_COLON))
        {
            (for_scope = create_new_scope(ast, for_scope));
            (init = create_statement(ast, for_scope));
            ast_match(ast, TK_SEMICOLON, s322, 1746);
            advance(ast);
            Expression expr_tmp = ast_create_expr(ast, scope, true);
            (expr = calloc(1, sizeof(Expression)));
            memcpy(expr, (&(expr_tmp)), sizeof(Expression));
            ast_match(ast, TK_SEMICOLON, s323, 1752);
            advance(ast);
            Expression post_tmp = ast_create_expr(ast, scope, true);
            (post = calloc(1, sizeof(Expression)));
            memcpy(post, (&(post_tmp)), sizeof(Expression));
            (is_classic_for = true);
        }
        else
        {
            Expression expr_tmp = ast_create_expr(ast, scope, true);
            (expr = calloc(1, sizeof(Expression)));
            memcpy(expr, (&(expr_tmp)), sizeof(Expression));
        }
        ast_match(ast, TK_OPEN_CURLY, s324, 1765);
        advance(ast);
        Block_Node block = create_block(ast, false, for_scope, 0);
        For_Node for_node = (For_Node){block,is_classic_for,init,expr,post};
        return for_node;
    }
If_Node ast_create_if(Ast* ast, unsigned int scope)
    {
        bool skip_condition = false;
        bool is_else = false;
        Token* current_token = get_current_token(ast);
        Token* peek = get_peek(ast);
        if (((current_token)->tt == TK_IF))
        {
            advance(ast);
        }
        else
if ((((current_token)->tt == TK_ELSE) && ((peek)->tt == TK_OPEN_CURLY)))
        {
            (skip_condition = true);
            (is_else = true);
            advance(ast);
        }
        else
if ((((current_token)->tt == TK_ELSE) && ((peek)->tt == TK_IF)))
        {
            (is_else = true);
            advance(ast);
            advance(ast);
        }
        Expression* condition = 0;
        if (!skip_condition)
        {
            Expression expr = ast_create_expr(ast, scope, true);
            (condition = calloc(1, sizeof(Expression)));
            memcpy(condition, (&(expr)), sizeof(Expression));
        }
        ast_match(ast, TK_OPEN_CURLY, s325, 1802);
        advance(ast);
        Block_Node if_block = create_block(ast, false, scope, 0);
        ast_match(ast, TK_CLOSE_CURLY, s326, 1805);
        (peek = get_peek(ast));
        If_Node* next = 0;
        if (((peek)->tt == TK_ELSE))
        {
            advance(ast);
            If_Node next_if = ast_create_if(ast, scope);
            (next = calloc(1, sizeof(If_Node)));
            memcpy(next, (&(next_if)), sizeof(If_Node));
        }
        If_Node if_node = (If_Node){if_block,condition,next,is_else};
        return if_node;
    }
bool is_operator(Token* token)
    {
        if (((token)->tt == TK_GT))
        {
            return true;
        }
        else
if (((token)->tt == TK_GTE))
        {
            return true;
        }
        else
if (((token)->tt == TK_LT))
        {
            return true;
        }
        else
if (((token)->tt == TK_LTE))
        {
            return true;
        }
        else
if (((token)->tt == TK_ASSIGN))
        {
            return true;
        }
        else
if (((token)->tt == TK_ADD_ASSIGN))
        {
            return true;
        }
        else
if (((token)->tt == TK_SUB_ASSIGN))
        {
            return true;
        }
        else
if (((token)->tt == TK_PLUS))
        {
            return true;
        }
        else
if (((token)->tt == TK_DOT))
        {
            return true;
        }
        else
if (((token)->tt == TK_LOGICAL_OR))
        {
            return true;
        }
        else
if (((token)->tt == TK_LOGICAL_AND))
        {
            return true;
        }
        else
if (((token)->tt == TK_OPEN_SQUARE))
        {
            return true;
        }
        else
if (((token)->tt == TK_AMPERSAND))
        {
            return true;
        }
        else
if (((token)->tt == TK_OR))
        {
            return true;
        }
        else
if (((token)->tt == TK_NOT))
        {
            return true;
        }
        else
if (((token)->tt == TK_LEFT_SHIFT))
        {
            return true;
        }
        else
if (((token)->tt == TK_RIGHT_SHIFT))
        {
            return true;
        }
        else
if (((token)->tt == TK_SLASH))
        {
            return true;
        }
        else
if (((token)->tt == TK_STAR))
        {
            return true;
        }
        else
if (((token)->tt == TK_DEREF))
        {
            return true;
        }
        else
if (((token)->tt == TK_CAST))
        {
            return true;
        }
        else
        {
            return false;
        }
    }
Statement* copy_statement(Statement stmt)
    {
        Statement* stmt_alloc = calloc(1, sizeof(Statement));
        memcpy(stmt_alloc, (&(stmt)), sizeof(Statement));
        return stmt_alloc;
    }
string add_current_directory(Ast* ast, string filename)
    {
        Token filepath_tmp = (ast)->tokens[0];
        string filepath_tmp_str = (filepath_tmp).filename;
        int cut_index = 0;
        for(int i = 0;
(i < (filepath_tmp_str).length);(i = __lace_add((long)(i), (long)(1), "ast.lace", 1881)))
        {
            if (((filepath_tmp_str).ptr[i] == 47))
            {
                (cut_index = i);
            }
        }
        string ret = {0};
        if ((cut_index != 0))
        {
            String_Builder sb = {0};
            for(int i = 0;
(i < __lace_add((int)(cut_index), (int)(1), "ast.lace", 1890));(i = __lace_add((long)(i), (long)(1), "ast.lace", 1890)))
            {
                sb_push((&(sb)), (filepath_tmp_str).ptr[i]);
            }
            for(int i = 0;
(i < (filename).length);(i = __lace_add((long)(i), (long)(1), "ast.lace", 1893)))
            {
                sb_push((&(sb)), (filename).ptr[i]);
            }
            (ret = sb_to_string((&(sb))));
            sb_free((&(sb)));
        }
        else
        {
            (ret = filename);
        }
        return ret;
    }
Token* make_variadic_choice_name(Token* proc_name)
    {
        String_Builder sb = {0};
        sb_push_str((&(sb)), s327);
        sb_push_str((&(sb)), (proc_name)->tok);
        string name_str = sb_to_string((&(sb)));
        sb_free((&(sb)));
        Token tok_tmp = create_token(__lace_sub((long)(0), (long)(1), "ast.lace", 1912), __lace_sub((long)(0), (long)(1), "ast.lace", 1912), name_str, s328);
        Token* ret = calloc(1, sizeof(Token));
        memcpy(ret, (&(tok_tmp)), sizeof(Token));
        return ret;
    }
Expression* allocate_expression(Expression* expr)
    {
        Expression* ret = malloc(sizeof(Expression));
        memcpy(ret, expr, sizeof(Expression));
    }
Statement* create_statement(Ast* ast, unsigned int scope)
    {
        Token* current_token = get_current_token(ast);
        Statement* stmt_ret = 0;
        bool root = false;
        if ((scope == 0))
        {
            (root = true);
        }
        Token* peek_tok = get_peek(ast);
        bool is_arena = false;
        bool arena_has_name = false;
        if ((((current_token)->tt == TK_WORD) && (strcmp((current_token)->tok, s329) && (peek_tok != 0))))
        {
            if (((peek_tok)->tt == TK_OPEN_CURLY))
            {
                (is_arena = true);
            }
            else
if ((((peek_tok)->tt == TK_WORD) && ((__lace_add((unsigned int)((ast)->index), (unsigned int)(2), "ast.lace", 1940) < array_size((ast)->tokens)) && (((ast)->tokens[__lace_add((unsigned int)((ast)->index), (unsigned int)(2), "ast.lace", 1940)]).tt == TK_OPEN_CURLY))))
            {
                (is_arena = true);
                (arena_has_name = true);
            }
        }
        if (is_arena)
        {
            if (root)
            {
                compile_error(current_token, s330, s331, 1947);
            }
            Token* arena_tok = current_token;
            Token* arena_name = 0;
            advance(ast);
            if (arena_has_name)
            {
                (arena_name = get_current_token(ast));
                advance(ast);
            }
            ast_match(ast, TK_OPEN_CURLY, s332, 1956);
            advance(ast);
            Block_Node arena_block = create_block(ast, false, scope, 0);
            ast_match(ast, TK_CLOSE_CURLY, s333, 1959);
            Arena_Block_Node arena_node = (Arena_Block_Node){arena_tok,arena_name,arena_block};
            Statement arena_stmt = (Statement){._tag = 7,._7=arena_node};
            (stmt_ret = copy_statement(arena_stmt));
        }
        else
if ((((current_token)->tt == TK_WORD) && (strcmp((current_token)->tok, s334) && ((peek_tok != 0) && ((peek_tok)->tt == TK_OPEN_CURLY)))))
        {
            if (root)
            {
                compile_error(current_token, s335, s336, 1965);
            }
            advance(ast);
            ast_match(ast, TK_OPEN_CURLY, s337, 1968);
            advance(ast);
            Block_Node block = create_block(ast, false, scope, 0);
            ast_match(ast, TK_CLOSE_CURLY, s338, 1971);
            Unchecked_Block_Node ub = (Unchecked_Block_Node){block};
            Statement stmt = (Statement){._tag = 6,._6=ub};
            (stmt_ret = copy_statement(stmt));
        }
        else
if (((current_token)->tt == TK_WORD))
        {
            Expression* rhs = 0;
            Token* name = current_token;
            Token* peek = get_peek(ast);
            if (((peek)->tt == TK_COLON))
            {
                advance(ast);
                advance(ast);
                Type stmt_type = extract_type(ast);
                bool skip = false;
                bool rhs_check = true;
                switch(stmt_type._tag) {
                case 0: {
                    Type_Builtin* type_ = (&((stmt_type)._0));
                    break;
                }
                case 1: {
                    Type_Pointer* type_ = (&((stmt_type)._1));
                    break;
                }
                case 2: {
                    Type_Proc* type_ = (&((stmt_type)._2));
                    ((type_)->name = name);
                    if ((type_)->is_variadic)
                    {
                        if (((type_)->block == 0))
                        {
                            compile_error(name, s339, s340, 2000);
                        }
                        Token* choice_name_tok = make_variadic_choice_name(name);
                        ((type_)->variadic_choice_name = choice_name_tok);
                        Type_Custom inner_custom = (Type_Custom){choice_name_tok,array_new(Attribute)};
                        Type* inner_type = calloc(1, sizeof(Type));
                        Type inner_tmp = (Type){._tag = 7,._7=inner_custom};
                        memcpy(inner_type, (&(inner_tmp)), sizeof(Type));
                        Type_Dynamic_Array dyn = (Type_Dynamic_Array){inner_type,array_new(Attribute),true};
                        Type dyn_type = (Type){._tag = 4,._4=dyn};
                        Token* vp = (type_)->variadic_param;
                        Variable_Decl_Node vp_decl = (Variable_Decl_Node){vp,0,dyn_type,true,false};
                        Block_Node* blk = (type_)->block;
                        Scope* scopes_tmp = (ast)->scopes;
                        Scope* proc_scope = (&((*__lace_dyn_addr(scopes_tmp, (blk)->scope, "ast.lace", 2014))));
                        array_append(((proc_scope)->map), (vp_decl));
                    }
                    Proc_Header_Node proc_header = (Proc_Header_Node){name,(type_)->args,(type_)->return_type,(type_)->attributes,(type_)->is_generic,(type_)->is_variadic,(type_)->variadic_param,(type_)->variadic_choice_name};
                    array_append(((ast)->procs), (proc_header));
                    (rhs_check = false);
                    break;
                }
                case 3: {
                    Type_Array* type_ = (&((stmt_type)._3));
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* type_ = (&((stmt_type)._4));
                    break;
                }
                case 5: {
                    Type_Choice* type_ = (&((stmt_type)._5));
                    ((type_)->name = name);
                    array_append(((ast)->types), (stmt_type));
                    (skip = true);
                    (rhs_check = false);
                    break;
                }
                case 6: {
                    Type_Custom_Decl* type_ = (&((stmt_type)._6));
                    ((type_)->name = name);
                    array_append(((ast)->types), (stmt_type));
                    (skip = true);
                    (rhs_check = false);
                    break;
                }
                case 7: {
                    Type_Custom* type_ = (&((stmt_type)._7));
                    break;
                }
                case 8: {
                    Type_Unknown* type_ = (&((stmt_type)._8));
                    unreachable(s341, s342, 2052);
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "ast.lace", 1989);
                    break;
                }
                }
                Token* ct = get_current_token(ast);
                if ((((ct)->tt == TK_ASSIGN) && rhs_check))
                {
                    ast_match(ast, TK_ASSIGN, s343, 2058);
                    advance(ast);
                    Expression r = ast_create_expr(ast, scope, false);
                    (rhs = calloc(1, sizeof(Expression)));
                    memcpy(rhs, (&(r)), sizeof(Expression));
                    ast_match(ast, TK_SEMICOLON, s344, 2063);
                }
                if (!skip)
                {
                    Variable_Decl_Node var_decl = (Variable_Decl_Node){name,rhs,stmt_type,false,false};
                    Decl_Node decl = (Decl_Node){._tag = 0,._0=var_decl};
                    Statement stmt = (Statement){._tag = 1,._1=decl};
                    (stmt_ret = copy_statement(stmt));
                    Scope* s = (&((ast)->scopes[scope]));
                    array_append(((s)->map), (var_decl));
                }
            }
            else
if (((peek)->tt == TK_OPEN_PAREN))
            {
                assert(!root, s345, s346, 2075);
                Expression expr = ast_create_expr(ast, scope, false);
                Expression_Statement expr_stmt = (Expression_Statement){._tag = 0,._0=expr};
                Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
                (stmt_ret = copy_statement(stmt));
            }
            else
if ((is_operator(peek) || ((peek)->tt == TK_OPEN_PAREN)))
            {
                if (root)
                {
                    print_token(current_token);
                }
                assert(!root, s347, s348, 2084);
                Expression expr = ast_create_expr(ast, scope, false);
                Expression_Statement expr_stmt = (Expression_Statement){._tag = 0,._0=expr};
                Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
                (stmt_ret = copy_statement(stmt));
            }
            else
if (((peek)->tt == TK_SHORT_ASSIGN))
            {
                advance(ast);
                advance(ast);
                Expression r = ast_create_expr(ast, scope, false);
                (rhs = calloc(1, sizeof(Expression)));
                memcpy(rhs, (&(r)), sizeof(Expression));
                ast_match(ast, TK_SEMICOLON, s349, 2096);
                Type_Unknown unknown = (Type_Unknown){false,0};
                Type stmt_type = (Type){._tag = 8,._8=unknown};
                Variable_Decl_Node var_decl = (Variable_Decl_Node){name,rhs,stmt_type,false,false};
                Decl_Node decl = (Decl_Node){._tag = 0,._0=var_decl};
                Scope* s = (&((ast)->scopes[scope]));
                array_append(((s)->map), (var_decl));
                Statement stmt = (Statement){._tag = 1,._1=decl};
                (stmt_ret = copy_statement(stmt));
            }
            else
            {
                string tmp = (current_token)->tok;
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s350}, (__lace_variadic_println){._tag = 0, ._0 = tmp}, (__lace_variadic_println){._tag = 0, ._0 = s351}}, 3);
                print_token(current_token);
                panic(s352, s353, 2109);
            }
        }
        else
if (((current_token)->tt == TK_RETURN))
        {
            advance(ast);
            (current_token = get_current_token(ast));
            Expression* expr = 0;
            if (((current_token)->tt != TK_SEMICOLON))
            {
                Expression expr_tmp = ast_create_expr(ast, scope, false);
                (expr = calloc(1, sizeof(Expression)));
                Return_Node return_node = (Return_Node){expr};
                memcpy((return_node).expr, (&(expr_tmp)), sizeof(Expression));
                ast_match(ast, TK_SEMICOLON, s354, 2120);
                Statement stmt = (Statement){._tag = 2,._2=return_node};
                (stmt_ret = copy_statement(stmt));
            }
            else
            {
                Return_Node return_node = (Return_Node){expr};
                ast_match(ast, TK_SEMICOLON, s355, 2125);
                Statement stmt = (Statement){._tag = 2,._2=return_node};
                (stmt_ret = copy_statement(stmt));
            }
        }
        else
if (((current_token)->tt == TK_OPEN_PAREN))
        {
            assert(!root, s356, s357, 2130);
            Expression expr = ast_create_expr(ast, scope, false);
            Expression_Statement expr_stmt = (Expression_Statement){._tag = 0,._0=expr};
            Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
            (stmt_ret = copy_statement(stmt));
        }
        else
if (((current_token)->tt == TK_IF))
        {
            If_Node if_node = ast_create_if(ast, scope);
            Expression_Statement_With_Block expr_stmt_with_block = (Expression_Statement_With_Block){._tag = 0,._0=if_node};
            Expression_Statement expr_stmt = (Expression_Statement){._tag = 1,._1=expr_stmt_with_block};
            Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
            (stmt_ret = copy_statement(stmt));
        }
        else
if (((current_token)->tt == TK_FOR))
        {
            For_Node for_node = ast_create_for(ast, scope);
            Expression_Statement_With_Block expr_stmt_with_block = (Expression_Statement_With_Block){._tag = 1,._1=for_node};
            Expression_Statement expr_stmt = (Expression_Statement){._tag = 1,._1=expr_stmt_with_block};
            Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
            (stmt_ret = copy_statement(stmt));
        }
        else
if (((current_token)->tt == TK_INCLUDE))
        {
            advance(ast);
            Token* filepath = get_current_token(ast);
            advance(ast);
            ast_match(ast, TK_SEMICOLON, s358, 2151);
            string filepath_str = (filepath)->tok;
            string new_filename = add_current_directory(ast, filepath_str);
            string file_src = read_file_to_string(new_filename);
            Token* tokens = tokenize((&(file_src)), filepath_str);
            for(int i = __lace_sub((int)(array_size(tokens)), (int)(1), "ast.lace", 2159);
(i >= 0);(i = __lace_sub((long)(i), (long)(1), "ast.lace", 2159)))
            {
                array_insert(((ast)->tokens), ((*__lace_dyn_addr(tokens, i, "ast.lace", 2161))), (__lace_add((unsigned int)((ast)->index), (unsigned int)(1), "ast.lace", 2161)));
            }
            for(int i = 0;
(i < array_size((ast)->tokens));(i = __lace_add((long)(i), (long)(1), "ast.lace", 2165)))
            {
                print_token((&((ast)->tokens[i])));
            }
        }
        else
if (((current_token)->tt == TK_CONTINUE))
        {
            advance(ast);
            ast_match(ast, TK_SEMICOLON, s359, 2170);
            Continue_Node cont = (Continue_Node){0};
            Statement stmt = (Statement){._tag = 3,._3=cont};
            (stmt_ret = copy_statement(stmt));
        }
        else
if (((current_token)->tt == TK_BREAK))
        {
            advance(ast);
            ast_match(ast, TK_SEMICOLON, s360, 2176);
            Break_Node b = (Break_Node){0};
            Statement stmt = (Statement){._tag = 4,._4=b};
            (stmt_ret = copy_statement(stmt));
        }
        else
if (((current_token)->tt == TK_MATCH))
        {
            Token* match_token = current_token;
            advance(ast);
            ast_match(ast, TK_WORD, s361, 2184);
            Token* subject_name = get_current_token(ast);
            Variable_Decl_Node* subject = 0;
            advance(ast);
            (current_token = get_current_token(ast));
            Field* fields = array_new(Field);
            Block_Node* blocks = array_new(Block_Node);
            unsigned char match_kind = MATCH_UNKNOWN;
            bool needs_deref = false;
            if (((current_token)->tt == TK_SHORT_ASSIGN))
            {
                (match_kind = MATCH_SWITCH);
                advance(ast);
                Expression subject_expr = ast_create_expr(ast, scope, true);
                Expression* subject_rhs = allocate_expression((&(subject_expr)));
                ast_match(ast, TK_OPEN_CURLY, s362, 2198);
                advance(ast);
                Type_Unknown t_unknown = (Type_Unknown){false,0};
                Type subject_type = (Type){._tag = 8,._8=t_unknown};
                Variable_Decl_Node subject_tmp = (Variable_Decl_Node){subject_name,subject_rhs,subject_type,false,false};
                (subject = malloc(sizeof(Variable_Decl_Node)));
                memcpy(subject, (&(subject_tmp)), sizeof(Variable_Decl_Node));
                Type_Unknown tu = (Type_Unknown){0,0};
                Type t = (Type){._tag = 8,._8=tu};
                while(true)
                {
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt == TK_CLOSE_CURLY))
                    {
                        break;
                    }
                    ast_match(ast, TK_WORD, s363, 2218);
                    Token* name = current_token;
                    Field field = (Field){name,t,0};
                    array_append((fields), (field));
                    advance(ast);
                    ast_match(ast, TK_FAT_ARROW, s364, 2225);
                    advance(ast);
                    ast_match(ast, TK_OPEN_CURLY, s365, 2228);
                    advance(ast);
                    Block_Node block = create_block(ast, false, scope, 1);
                    array_append((blocks), (block));
                    Token* save = get_current_token(ast);
                    ast_match(ast, TK_CLOSE_CURLY, s366, 2234);
                    advance(ast);
                    (current_token = get_current_token(ast));
                    if (((current_token)->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                    else
if (((current_token)->tt == TK_WORD))
                    {
                        compile_error(save, s367, s368, 2240);
                    }
                }
            }
            else
            {
                (match_kind = MATCH_SWITCH);
                todo(s369, s370, 2245);
            }
            Match_Node match_node = (Match_Node){match_kind,fields,subject,blocks,needs_deref,match_token};
            Expression_Statement_With_Block expr_stmt_with_block = (Expression_Statement_With_Block){._tag = 2,._2=match_node};
            Expression_Statement expr_stmt = (Expression_Statement){._tag = 1,._1=expr_stmt_with_block};
            Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
            (stmt_ret = copy_statement(stmt));
        }
        else
        {
            print_token(current_token);
            string tmp = (current_token)->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s371}, (__lace_variadic_println){._tag = 0, ._0 = tmp}, (__lace_variadic_println){._tag = 0, ._0 = s372}}, 3);
            panic(s373, s374, 2256);
        }
        return stmt_ret;
    }
Block_Node create_block(Ast* ast, bool root, unsigned int parent_scope, unsigned int reserve)
    {
        Block_Node block = {0};
        ((block).statements = array_new(Statement));
        ((block).scope = create_new_scope(ast, parent_scope));
        ((block).defers = array_new(Expression));
        ((block).defer_positions = array_new(int));
        ((ast)->current_scope = (block).scope);
        for(int i = 0;
(i < reserve);(i = __lace_add((long)(i), (long)(1), "ast.lace", 2270)))
        {
            Reserve_Statement reserve = (Reserve_Statement){0};
            Statement stmt = (Statement){._tag = 5,._5=reserve};
            array_append(((block).statements), (stmt));
        }
        while(true)
        {
            Token* current_token = get_current_token(ast);
            if (((current_token)->tt == TK_CLOSE_CURLY))
            {
                if (root)
                {
                    panic(s375, s376, 2280);
                }
                else
                {
                    break;
                }
            }
            if (((current_token)->tt == TK_DEFER))
            {
                if (root)
                {
                    compile_error(current_token, s377, s378, 2288);
                }
                advance(ast);
                Expression defer_expr = ast_create_expr(ast, (block).scope, false);
                ast_match(ast, TK_SEMICOLON, s379, 2292);
                array_append(((block).defers), (defer_expr));
                array_append(((block).defer_positions), (array_size((block).statements)));
            }
            else
            {
                Statement* stmt = create_statement(ast, (block).scope);
                if ((stmt != 0))
                {
                    array_append(((block).statements), (stmt[0]));
                }
            }
            advance(ast);
            if (((ast)->index >= array_size((ast)->tokens)))
            {
                break;
            }
        }
        if (root)
        {
        }
        ((ast)->current_scope = parent_scope);
        return block;
    }
void add_buildtin_procs(Ast* a)
    {
    }
string resolve_include_path(string base_file, string include_path)
    {
        int cut = 0;
        for(int i = 0;
(i < (base_file).length);(i = __lace_add((long)(i), (long)(1), "ast.lace", 2329)))
        {
            if (((base_file).ptr[i] == 47))
            {
                (cut = i);
            }
        }
        if ((cut == 0))
        {
            return include_path;
        }
        String_Builder sb = {0};
        for(int i = 0;
(i < __lace_add((int)(cut), (int)(1), "ast.lace", 2338));(i = __lace_add((long)(i), (long)(1), "ast.lace", 2338)))
        {
            sb_push((&(sb)), (base_file).ptr[i]);
        }
        for(int i = 0;
(i < (include_path).length);(i = __lace_add((long)(i), (long)(1), "ast.lace", 2341)))
        {
            sb_push((&(sb)), (include_path).ptr[i]);
        }
        return sb_to_string((&(sb)));
    }
Token* expand_includes(Token* tokens, string base_filename)
    {
        Token* result = array_new(Token);
        int len = array_size(tokens);
        int i = 0;
        while((i < len))
        {
            Token tok = (*__lace_dyn_addr(tokens, i, "ast.lace", 2352));
            if (((tok).tt != TK_INCLUDE))
            {
                array_append((result), (tok));
                (i = __lace_add((int)(i), (int)(1), "ast.lace", 2355));
            }
            else
            {
                assert((__lace_add((int)(i), (int)(2), "ast.lace", 2357) < len), s380, s381, 2357);
                Token filepath_tok = (*__lace_dyn_addr(tokens, __lace_add((int)(i), (int)(1), "ast.lace", 2358), "ast.lace", 2358));
                string filepath_str = (filepath_tok).tok;
                Token semicolon_tok = (*__lace_dyn_addr(tokens, __lace_add((int)(i), (int)(2), "ast.lace", 2360), "ast.lace", 2360));
                assert(((semicolon_tok).tt == TK_SEMICOLON), s382, s383, 2361);
                string full_path = resolve_include_path(base_filename, filepath_str);
                string src = read_file_to_string(full_path);
                register_source(filepath_str, src);
                Token* child_tokens = tokenize((&(src)), filepath_str);
                Token* expanded = expand_includes(child_tokens, full_path);
                for(int j = 0;
(j < array_size(expanded));(j = __lace_add((long)(j), (long)(1), "ast.lace", 2369)))
                {
                    array_append((result), ((*__lace_dyn_addr(expanded, j, "ast.lace", 2370))));
                }
                array_free(child_tokens);
                array_free(expanded);
                (i = __lace_add((int)(i), (int)(3), "ast.lace", 2375));
            }
        }
        return result;
    }
string get_c_type(Type type__, bool safe)
    {
        Type type_ = type__;
        switch(type_._tag) {
        case 0: {
            Type_Builtin* t = (&((type_)._0));
            string c_type = {0};
            if (((t)->kind == TYPE_U8))
            {
                (c_type = s384);
            }
            else
if (((t)->kind == TYPE_U16))
            {
                (c_type = s385);
            }
            else
if (((t)->kind == TYPE_U32))
            {
                (c_type = s386);
            }
            else
if (((t)->kind == TYPE_U64))
            {
                (c_type = s387);
            }
            else
if (((t)->kind == TYPE_I8))
            {
                (c_type = s388);
            }
            else
if (((t)->kind == TYPE_I16))
            {
                (c_type = s389);
            }
            else
if (((t)->kind == TYPE_I32))
            {
                (c_type = s390);
            }
            else
if (((t)->kind == TYPE_I64))
            {
                (c_type = s391);
            }
            else
if (((t)->kind == TYPE_BOOL))
            {
                (c_type = s392);
            }
            else
if (((t)->kind == TYPE_STRING))
            {
                (c_type = s393);
            }
            else
if (((t)->kind == TYPE_VOID_PTR))
            {
                if (safe)
                {
                    (c_type = s394);
                }
                else
                {
                    (c_type = s395);
                }
            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s396}, (__lace_variadic_println){._tag = 1, ._1 = (t)->kind}}, 2);
                assert(false, s397, s398, 2419);
            }
            String_Builder sb = {0};
            sb_push_str((&(sb)), attributes_to_string((t)->attributes));
            sb_push_str((&(sb)), c_type);
            string ret = sb_to_string((&(sb)));
            sb_free((&(sb)));
            return ret;
            break;
        }
        case 1: {
            Type_Pointer* t = (&((type_)._1));
            Type* inner = (t)->inner;
            String_Builder sb = {0};
            sb_push_str((&(sb)), attributes_to_string((t)->attributes));
            if ((t)->is_raw)
            {
                string c_type = get_c_type(inner[0], safe);
                sb_push_str((&(sb)), c_type);
                if (safe)
                {
                    sb_push_str((&(sb)), s399);
                }
                else
                {
                    sb_push_str((&(sb)), s400);
                }
            }
            else
            {
                sb_push_str((&(sb)), s401);
            }
            string ret = sb_to_string((&(sb)));
            sb_free((&(sb)));
            return ret;
            break;
        }
        case 2: {
            Type_Proc* t = (&((type_)._2));
            String_Builder sb = {0};
            sb_push_str((&(sb)), attributes_to_string((t)->attributes));
            if (((t)->return_type == 0))
            {
                sb_push_str((&(sb)), s402);
            }
            else
            {
                string c_type = get_c_type((t)->return_type[0], safe);
                sb_push_str((&(sb)), c_type);
            }
            string ret = sb_to_string((&(sb)));
            sb_free((&(sb)));
            return ret;
            break;
        }
        case 3: {
            Type_Array* t = (&((type_)._3));
            string array_type = get_c_type((t)->array_type[0], safe);
            String_Builder sb = {0};
            sb_push_str((&(sb)), attributes_to_string((t)->attributes));
            sb_push_str((&(sb)), array_type);
            string ret = sb_to_string((&(sb)));
            sb_free((&(sb)));
            return ret;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((type_)._4));
            string array_type = get_c_type((t)->array_type[0], safe);
            String_Builder sb = {0};
            sb_push_str((&(sb)), attributes_to_string((t)->attributes));
            sb_push_str((&(sb)), array_type);
            if (safe)
            {
                sb_push_str((&(sb)), s403);
            }
            else
            {
                sb_push((&(sb)), 42);
            }
            string ret = sb_to_string((&(sb)));
            sb_free((&(sb)));
            return ret;
            break;
        }
        case 5: {
            Type_Choice* t = (&((type_)._5));
            todo(s404, s405, 2484);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((type_)._6));
            todo(s406, s407, 2487);
            break;
        }
        case 7: {
            Type_Custom* t = (&((type_)._7));
            Token* name = (t)->name;
            String_Builder sb = {0};
            sb_push_str((&(sb)), attributes_to_string((t)->attributes));
            sb_push_str((&(sb)), (name)->tok);
            string ret = sb_to_string((&(sb)));
            sb_free((&(sb)));
            return ret;
            break;
        }
        case 8: {
            Type_Unknown* t = (&((type_)._8));
            assert((t)->resolved, s408, s409, 2499);
            return get_c_type((t)->type_[0], safe);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "ast.lace", 2388);
            break;
        }
        }
    }
Ast ast_start(Token* tokens)
    {
        Ast ast = {0};
        ((ast).tokens = tokens);
        ((ast).strings_index = 0);
        ((ast).index = 0);
        ((ast).scopes = array_new(Scope));
        ((ast).types = array_new(Type));
        ((ast).procs = array_new(Proc_Header_Node));
        ((ast).strings = array_new(String_Literal));
        ((ast).generic_requests = array_new(Generic_Type_Request));
        ((ast).parsing_generic_scope = false);
        ((ast).root_block = create_block((&(ast)), true, __lace_sub((long)(0), (long)(1), "ast.lace", 2517), 0));
        return ast;
    }
bool is_ident_char(unsigned char c)
    {
        if (((c >= 97) && (c <= 122)))
        {
            return true;
        }
        if (((c >= 65) && (c <= 90)))
        {
            return true;
        }
        if (((c >= 48) && (c <= 57)))
        {
            return true;
        }
        if ((c == 95))
        {
            return true;
        }
        return false;
    }
string module_prefix_from_path(string path)
    {
        String_Builder sb = {0};
        sb_push_str((&(sb)), s410);
        for(int i = 0;
(i < (path).length);(i = __lace_add((long)(i), (long)(1), "modules.lace", 84)))
        {
            unsigned char c = (path).ptr[i];
            if (is_ident_char(c))
            {
                sb_push((&(sb)), c);
            }
            else
            {
                sb_push((&(sb)), 95);
            }
        }
        sb_push_str((&(sb)), s411);
        string ret = sb_to_string((&(sb)));
        sb_free((&(sb)));
        return ret;
    }
string path_dirname(string path)
    {
        int last = __lace_sub((long)(0), (long)(1), "modules.lace", 99);
        for(int i = 0;
(i < (path).length);(i = __lace_add((long)(i), (long)(1), "modules.lace", 100)))
        {
            if (((path).ptr[i] == 47))
            {
                (last = i);
            }
        }
        if ((last < 0))
        {
            return s412;
        }
        if ((last == 0))
        {
            return s413;
        }
        string ret = (string){last,(path).ptr};
        return ret;
    }
string path_basename(string path)
    {
        int start = 0;
        for(int i = 0;
(i < (path).length);(i = __lace_add((long)(i), (long)(1), "modules.lace", 117)))
        {
            if (((path).ptr[i] == 47))
            {
                (start = __lace_add((int)(i), (int)(1), "modules.lace", 119));
            }
        }
        string ret = (string){__lace_sub((unsigned int)((path).length), (unsigned int)(start), "modules.lace", 122),((path).ptr + start)};
        return ret;
    }
string path_stem(string path)
    {
        string base = path_basename(path);
        int dot = __lace_sub((long)(0), (long)(1), "modules.lace", 128);
        for(int i = 0;
(i < (base).length);(i = __lace_add((long)(i), (long)(1), "modules.lace", 129)))
        {
            if (((base).ptr[i] == 46))
            {
                (dot = i);
            }
        }
        if ((dot > 0))
        {
            string ret = (string){dot,(base).ptr};
            return ret;
        }
        return base;
    }
string join_paths(string dir, string name)
    {
        if ((((name).length > 0) && ((name).ptr[0] == 47)))
        {
            return name;
        }
        if (((dir).length == 0))
        {
            return name;
        }
        String_Builder sb = {0};
        sb_push_str((&(sb)), dir);
        if (((dir).ptr[__lace_sub((unsigned int)((dir).length), (unsigned int)(1), "modules.lace", 150)] != 47))
        {
            sb_push((&(sb)), 47);
        }
        sb_push_str((&(sb)), name);
        string ret = sb_to_string((&(sb)));
        sb_free((&(sb)));
        return ret;
    }
string normalize_module_path(string path)
    {
        bool is_abs = false;
        if ((((path).length > 0) && ((path).ptr[0] == 47)))
        {
            (is_abs = true);
        }
        string* parts = array_new(string);
        int i = 0;
        while((i < (path).length))
        {
            while(((i < (path).length) && ((path).ptr[i] == 47)))
            {
                (i = __lace_add((int)(i), (int)(1), "modules.lace", 168));
            }
            int start = i;
            while(((i < (path).length) && ((path).ptr[i] != 47)))
            {
                (i = __lace_add((int)(i), (int)(1), "modules.lace", 172));
            }
            if ((i > start))
            {
                string comp = (string){__lace_sub((int)(i), (int)(start), "modules.lace", 175),((path).ptr + start)};
                if (strcmp(comp, s414))
                {
                }
                else
if (strcmp(comp, s415))
                {
                    int sz = array_size(parts);
                    if ((sz > 0))
                    {
                        array_resize(parts, __lace_sub((int)(sz), (int)(1), "modules.lace", 181));
                    }
                }
                else
                {
                    array_append((parts), (comp));
                }
            }
        }
        String_Builder sb = {0};
        if (is_abs)
        {
            sb_push((&(sb)), 47);
        }
        for(int j = 0;
(j < array_size(parts));(j = __lace_add((long)(j), (long)(1), "modules.lace", 192)))
        {
            if ((j > 0))
            {
                sb_push((&(sb)), 47);
            }
            string part = (*__lace_dyn_addr(parts, j, "modules.lace", 196));
            sb_push_str((&(sb)), part);
        }
        string ret = sb_to_string((&(sb)));
        array_free(parts);
        sb_free((&(sb)));
        return ret;
    }
bool file_exists(string path)
    {
        int fd = open((path).ptr, O_RDONLY, 0);
        if ((fd < 0))
        {
            return false;
        }
        close(fd);
        return true;
    }
string resolve_bare_module_path(string name, string* search_dirs)
    {
        string file_name = concat_name(name, s416);
        for(int i = 0;
(i < array_size(search_dirs));(i = __lace_add((long)(i), (long)(1), "modules.lace", 216)))
        {
            string dir = (*__lace_dyn_addr(search_dirs, i, "modules.lace", 217));
            string cand = join_paths(dir, file_name);
            if (file_exists(cand))
            {
                return normalize_module_path(cand);
            }
        }
        string roots[5] = {s417,s418,s419,s420,s421};
        for(int i = 0;
(i < 5);(i = __lace_add((long)(i), (long)(1), "modules.lace", 224)))
        {
            string root_dir = roots[__lace_check_index(i, 5, "modules.lace", 225)];
            string cand = join_paths(root_dir, file_name);
            if (file_exists(cand))
            {
                return normalize_module_path(cand);
            }
        }
        return s422;
    }
unsigned char close_brace()
    {
        unsigned char close_c = 125;
        return close_c;
    }
Stripped_Imports strip_imports(Token* tokens, string filename)
    {
        Token* out_tokens = array_new(Token);
        Import_Decl* imports = array_new(Import_Decl);
        int brace_depth = 0;
        int paren_depth = 0;
        int square_depth = 0;
        int i = 0;
        int len = array_size(tokens);
        while((i < len))
        {
            Token tok = (*__lace_dyn_addr(tokens, i, "modules.lace", 248));
            if (((brace_depth == 0) && ((paren_depth == 0) && ((square_depth == 0) && ((tok).tt == TK_IMPORT)))))
            {
                Token* tok_ptr = (&((*__lace_dyn_addr(tokens, i, "modules.lace", 250))));
                (i = __lace_add((int)(i), (int)(1), "modules.lace", 251));
                if ((i >= len))
                {
                    compile_error(tok_ptr, s423, s424, 253);
                }
                Import_Decl decl = (Import_Decl){tok_ptr,s425,false,false,array_new(string),s426,__lace_sub((long)(0), (long)(1), "modules.lace", 255)};
                Token current = (*__lace_dyn_addr(tokens, i, "modules.lace", 256));
                if (((current).tt == TK_DOUBLE_QUOTE))
                {
                    ((decl).raw_name = (current).tok);
                    ((decl).is_path = true);
                    ((decl).namespace = path_stem((current).tok));
                    (i = __lace_add((int)(i), (int)(1), "modules.lace", 261));
                }
                else
if (((current).tt == TK_WORD))
                {
                    ((decl).raw_name = (current).tok);
                    ((decl).is_path = false);
                    ((decl).namespace = (current).tok);
                    (i = __lace_add((int)(i), (int)(1), "modules.lace", 266));
                }
                else
                {
                    compile_error(tok_ptr, s427, s428, 268);
                }
                bool alias_used = false;
                if ((i < len))
                {
                    Token maybe_as = (*__lace_dyn_addr(tokens, i, "modules.lace", 272));
                    if ((((maybe_as).tt == TK_WORD) && strcmp((maybe_as).tok, s429)))
                    {
                        (alias_used = true);
                        (i = __lace_add((int)(i), (int)(1), "modules.lace", 275));
                        if ((i >= len))
                        {
                            compile_error(tok_ptr, s430, s431, 277);
                        }
                        Token alias_tok = (*__lace_dyn_addr(tokens, i, "modules.lace", 279));
                        if (((alias_tok).tt != TK_WORD))
                        {
                            compile_error(tok_ptr, s432, s433, 281);
                        }
                        ((decl).namespace = (alias_tok).tok);
                        (i = __lace_add((int)(i), (int)(1), "modules.lace", 284));
                    }
                }
                if ((i >= len))
                {
                    compile_error(tok_ptr, s434, s435, 288);
                }
                (current = (*__lace_dyn_addr(tokens, i, "modules.lace", 290)));
                if (((current).tt == TK_COLON))
                {
                    if (alias_used)
                    {
                        compile_error(tok_ptr, s436, s437, 293);
                    }
                    ((decl).has_selection = true);
                    ((decl).namespace = s438);
                    (i = __lace_add((int)(i), (int)(1), "modules.lace", 297));
                    while(true)
                    {
                        if ((i >= len))
                        {
                            compile_error(tok_ptr, s439, s440, 300);
                        }
                        Token sel_tok = (*__lace_dyn_addr(tokens, i, "modules.lace", 302));
                        if (((sel_tok).tt != TK_WORD))
                        {
                            compile_error(tok_ptr, s441, s442, 304);
                        }
                        array_append(((decl).selected), ((sel_tok).tok));
                        (i = __lace_add((int)(i), (int)(1), "modules.lace", 307));
                        if ((i >= len))
                        {
                            compile_error(tok_ptr, s443, s444, 309);
                        }
                        Token next_tok = (*__lace_dyn_addr(tokens, i, "modules.lace", 311));
                        if (((next_tok).tt == TK_COMMA))
                        {
                            (i = __lace_add((int)(i), (int)(1), "modules.lace", 313));
                        }
                        else
if (((next_tok).tt == TK_SEMICOLON))
                        {
                            (i = __lace_add((int)(i), (int)(1), "modules.lace", 315));
                            break;
                        }
                        else
                        {
                            compile_error(tok_ptr, s445, s446, 318);
                        }
                    }
                }
                else
if (((current).tt == TK_SEMICOLON))
                {
                    (i = __lace_add((int)(i), (int)(1), "modules.lace", 322));
                }
                else
                {
                    compile_error(tok_ptr, s447, s448, 324);
                }
                array_append((imports), (decl));
            }
            else
            {
                if (((tok).tt == TK_OPEN_CURLY))
                {
                    (brace_depth = __lace_add((int)(brace_depth), (int)(1), "modules.lace", 329));
                }
                else
if (((tok).tt == TK_CLOSE_CURLY))
                {
                    (brace_depth = __lace_sub((int)(brace_depth), (int)(1), "modules.lace", 331));
                }
                else
if (((tok).tt == TK_OPEN_PAREN))
                {
                    (paren_depth = __lace_add((int)(paren_depth), (int)(1), "modules.lace", 333));
                }
                else
if (((tok).tt == TK_CLOSE_PAREN))
                {
                    (paren_depth = __lace_sub((int)(paren_depth), (int)(1), "modules.lace", 335));
                }
                else
if (((tok).tt == TK_OPEN_SQUARE))
                {
                    (square_depth = __lace_add((int)(square_depth), (int)(1), "modules.lace", 337));
                }
                else
if (((tok).tt == TK_CLOSE_SQUARE))
                {
                    (square_depth = __lace_sub((int)(square_depth), (int)(1), "modules.lace", 339));
                }
                array_append((out_tokens), (tok));
                (i = __lace_add((int)(i), (int)(1), "modules.lace", 342));
            }
        }
        Stripped_Imports ret = (Stripped_Imports){out_tokens,imports};
        return ret;
    }
int find_module_by_path(Module_State* state, string path)
    {
        for(int i = 0;
(i < array_size((state)->modules));(i = __lace_add((long)(i), (long)(1), "modules.lace", 350)))
        {
            string mod_path = ((state)->modules[i]).path;
            if (strcmp(mod_path, path))
            {
                return i;
            }
        }
        return __lace_sub((long)(0), (long)(1), "modules.lace", 356);
    }
int load_module(Module_State* state, string path_in, Token* import_tok, bool is_core)
    {
        string path = normalize_module_path(path_in);
        int existing = find_module_by_path(state, path);
        if ((existing >= 0))
        {
            int status = ((state)->modules[existing]).status;
            if ((status == 0))
            {
                compile_error(import_tok, s449, s450, 365);
            }
            return existing;
        }
        if (!file_exists(path))
        {
            compile_error(import_tok, s451, s452, 370);
        }
        string src = read_file_to_string(path);
        register_source(path, src);
        Token* tokens = tokenize((&(src)), path);
        Stripped_Imports stripped = strip_imports(tokens, path);
        string prefix = module_prefix_from_path(path);
        if (is_core)
        {
            (prefix = s453);
        }
        Module_Record rec = (Module_Record){path,prefix,is_core,0,(stripped).tokens,(stripped).imports,array_new(string),array_new(string),array_new(string)};
        int idx = array_size((state)->modules);
        array_append(((state)->modules), (rec));
        int imp_count = array_size(((state)->modules[idx]).imports);
        for(int i = 0;
(i < imp_count);(i = __lace_add((long)(i), (long)(1), "modules.lace", 388)))
        {
            Token* imp_tok = (((state)->modules[idx]).imports[i]).import_tok;
            string raw_name = (((state)->modules[idx]).imports[i]).raw_name;
            bool is_path = (((state)->modules[idx]).imports[i]).is_path;
            string target_path = s454;
            if (is_path)
            {
                string dir = path_dirname(path);
                string joined = join_paths(dir, raw_name);
                (target_path = normalize_module_path(joined));
            }
            else
            {
                (target_path = resolve_bare_module_path(raw_name, (state)->search_dirs));
                if (((target_path).length == 0))
                {
                    compile_error(imp_tok, s455, s456, 400);
                }
            }
            bool target_is_core = false;
            if ((!is_path && strcmp(raw_name, s457)))
            {
                (target_is_core = true);
            }
            int target_idx = load_module(state, target_path, imp_tok, target_is_core);
            ((((state)->modules[idx]).imports[i]).target_module = target_idx);
        }
        (((state)->modules[idx]).status = 1);
        return idx;
    }
void topo_visit(Module_State* state, int idx)
    {
        if (((state)->visited[idx] != 0))
        {
            return;        }
        ((state)->visited[idx] = 1);
        int count = array_size(((state)->modules[idx]).imports);
        for(int i = 0;
(i < count);(i = __lace_add((long)(i), (long)(1), "modules.lace", 420)))
        {
            int target = (((state)->modules[idx]).imports[i]).target_module;
            if ((target >= 0))
            {
                topo_visit(state, target);
            }
        }
        array_append(((state)->order), (idx));
    }
bool list_contains(string* items, string name)
    {
        for(int i = 0;
(i < array_size(items));(i = __lace_add((long)(i), (long)(1), "modules.lace", 430)))
        {
            string item = (*__lace_dyn_addr(items, i, "modules.lace", 431));
            if (strcmp(item, name))
            {
                return true;
            }
        }
        return false;
    }
string concat_name(string prefix, string name)
    {
        String_Builder sb = {0};
        sb_push_str((&(sb)), prefix);
        sb_push_str((&(sb)), name);
        string ret = sb_to_string((&(sb)));
        sb_free((&(sb)));
        return ret;
    }
string mapping_find(Name_Mapping* mappings, string name)
    {
        for(int i = 0;
(i < array_size(mappings));(i = __lace_add((long)(i), (long)(1), "modules.lace", 449)))
        {
            Name_Mapping m = (*__lace_dyn_addr(mappings, i, "modules.lace", 450));
            if (strcmp((m).old_name, name))
            {
                return (m).new_name;
            }
        }
        return s458;
    }
void collect_exports(Module_State* state, int idx, Ast* ast)
    {
        string* val_exports = array_new(string);
        string* ext_exports = array_new(string);
        Block_Node* rb = (&((ast)->root_block));
        for(int i = 0;
(i < array_size((rb)->statements));(i = __lace_add((long)(i), (long)(1), "modules.lace", 462)))
        {
            Statement* stmt = (&((rb)->statements[i]));
            switch(((Statement*)(stmt))->_tag) {
            case 1: {
                Decl_Node* st = (&((stmt)->_1));
                Decl_Node* d_choice = st;
                switch(((Decl_Node*)(d_choice))->_tag) {
                case 0: {
                    Variable_Decl_Node* d = (&((d_choice)->_0));
                    Token* sym = (d)->symbol;
                    string sym_name = (sym)->tok;
                    array_append((val_exports), (sym_name));
                    Type* vt = (&((d)->var_type));
                    switch(((Type*)(vt))->_tag) {
                    case 2: {
                        Type_Proc* td = (&((vt)->_2));
                        Attribute* attrs = (td)->attributes;
                        bool is_ext = false;
                        for(int ai = 0;
(ai < array_size(attrs));(ai = __lace_add((long)(ai), (long)(1), "modules.lace", 477)))
                        {
                            Attribute attr = (*__lace_dyn_addr(attrs, ai, "modules.lace", 478));
                            if (((attr).kind == ATTRIBUTE_EXTERN))
                            {
                                (is_ext = true);
                            }
                        }
                        if (is_ext)
                        {
                            array_append((ext_exports), (sym_name));
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* td = (&((vt)->_0));
                        break;
                    }
                    case 1: {
                        Type_Pointer* td = (&((vt)->_1));
                        break;
                    }
                    case 3: {
                        Type_Array* td = (&((vt)->_3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* td = (&((vt)->_4));
                        break;
                    }
                    case 5: {
                        Type_Choice* td = (&((vt)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* td = (&((vt)->_6));
                        break;
                    }
                    case 7: {
                        Type_Custom* td = (&((vt)->_7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* td = (&((vt)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "modules.lace", 473);
                        break;
                    }
                    }
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "modules.lace", 467);
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = (&((stmt)->_0));
                break;
            }
            case 2: {
                Return_Node* st = (&((stmt)->_2));
                break;
            }
            case 3: {
                Continue_Node* st = (&((stmt)->_3));
                break;
            }
            case 4: {
                Break_Node* st = (&((stmt)->_4));
                break;
            }
            case 5: {
                Reserve_Statement* st = (&((stmt)->_5));
                break;
            }
            case 6: {
                Unchecked_Block_Node* st = (&((stmt)->_6));
                break;
            }
            case 7: {
                Arena_Block_Node* st = (&((stmt)->_7));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "modules.lace", 464);
                break;
            }
            }
        }
        string* type_exports = array_new(string);
        for(int i = 0;
(i < array_size((ast)->types));(i = __lace_add((long)(i), (long)(1), "modules.lace", 509)))
        {
            Type* tp = (&((ast)->types[i]));
            switch(((Type*)(tp))->_tag) {
            case 6: {
                Type_Custom_Decl* t = (&((tp)->_6));
                Token* name_tok = (t)->name;
                array_append((type_exports), ((name_tok)->tok));
                break;
            }
            case 5: {
                Type_Choice* t = (&((tp)->_5));
                Token* name_tok = (t)->name;
                array_append((type_exports), ((name_tok)->tok));
                break;
            }
            case 0: {
                Type_Builtin* t = (&((tp)->_0));
                break;
            }
            case 1: {
                Type_Pointer* t = (&((tp)->_1));
                break;
            }
            case 2: {
                Type_Proc* t = (&((tp)->_2));
                break;
            }
            case 3: {
                Type_Array* t = (&((tp)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((tp)->_4));
                break;
            }
            case 7: {
                Type_Custom* t = (&((tp)->_7));
                break;
            }
            case 8: {
                Type_Unknown* t = (&((tp)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "modules.lace", 511);
                break;
            }
            }
        }
        (((state)->modules[idx]).value_exports = val_exports);
        (((state)->modules[idx]).type_exports = type_exports);
        (((state)->modules[idx]).extern_values = ext_exports);
    }
Token* rewrite_qualified_tokens(Module_State* state, int idx)
    {
        Token* tokens = ((state)->modules[idx]).tokens;
        Token* out = array_new(Token);
        int i = 0;
        int len = array_size(tokens);
        while((i < len))
        {
            Token tok = (*__lace_dyn_addr(tokens, i, "modules.lace", 540));
            bool replaced = false;
            if ((((tok).tt == TK_WORD) && (__lace_add((int)(i), (int)(2), "modules.lace", 542) < len)))
            {
                Token dot_tok = (*__lace_dyn_addr(tokens, __lace_add((int)(i), (int)(1), "modules.lace", 543), "modules.lace", 543));
                Token member_tok = (*__lace_dyn_addr(tokens, __lace_add((int)(i), (int)(2), "modules.lace", 544), "modules.lace", 544));
                if ((((dot_tok).tt == TK_DOT) && ((member_tok).tt == TK_WORD)))
                {
                    int target_mod_i = __lace_sub((long)(0), (long)(1), "modules.lace", 546);
                    Import_Decl* imports = ((state)->modules[idx]).imports;
                    for(int j = 0;
(j < array_size(imports));(j = __lace_add((long)(j), (long)(1), "modules.lace", 548)))
                    {
                        Import_Decl imp = (*__lace_dyn_addr(imports, j, "modules.lace", 549));
                        if (!(imp).has_selection)
                        {
                            string ns = (imp).namespace;
                            if (strcmp(ns, (tok).tok))
                            {
                                (target_mod_i = (imp).target_module);
                            }
                        }
                    }
                    if ((target_mod_i >= 0))
                    {
                        string target_prefix = ((state)->modules[target_mod_i]).prefix;
                        string member_name = (member_tok).tok;
                        bool in_val = list_contains(((state)->modules[target_mod_i]).value_exports, member_name);
                        bool in_type = list_contains(((state)->modules[target_mod_i]).type_exports, member_name);
                        if ((!in_val && !in_type))
                        {
                            Token* use_tok = (&((*__lace_dyn_addr(tokens, i, "modules.lace", 563))));
                            compile_error(use_tok, s459, s460, 564);
                        }
                        string new_name = member_name;
                        if (!list_contains(((state)->modules[target_mod_i]).extern_values, member_name))
                        {
                            (new_name = concat_name(target_prefix, member_name));
                        }
                        Token new_tok = (Token){(tok).x,(tok).y,new_name,TK_WORD,(tok).filename};
                        array_append((out), (new_tok));
                        (i = __lace_add((int)(i), (int)(3), "modules.lace", 572));
                        (replaced = true);
                    }
                }
            }
            if (!replaced)
            {
                array_append((out), (tok));
                (i = __lace_add((int)(i), (int)(1), "modules.lace", 579));
            }
        }
        return out;
    }
void validate_imports(Module_State* state, int idx)
    {
        Import_Decl* imports = ((state)->modules[idx]).imports;
        for(int i = 0;
(i < array_size(imports));(i = __lace_add((long)(i), (long)(1), "modules.lace", 587)))
        {
            Import_Decl imp = (*__lace_dyn_addr(imports, i, "modules.lace", 588));
            if ((imp).has_selection)
            {
                int target = (imp).target_module;
                string* val_exports = ((state)->modules[target]).value_exports;
                string* type_exports = ((state)->modules[target]).type_exports;
                for(int j = 0;
(j < array_size((imp).selected));(j = __lace_add((long)(j), (long)(1), "modules.lace", 593)))
                {
                    string sel_name = (imp).selected[j];
                    bool in_val = list_contains(val_exports, sel_name);
                    bool in_type = list_contains(type_exports, sel_name);
                    if ((!in_val && !in_type))
                    {
                        compile_error((imp).import_tok, s461, s462, 598);
                    }
                }
            }
        }
    }
int rw_lookup_scope(Scope* scopes, unsigned int start_scope, string name)
    {
        unsigned int cur = start_scope;
        while(true)
        {
            Scope scope = (*__lace_dyn_addr(scopes, cur, "modules.lace", 608));
            Variable_Decl_Node* map = (scope).map;
            for(int i = 0;
(i < array_size(map));(i = __lace_add((long)(i), (long)(1), "modules.lace", 610)))
            {
                Variable_Decl_Node* vd = (&((*__lace_dyn_addr(map, i, "modules.lace", 611))));
                Token* sym = (vd)->symbol;
                if (strcmp((sym)->tok, name))
                {
                    return cur;
                }
            }
            if ((cur == 0))
            {
                return __lace_sub((long)(0), (long)(1), "modules.lace", 618);
            }
            (cur = (scope).parent_scope);
        }
        return __lace_sub((long)(0), (long)(1), "modules.lace", 622);
    }
void rw_type_name_token(Rewrite_Context* ctx, Token* tok)
    {
        string name = (tok)->tok;
        if (strcmp(name, s463))
        {
            return;        }
        if (list_contains((ctx)->own_types, name))
        {
            ((tok)->tok = concat_name((ctx)->prefix, name));
            return;        }
        string mapped = mapping_find((ctx)->selected_types, name);
        if (((mapped).length > 0))
        {
            ((tok)->tok = mapped);
            return;        }
        if (!(ctx)->is_core)
        {
            if (list_contains((ctx)->core_types, name))
            {
                ((tok)->tok = concat_name(s464, name));
                return;            }
        }
    }
void rw_value_token(Rewrite_Context* ctx, Token* tok, unsigned int scope)
    {
        string name = (tok)->tok;
        int sid = rw_lookup_scope(((ctx)->ast)->scopes, scope, name);
        if ((sid == 0))
        {
            if ((strcmp(name, s465) && (ctx)->is_root))
            {
                return;            }
            if (list_contains((ctx)->extern_values, name))
            {
                return;            }
            if (list_contains((ctx)->own_values, name))
            {
                ((tok)->tok = concat_name((ctx)->prefix, name));
            }
            return;        }
        if ((sid > 0))
        {
            return;        }
        string mapped = mapping_find((ctx)->selected_values, name);
        if (((mapped).length > 0))
        {
            ((tok)->tok = mapped);
            return;        }
        if (!(ctx)->is_core)
        {
            if ((strcmp(name, s466) || strcmp(name, s467)))
            {
                return;            }
            if (list_contains((ctx)->core_values, name))
            {
                if (list_contains((ctx)->core_extern_values, name))
                {
                    return;                }
                ((tok)->tok = concat_name(s468, name));
                return;            }
        }
    }
void rw_type(Rewrite_Context* ctx, Type* t)
    {
        if ((t == 0))
        {
            return;        }
        switch(((Type*)(t))->_tag) {
        case 7: {
            Type_Custom* tt = (&((t)->_7));
            rw_type_name_token(ctx, (tt)->name);
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)->_1));
            rw_type(ctx, (tt)->inner);
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)->_3));
            rw_type(ctx, (tt)->array_type);
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)->_4));
            rw_type(ctx, (tt)->array_type);
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)->_2));
            Variable_Decl_Node* args = (tt)->args;
            for(int i = 0;
(i < array_size(args));(i = __lace_add((long)(i), (long)(1), "modules.lace", 703)))
            {
                Variable_Decl_Node* arg = (&((*__lace_dyn_addr(args, i, "modules.lace", 704))));
                Type* arg_type = (&((arg)->var_type));
                rw_type(ctx, arg_type);
            }
            if (((tt)->return_type != 0))
            {
                rw_type(ctx, (tt)->return_type);
            }
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((t)->_0));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)->_6));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "modules.lace", 688);
            break;
        }
        }
    }
void rw_expr(Rewrite_Context* ctx, Expression* expr, unsigned int scope)
    {
        switch(((Expression*)(expr))->_tag) {
        case 0: {
            Binary_Node* e = (&((expr)->_0));
            if (((e)->op == OP_ACCESS))
            {
                rw_expr(ctx, (e)->lhs, scope);
            }
            else
            {
                rw_expr(ctx, (e)->lhs, scope);
                rw_expr(ctx, (e)->rhs, scope);
            }
            break;
        }
        case 1: {
            Number_Node* e = (&((expr)->_1));
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr)->_2));
            rw_value_token(ctx, (e)->symbol, scope);
            break;
        }
        case 3: {
            Call_Node* e = (&((expr)->_3));
            rw_value_token(ctx, (e)->name, scope);
            for(int i = 0;
(i < array_size((e)->args));(i = __lace_add((long)(i), (long)(1), "modules.lace", 735)))
            {
                Expression* arg = (&((e)->args[i]));
                rw_expr(ctx, arg, scope);
            }
            break;
        }
        case 4: {
            String_Literal* e = (&((expr)->_4));
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr)->_5));
            if (((e)->base != 0))
            {
                rw_expr(ctx, (e)->base, scope);
            }
            if (((e)->expr != 0))
            {
                rw_expr(ctx, (e)->expr, scope);
            }
            if (((e)->cast_to != 0))
            {
                rw_type(ctx, (e)->cast_to);
            }
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr)->_6));
            rw_type_name_token(ctx, (e)->name);
            for(int i = 0;
(i < array_size((e)->exprs));(i = __lace_add((long)(i), (long)(1), "modules.lace", 754)))
            {
                Expression* arg = (&((e)->exprs[i]));
                rw_expr(ctx, arg, scope);
            }
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr)->_7));
            for(int i = 0;
(i < array_size((e)->elements));(i = __lace_add((long)(i), (long)(1), "modules.lace", 760)))
            {
                Expression* arg = (&((e)->elements[i]));
                rw_expr(ctx, arg, scope);
            }
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "modules.lace", 720);
            break;
        }
        }
    }
void rw_type_proc_args(Rewrite_Context* ctx, Type_Proc* pt)
    {
        Variable_Decl_Node* args = (pt)->args;
        for(int i = 0;
(i < array_size(args));(i = __lace_add((long)(i), (long)(1), "modules.lace", 770)))
        {
            Variable_Decl_Node* arg = (&((*__lace_dyn_addr(args, i, "modules.lace", 771))));
            Type* arg_type = (&((arg)->var_type));
            rw_type(ctx, arg_type);
        }
        if (((pt)->return_type != 0))
        {
            rw_type(ctx, (pt)->return_type);
        }
    }
void rw_if_node(Rewrite_Context* ctx, If_Node* node)
    {
        if (((node)->condition != 0))
        {
            rw_expr(ctx, (node)->condition, ((node)->block).scope);
        }
        rw_block(ctx, (&((node)->block)));
        if (((node)->next != 0))
        {
            rw_if_node(ctx, (node)->next);
        }
    }
void rw_block(Rewrite_Context* ctx, Block_Node* block)
    {
        for(int i = 0;
(i < array_size((block)->statements));(i = __lace_add((long)(i), (long)(1), "modules.lace", 791)))
        {
            Statement* stmt = (&((block)->statements[i]));
            rw_statement(ctx, stmt, (block)->scope);
        }
        for(int i = 0;
(i < array_size((block)->defers));(i = __lace_add((long)(i), (long)(1), "modules.lace", 795)))
        {
            Expression* defer_expr = (&((block)->defers[i]));
            rw_expr(ctx, defer_expr, (block)->scope);
        }
    }
void rw_match_node(Rewrite_Context* ctx, Match_Node* node, unsigned int scope)
    {
        for(int i = 0;
(i < array_size((node)->fields));(i = __lace_add((long)(i), (long)(1), "modules.lace", 802)))
        {
            Field* field = (&((node)->fields[i]));
            Token* arm_tok = (field)->name;
            if ((arm_tok != 0))
            {
                rw_type_name_token(ctx, arm_tok);
            }
        }
        Variable_Decl_Node* subj = (node)->subject;
        if (((subj)->rhs != 0))
        {
            rw_expr(ctx, (subj)->rhs, scope);
        }
        for(int i = 0;
(i < array_size((node)->blocks));(i = __lace_add((long)(i), (long)(1), "modules.lace", 813)))
        {
            Block_Node* blk = (&((node)->blocks[i]));
            rw_block(ctx, blk);
        }
    }
void rw_statement(Rewrite_Context* ctx, Statement* stmt, unsigned int scope)
    {
        switch(((Statement*)(stmt))->_tag) {
        case 0: {
            Expression_Statement* st = (&((stmt)->_0));
            Expression_Statement* es = st;
            switch(((Expression_Statement*)(es))->_tag) {
            case 0: {
                Expression* inner = (&((es)->_0));
                rw_expr(ctx, inner, scope);
                break;
            }
            case 1: {
                Expression_Statement_With_Block* inner = (&((es)->_1));
                switch(((Expression_Statement_With_Block*)(inner))->_tag) {
                case 0: {
                    If_Node* wb = (&((inner)->_0));
                    rw_if_node(ctx, wb);
                    break;
                }
                case 1: {
                    For_Node* wb = (&((inner)->_1));
                    if (((wb)->init != 0))
                    {
                        rw_statement(ctx, (wb)->init, scope);
                    }
                    if ((wb)->is_classic_for)
                    {
                        if (((wb)->condition != 0))
                        {
                            rw_expr(ctx, (wb)->condition, ((wb)->block).scope);
                        }
                        if (((wb)->post != 0))
                        {
                            rw_expr(ctx, (wb)->post, ((wb)->block).scope);
                        }
                    }
                    else
                    {
                        if (((wb)->condition != 0))
                        {
                            rw_expr(ctx, (wb)->condition, scope);
                        }
                    }
                    rw_block(ctx, (&((wb)->block)));
                    break;
                }
                case 2: {
                    Match_Node* wb = (&((inner)->_2));
                    rw_match_node(ctx, wb, scope);
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "modules.lace", 828);
                    break;
                }
                }
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "modules.lace", 823);
                break;
            }
            }
            break;
        }
        case 1: {
            Decl_Node* st = (&((stmt)->_1));
            Decl_Node* d_choice = st;
            switch(((Decl_Node*)(d_choice))->_tag) {
            case 0: {
                Variable_Decl_Node* d = (&((d_choice)->_0));
                Type* vt = (&((d)->var_type));
                switch(((Type*)(vt))->_tag) {
                case 2: {
                    Type_Proc* td = (&((vt)->_2));
                    rw_type_proc_args(ctx, td);
                    if (((td)->block != 0))
                    {
                        rw_block(ctx, (td)->block);
                    }
                    break;
                }
                case 0: {
                    Type_Builtin* td = (&((vt)->_0));
                    if (((d)->rhs != 0))
                    {
                        rw_expr(ctx, (d)->rhs, scope);
                    }
                    break;
                }
                case 1: {
                    Type_Pointer* td = (&((vt)->_1));
                    rw_type(ctx, vt);
                    if (((d)->rhs != 0))
                    {
                        rw_expr(ctx, (d)->rhs, scope);
                    }
                    break;
                }
                case 3: {
                    Type_Array* td = (&((vt)->_3));
                    rw_type(ctx, vt);
                    if (((d)->rhs != 0))
                    {
                        rw_expr(ctx, (d)->rhs, scope);
                    }
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* td = (&((vt)->_4));
                    rw_type(ctx, vt);
                    if (((d)->rhs != 0))
                    {
                        rw_expr(ctx, (d)->rhs, scope);
                    }
                    break;
                }
                case 5: {
                    Type_Choice* td = (&((vt)->_5));
                    rw_type(ctx, vt);
                    if (((d)->rhs != 0))
                    {
                        rw_expr(ctx, (d)->rhs, scope);
                    }
                    break;
                }
                case 6: {
                    Type_Custom_Decl* td = (&((vt)->_6));
                    rw_type(ctx, vt);
                    if (((d)->rhs != 0))
                    {
                        rw_expr(ctx, (d)->rhs, scope);
                    }
                    break;
                }
                case 7: {
                    Type_Custom* td = (&((vt)->_7));
                    rw_type(ctx, vt);
                    if (((d)->rhs != 0))
                    {
                        rw_expr(ctx, (d)->rhs, scope);
                    }
                    break;
                }
                case 8: {
                    Type_Unknown* td = (&((vt)->_8));
                    if (((d)->rhs != 0))
                    {
                        rw_expr(ctx, (d)->rhs, scope);
                    }
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "modules.lace", 862);
                    break;
                }
                }
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "modules.lace", 859);
                break;
            }
            }
            break;
        }
        case 2: {
            Return_Node* st = (&((stmt)->_2));
            if (((st)->expr != 0))
            {
                rw_expr(ctx, (st)->expr, scope);
            }
            break;
        }
        case 3: {
            Continue_Node* st = (&((stmt)->_3));
            break;
        }
        case 4: {
            Break_Node* st = (&((stmt)->_4));
            break;
        }
        case 5: {
            Reserve_Statement* st = (&((stmt)->_5));
            break;
        }
        case 6: {
            Unchecked_Block_Node* st = (&((stmt)->_6));
            rw_block(ctx, (&((st)->block)));
            break;
        }
        case 7: {
            Arena_Block_Node* st = (&((stmt)->_7));
            rw_block(ctx, (&((st)->block)));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "modules.lace", 820);
            break;
        }
        }
    }
void rw_finish_names(Rewrite_Context* ctx, Ast* ast)
    {
        Block_Node* rb = (&((ast)->root_block));
        for(int i = 0;
(i < array_size((rb)->statements));(i = __lace_add((long)(i), (long)(1), "modules.lace", 938)))
        {
            Statement* stmt = (&((rb)->statements[i]));
            switch(((Statement*)(stmt))->_tag) {
            case 1: {
                Decl_Node* st = (&((stmt)->_1));
                Decl_Node* d_choice = st;
                switch(((Decl_Node*)(d_choice))->_tag) {
                case 0: {
                    Variable_Decl_Node* d = (&((d_choice)->_0));
                    Token* sym = (d)->symbol;
                    string old_name = (sym)->tok;
                    bool skip_main = false;
                    if ((strcmp(old_name, s469) && (ctx)->is_root))
                    {
                        (skip_main = true);
                    }
                    if ((!skip_main && !list_contains((ctx)->extern_values, old_name)))
                    {
                        ((sym)->tok = concat_name((ctx)->prefix, old_name));
                    }
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "modules.lace", 943);
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = (&((stmt)->_0));
                break;
            }
            case 2: {
                Return_Node* st = (&((stmt)->_2));
                break;
            }
            case 3: {
                Continue_Node* st = (&((stmt)->_3));
                break;
            }
            case 4: {
                Break_Node* st = (&((stmt)->_4));
                break;
            }
            case 5: {
                Reserve_Statement* st = (&((stmt)->_5));
                break;
            }
            case 6: {
                Unchecked_Block_Node* st = (&((stmt)->_6));
                break;
            }
            case 7: {
                Arena_Block_Node* st = (&((stmt)->_7));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "modules.lace", 940);
                break;
            }
            }
        }
        for(int i = 0;
(i < array_size((ast)->types));(i = __lace_add((long)(i), (long)(1), "modules.lace", 966)))
        {
            Type* tp = (&((ast)->types[i]));
            switch(((Type*)(tp))->_tag) {
            case 6: {
                Type_Custom_Decl* t = (&((tp)->_6));
                Token* name_tok = (t)->name;
                string old_name = (name_tok)->tok;
                if (((ctx)->is_core && strcmp(old_name, s470)))
                {
                }
                else
                {
                    ((name_tok)->tok = concat_name((ctx)->prefix, old_name));
                }
                break;
            }
            case 5: {
                Type_Choice* t = (&((tp)->_5));
                Token* name_tok = (t)->name;
                string old_name = (name_tok)->tok;
                ((name_tok)->tok = concat_name((ctx)->prefix, old_name));
                break;
            }
            case 0: {
                Type_Builtin* t = (&((tp)->_0));
                break;
            }
            case 1: {
                Type_Pointer* t = (&((tp)->_1));
                break;
            }
            case 2: {
                Type_Proc* t = (&((tp)->_2));
                break;
            }
            case 3: {
                Type_Array* t = (&((tp)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((tp)->_4));
                break;
            }
            case 7: {
                Type_Custom* t = (&((tp)->_7));
                break;
            }
            case 8: {
                Type_Unknown* t = (&((tp)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "modules.lace", 968);
                break;
            }
            }
        }
    }
void rewrite_module(Module_State* state, int idx, Ast* ast)
    {
        Rewrite_Context ctx = {0};
        ((ctx).ast = ast);
        ((ctx).prefix = ((state)->modules[idx]).prefix);
        ((ctx).is_core = ((state)->modules[idx]).is_core);
        ((ctx).is_root = (idx == (state)->root_index));
        ((ctx).own_values = ((state)->modules[idx]).value_exports);
        ((ctx).own_types = ((state)->modules[idx]).type_exports);
        ((ctx).selected_values = array_new(Name_Mapping));
        ((ctx).selected_types = array_new(Name_Mapping));
        int core_idx = (state)->core_index;
        ((ctx).core_values = ((state)->modules[core_idx]).value_exports);
        ((ctx).core_types = ((state)->modules[core_idx]).type_exports);
        ((ctx).extern_values = ((state)->modules[idx]).extern_values);
        ((ctx).core_extern_values = ((state)->modules[core_idx]).extern_values);
        Import_Decl* imports = ((state)->modules[idx]).imports;
        for(int i = 0;
(i < array_size(imports));(i = __lace_add((long)(i), (long)(1), "modules.lace", 1011)))
        {
            Import_Decl imp = (*__lace_dyn_addr(imports, i, "modules.lace", 1012));
            if ((imp).has_selection)
            {
                int target = (imp).target_module;
                string target_prefix = ((state)->modules[target]).prefix;
                for(int j = 0;
(j < array_size((imp).selected));(j = __lace_add((long)(j), (long)(1), "modules.lace", 1016)))
                {
                    string sel_name = (imp).selected[j];
                    string new_name = concat_name(target_prefix, sel_name);
                    if (list_contains(((state)->modules[target]).extern_values, sel_name))
                    {
                        (new_name = sel_name);
                    }
                    if (list_contains(((state)->modules[target]).value_exports, sel_name))
                    {
                        Name_Mapping mapping = (Name_Mapping){sel_name,new_name};
                        array_append(((ctx).selected_values), (mapping));
                    }
                    if (list_contains(((state)->modules[target]).type_exports, sel_name))
                    {
                        Name_Mapping mapping = (Name_Mapping){sel_name,new_name};
                        array_append(((ctx).selected_types), (mapping));
                    }
                }
            }
        }
        rw_block((&(ctx)), (&((ast)->root_block)));
        for(int i = 0;
(i < array_size((ast)->types));(i = __lace_add((long)(i), (long)(1), "modules.lace", 1036)))
        {
            Type* tp = (&((ast)->types[i]));
            switch(((Type*)(tp))->_tag) {
            case 6: {
                Type_Custom_Decl* t = (&((tp)->_6));
                Field* fields = (t)->fields;
                for(int j = 0;
(j < array_size(fields));(j = __lace_add((long)(j), (long)(1), "modules.lace", 1041)))
                {
                    Field* f = (&((*__lace_dyn_addr(fields, j, "modules.lace", 1042))));
                    Type* ft = (&((f)->type_name));
                    rw_type((&(ctx)), ft);
                }
                break;
            }
            case 5: {
                Type_Choice* t = (&((tp)->_5));
                Field* fields = (t)->fields;
                for(int j = 0;
(j < array_size(fields));(j = __lace_add((long)(j), (long)(1), "modules.lace", 1049)))
                {
                    Field* f = (&((*__lace_dyn_addr(fields, j, "modules.lace", 1050))));
                    Type* ft = (&((f)->type_name));
                    rw_type((&(ctx)), ft);
                }
                break;
            }
            case 0: {
                Type_Builtin* t = (&((tp)->_0));
                break;
            }
            case 1: {
                Type_Pointer* t = (&((tp)->_1));
                break;
            }
            case 2: {
                Type_Proc* t = (&((tp)->_2));
                break;
            }
            case 3: {
                Type_Array* t = (&((tp)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((tp)->_4));
                break;
            }
            case 7: {
                Type_Custom* t = (&((tp)->_7));
                break;
            }
            case 8: {
                Type_Unknown* t = (&((tp)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "modules.lace", 1038);
                break;
            }
            }
        }
        for(int i = 0;
(i < array_size((ast)->generic_requests));(i = __lace_add((long)(i), (long)(1), "modules.lace", 1065)))
        {
            Generic_Type_Request* req = (&((ast)->generic_requests[i]));
            Token* base_tok = (req)->base_name;
            rw_type_name_token((&(ctx)), base_tok);
            Type* req_args = (req)->args;
            for(int j = 0;
(j < array_size(req_args));(j = __lace_add((long)(j), (long)(1), "modules.lace", 1070)))
            {
                Type* arg_t = (&((*__lace_dyn_addr(req_args, j, "modules.lace", 1071))));
                rw_type((&(ctx)), arg_t);
            }
        }
        rw_finish_names((&(ctx)), ast);
    }
bool tokens_have_include(Token* tokens)
    {
        for(int i = 0;
(i < array_size(tokens));(i = __lace_add((long)(i), (long)(1), "modules.lace", 1080)))
        {
            Token tok = (*__lace_dyn_addr(tokens, i, "modules.lace", 1081));
            if (((tok).tt == TK_INCLUDE))
            {
                return true;
            }
        }
        return false;
    }
Token* load_program_tokens(string filename, string* search_dirs)
    {
        string probe_src = read_file_to_string(filename);
        register_source(filename, probe_src);
        Token* probe_tokens = tokenize((&(probe_src)), filename);
        if (tokens_have_include(probe_tokens))
        {
            Token* expanded_legacy = expand_includes(probe_tokens, filename);
            return expanded_legacy;
        }
        Module_State state = {0};
        ((state).modules = array_new(Module_Record));
        ((state).order = array_new(int));
        ((state).visited = array_new(int));
        ((state).core_index = __lace_sub((long)(0), (long)(1), "modules.lace", 1104));
        ((state).root_index = __lace_sub((long)(0), (long)(1), "modules.lace", 1105));
        ((state).search_dirs = search_dirs);
        Token core_tok_tmp = create_token(0, 0, s471, s472);
        Token* core_tok = calloc(1, sizeof(Token));
        memcpy(core_tok, (&(core_tok_tmp)), sizeof(Token));
        string core_path = resolve_bare_module_path(s473, search_dirs);
        if (((core_path).length == 0))
        {
            compile_error(core_tok, s474, s475, 1113);
        }
        int core_idx = load_module((&(state)), core_path, core_tok, true);
        ((state).core_index = core_idx);
        string root_path = normalize_module_path(filename);
        int root_idx = core_idx;
        if (!strcmp(root_path, ((state).modules[core_idx]).path))
        {
            (root_idx = load_module((&(state)), root_path, core_tok, false));
        }
        ((state).root_index = root_idx);
        int mod_count = array_size((state).modules);
        for(int i = 0;
(i < mod_count);(i = __lace_add((long)(i), (long)(1), "modules.lace", 1126)))
        {
            array_append(((state).visited), (0));
        }
        topo_visit((&(state)), core_idx);
        if ((root_idx != core_idx))
        {
            topo_visit((&(state)), root_idx);
        }
        Ast* module_asts = array_new(Ast);
        int* module_ast_pos = array_new(int);
        for(int i = 0;
(i < mod_count);(i = __lace_add((long)(i), (long)(1), "modules.lace", 1136)))
        {
            array_append((module_ast_pos), (__lace_sub((long)(0), (long)(1), "modules.lace", 1137)));
        }
        for(int oi = 0;
(oi < array_size((state).order));(oi = __lace_add((long)(oi), (long)(1), "modules.lace", 1139)))
        {
            int idx = (state).order[oi];
            Token* processed = rewrite_qualified_tokens((&(state)), idx);
            (((state).modules[idx]).tokens = processed);
            Ast ast_m = ast_start(processed);
            collect_exports((&(state)), idx, (&(ast_m)));
            int pos = array_size(module_asts);
            array_append((module_asts), (ast_m));
            ((*__lace_dyn_addr(module_ast_pos, idx, "modules.lace", 1147)) = pos);
        }
        for(int idx = 0;
(idx < mod_count);(idx = __lace_add((long)(idx), (long)(1), "modules.lace", 1150)))
        {
            validate_imports((&(state)), idx);
            int pos = (*__lace_dyn_addr(module_ast_pos, idx, "modules.lace", 1152));
            Ast ast_for_rewrite = (*__lace_dyn_addr(module_asts, pos, "modules.lace", 1153));
            rewrite_module((&(state)), idx, (&(ast_for_rewrite)));
        }
        Token* result = array_new(Token);
        for(int oi = 0;
(oi < array_size((state).order));(oi = __lace_add((long)(oi), (long)(1), "modules.lace", 1158)))
        {
            int idx = (state).order[oi];
            int pos = (*__lace_dyn_addr(module_ast_pos, idx, "modules.lace", 1160));
            Token* toks = ((*__lace_dyn_addr(module_asts, pos, "modules.lace", 1161))).tokens;
            for(int j = 0;
(j < array_size(toks));(j = __lace_add((long)(j), (long)(1), "modules.lace", 1162)))
            {
                array_append((result), ((*__lace_dyn_addr(toks, j, "modules.lace", 1163))));
            }
        }
        return result;
    }
void push_call_stack(Token** call_stack, Token* call)
    {
        array_append((call_stack), (call));
    }
Token* pop_call_stack(Token** call_stack)
    {
        unsigned int index = __lace_sub((int)(array_size(call_stack)), (int)(1), "static_analysis.lace", 17);
        array_resize(call_stack, index);
        Token* ret = (*__lace_dyn_addr(call_stack, index, "static_analysis.lace", 19));
        return ret;
    }
void unknown_type_name_error(Token* name)
    {
        String_Builder sb = {0};
        string name_str = (name)->tok;
        sb_push_str((&(sb)), s476);
        sb_push_str((&(sb)), name_str);
        sb_push_str((&(sb)), s477);
        string msg = sb_to_string((&(sb)));
        compile_error(name, msg, s478, 41);
    }
Type* create_type_builtin(unsigned char kind)
    {
        Type* ret = calloc(1, sizeof(Type));
        Type_Builtin t = (Type_Builtin){0,array_new(Attribute)};
        ((t).kind = kind);
        ((ret)->_0 = t);
        return ret;
    }
Type* create_type_pointer(Type* inner)
    {
        Type* ret = calloc(1, sizeof(Type));
        Type_Pointer t = (Type_Pointer){inner,array_new(Attribute),false};
        ((ret)->_1 = t);
        ((ret)->_tag = 1);
        return ret;
    }
Type* create_type_raw_pointer(Type* inner)
    {
        Type* ret = calloc(1, sizeof(Type));
        Type_Pointer t = (Type_Pointer){inner,array_new(Attribute),true};
        ((ret)->_1 = t);
        ((ret)->_tag = 1);
        return ret;
    }
Type* get_builtin_proc_type(string name)
    {
        if (strcmp(name, s479))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s480))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s481))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s482))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s483))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s484))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s485))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s486))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s487))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s488))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s489))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
        {
            return 0;
        }
    }
Variable_Decl_Node* lookup_name(Scope* scopes, unsigned int current_scope, string name)
    {
        Scope scope = (*__lace_dyn_addr(scopes, current_scope, "static_analysis.lace", 102));
        for(int i = 0;
(i < array_size((scope).map));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 103)))
        {
            Variable_Decl_Node* var_decl = (&((scope).map[i]));
            Type var_type = (var_decl)->var_type;
            Token* name_tmp = (var_decl)->symbol;
            string name_t = (name_tmp)->tok;
            if (strcmp(name, name_t))
            {
                return var_decl;
            }
        }
        if ((current_scope == 0))
        {
            return 0;
        }
        else
        {
            return lookup_name(scopes, (scope).parent_scope, name);
        }
    }
Type* get_type_definition_from_name(State* s, unsigned int current_scope, Token* var_name)
    {
        Ast* ast = (s)->ast;
        Scope* scopes = (ast)->scopes;
        Variable_Decl_Node* var_decl = lookup_name(scopes, current_scope, (var_name)->tok);
        if ((var_decl == 0))
        {
            return 0;
        }
        Type var_type = (var_decl)->var_type;
        switch(var_type._tag) {
        case 0: {
            Type_Builtin* v = (&((var_type)._0));
            break;
        }
        case 1: {
            Type_Pointer* v = (&((var_type)._1));
            break;
        }
        case 2: {
            Type_Proc* v = (&((var_type)._2));
            break;
        }
        case 3: {
            Type_Array* v = (&((var_type)._3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* v = (&((var_type)._4));
            break;
        }
        case 5: {
            Type_Choice* v = (&((var_type)._5));
            break;
        }
        case 6: {
            Type_Custom_Decl* v = (&((var_type)._6));
            return lookup_type(s, (v)->name);
            break;
        }
        case 7: {
            Type_Custom* v = (&((var_type)._7));
            return lookup_type(s, (v)->name);
            break;
        }
        case 8: {
            Type_Unknown* v = (&((var_type)._8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 149);
            break;
        }
        }
        todo(s490, s491, 164);
    }
Type* lookup_type(State* s, Token* name)
    {
        Ast* ast = (s)->ast;
        Type* types = (ast)->types;
        string name_str = (name)->tok;
        for(int i = 0;
(i < array_size((ast)->types));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 171)))
        {
            Type* type_ = (&((*__lace_dyn_addr(types, i, "static_analysis.lace", 172))));
            switch(((Type*)(type_))->_tag) {
            case 0: {
                Type_Builtin* t = (&((type_)->_0));
                break;
            }
            case 1: {
                Type_Pointer* t = (&((type_)->_1));
                break;
            }
            case 2: {
                Type_Proc* t = (&((type_)->_2));
                break;
            }
            case 3: {
                Type_Array* t = (&((type_)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((type_)->_4));
                break;
            }
            case 5: {
                Type_Choice* t = (&((type_)->_5));
                Token* type_name = (t)->name;
                string type_name_str = (type_name)->tok;
                if (strcmp(type_name_str, name_str))
                {
                    return type_;
                }
                break;
            }
            case 6: {
                Type_Custom_Decl* t = (&((type_)->_6));
                Token* type_name = (t)->name;
                string type_name_str = (type_name)->tok;
                if (strcmp(type_name_str, name_str))
                {
                    return type_;
                }
                break;
            }
            case 7: {
                Type_Custom* t = (&((type_)->_7));
                break;
            }
            case 8: {
                Type_Unknown* t = (&((type_)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 174);
                break;
            }
            }
        }
        return 0;
    }
bool match_tags(Struct_Init_Node* init, Type_Choice* choice_type, Type* expr_type)
    {
        switch(((Type*)(expr_type))->_tag) {
        case 0: {
            Type_Builtin* et = (&((expr_type)->_0));
            todo(s492, s493, 203);
            break;
        }
        case 1: {
            Type_Pointer* et = (&((expr_type)->_1));
            todo(s494, s495, 204);
            break;
        }
        case 2: {
            Type_Proc* et = (&((expr_type)->_2));
            todo(s496, s497, 205);
            break;
        }
        case 3: {
            Type_Array* et = (&((expr_type)->_3));
            todo(s498, s499, 206);
            break;
        }
        case 4: {
            Type_Dynamic_Array* et = (&((expr_type)->_4));
            todo(s500, s501, 207);
            break;
        }
        case 5: {
            Type_Choice* et = (&((expr_type)->_5));
            todo(s502, s503, 208);
            break;
        }
        case 6: {
            Type_Custom_Decl* et = (&((expr_type)->_6));
            todo(s504, s505, 209);
            break;
        }
        case 7: {
            Type_Custom* et = (&((expr_type)->_7));
            Token* expr_type_name = (et)->name;
            string expr_type_name_str = (expr_type_name)->tok;
            for(int j = 0;
(j < array_size((choice_type)->fields));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 213)))
            {
                Field* field = (&((choice_type)->fields[j]));
                Token* field_token = (field)->name;
                string field_name = (field_token)->tok;
                if (strcmp(field_name, expr_type_name_str))
                {
                    ((init)->tag = (field)->tag);
                    return true;
                }
            }
            break;
        }
        case 8: {
            Type_Unknown* et = (&((expr_type)->_8));
            assert((et)->resolved, s506, s507, 224);
            Type* inner = (et)->type_;
            return match_tags(init, choice_type, inner);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 202);
            break;
        }
        }
        return false;
    }
void determine_choice_tags(State* s, Struct_Init_Node* init, Type_Choice* choice_type)
    {
        Ast* ast = (s)->ast;
        Type* types = (ast)->types;
        int tag = 0;
        assert((init)->is_choice, s508, s509, 236);
        assert((array_size((init)->exprs) == 1), s510, s511, 237);
        Expression expr = (init)->exprs[0];
        Type* expr_type = match_expression(s, (&(expr)));
        bool success = match_tags(init, choice_type, expr_type);
        if (!success)
        {
            panic(s512, s513, 243);
        }
    }
Type* get_proc_return_type(Variable_Decl_Node* p)
    {
        Variable_Decl_Node* proc_var = p;
        Type proc_var_type = (proc_var)->var_type;
        switch(proc_var_type._tag) {
        case 0: {
            Type_Builtin* p_ = (&((proc_var_type)._0));
            panic(s514, s515, 256);
            break;
        }
        case 1: {
            Type_Pointer* p_ = (&((proc_var_type)._1));
            panic(s516, s517, 257);
            break;
        }
        case 2: {
            Type_Proc* p_ = (&((proc_var_type)._2));
            Type* ret_type = (p_)->return_type;
            return ret_type;
            break;
        }
        case 3: {
            Type_Array* p_ = (&((proc_var_type)._3));
            panic(s518, s519, 262);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = (&((proc_var_type)._4));
            panic(s520, s521, 263);
            break;
        }
        case 5: {
            Type_Choice* p_ = (&((proc_var_type)._5));
            panic(s522, s523, 264);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = (&((proc_var_type)._6));
            panic(s524, s525, 265);
            break;
        }
        case 7: {
            Type_Custom* p_ = (&((proc_var_type)._7));
            panic(s526, s527, 266);
            break;
        }
        case 8: {
            Type_Unknown* p_ = (&((proc_var_type)._8));
            todo(s528, s529, 268);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 255);
            break;
        }
        }
    }
Expression* get_proc_default_values(Variable_Decl_Node* p)
    {
        Variable_Decl_Node* proc_var = p;
        Type proc_var_type = (proc_var)->var_type;
        switch(proc_var_type._tag) {
        case 0: {
            Type_Builtin* p_ = (&((proc_var_type)._0));
            panic(s530, s531, 282);
            break;
        }
        case 1: {
            Type_Pointer* p_ = (&((proc_var_type)._1));
            panic(s532, s533, 283);
            break;
        }
        case 2: {
            Type_Proc* p_ = (&((proc_var_type)._2));
            Expression* ret_type = (p_)->default_vals;
            return ret_type;
            break;
        }
        case 3: {
            Type_Array* p_ = (&((proc_var_type)._3));
            panic(s534, s535, 288);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = (&((proc_var_type)._4));
            panic(s536, s537, 289);
            break;
        }
        case 5: {
            Type_Choice* p_ = (&((proc_var_type)._5));
            panic(s538, s539, 290);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = (&((proc_var_type)._6));
            panic(s540, s541, 291);
            break;
        }
        case 7: {
            Type_Custom* p_ = (&((proc_var_type)._7));
            panic(s542, s543, 292);
            break;
        }
        case 8: {
            Type_Unknown* p_ = (&((proc_var_type)._8));
            todo(s544, s545, 294);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 281);
            break;
        }
        }
    }
Variable_Decl_Node* get_proc_args(Variable_Decl_Node* p)
    {
        Variable_Decl_Node* proc_var = p;
        Type proc_var_type = (proc_var)->var_type;
        switch(proc_var_type._tag) {
        case 0: {
            Type_Builtin* p_ = (&((proc_var_type)._0));
            panic(s546, s547, 308);
            break;
        }
        case 1: {
            Type_Pointer* p_ = (&((proc_var_type)._1));
            panic(s548, s549, 309);
            break;
        }
        case 2: {
            Type_Proc* p_ = (&((proc_var_type)._2));
            Variable_Decl_Node* ret_type = (p_)->args;
            return ret_type;
            break;
        }
        case 3: {
            Type_Array* p_ = (&((proc_var_type)._3));
            panic(s550, s551, 314);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = (&((proc_var_type)._4));
            panic(s552, s553, 315);
            break;
        }
        case 5: {
            Type_Choice* p_ = (&((proc_var_type)._5));
            panic(s554, s555, 316);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = (&((proc_var_type)._6));
            panic(s556, s557, 317);
            break;
        }
        case 7: {
            Type_Custom* p_ = (&((proc_var_type)._7));
            panic(s558, s559, 318);
            break;
        }
        case 8: {
            Type_Unknown* p_ = (&((proc_var_type)._8));
            todo(s560, s561, 320);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 307);
            break;
        }
        }
    }
bool check_types(Type* t1, Type* t2)
    {
        unsigned char kind1 = 69;
        unsigned char builtin_kind1 = 0;
        Type* inner1 = 0;
        Type* return_type1 = 0;
        Type* array_type1 = 0;
        Token* name1 = 0;
        switch(((Type*)(t1))->_tag) {
        case 0: {
            Type_Builtin* t1_ = (&((t1)->_0));
            (kind1 = 1);
            (builtin_kind1 = (t1_)->kind);
            break;
        }
        case 1: {
            Type_Pointer* t1_ = (&((t1)->_1));
            (kind1 = 2);
            (inner1 = (t1_)->inner);
            break;
        }
        case 2: {
            Type_Proc* t1_ = (&((t1)->_2));
            (kind1 = 3);
            (return_type1 = (t1_)->return_type);
            break;
        }
        case 3: {
            Type_Array* t1_ = (&((t1)->_3));
            (kind1 = 4);
            (array_type1 = (t1_)->array_type);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t1_ = (&((t1)->_4));
            (kind1 = 5);
            (array_type1 = (t1_)->array_type);
            break;
        }
        case 5: {
            Type_Choice* t1_ = (&((t1)->_5));
            (kind1 = 6);
            break;
        }
        case 6: {
            Type_Custom_Decl* t1_ = (&((t1)->_6));
            (kind1 = 7);
            (name1 = (t1_)->name);
            break;
        }
        case 7: {
            Type_Custom* t1_ = (&((t1)->_7));
            (kind1 = 8);
            (name1 = (t1_)->name);
            break;
        }
        case 8: {
            Type_Unknown* t1_ = (&((t1)->_8));
            (kind1 = 9);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 333);
            break;
        }
        }
        unsigned char kind2 = 69;
        unsigned char builtin_kind2 = 0;
        Type* inner2 = 0;
        Type* return_type2 = 0;
        Type* array_type2 = 0;
        Token* name2 = 0;
        switch(((Type*)(t2))->_tag) {
        case 0: {
            Type_Builtin* t2_ = (&((t2)->_0));
            (kind2 = 1);
            (builtin_kind2 = (t2_)->kind);
            break;
        }
        case 1: {
            Type_Pointer* t2_ = (&((t2)->_1));
            (kind2 = 2);
            (inner2 = (t2_)->inner);
            break;
        }
        case 2: {
            Type_Proc* t2_ = (&((t2)->_2));
            (kind2 = 3);
            (return_type2 = (t2_)->return_type);
            break;
        }
        case 3: {
            Type_Array* t2_ = (&((t2)->_3));
            (kind2 = 4);
            (array_type2 = (t2_)->array_type);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t2_ = (&((t2)->_4));
            (kind2 = 5);
            (array_type2 = (t2_)->array_type);
            break;
        }
        case 5: {
            Type_Choice* t2_ = (&((t2)->_5));
            (kind2 = 6);
            break;
        }
        case 6: {
            Type_Custom_Decl* t2_ = (&((t2)->_6));
            (kind2 = 7);
            (name2 = (t2_)->name);
            break;
        }
        case 7: {
            Type_Custom* t2_ = (&((t2)->_7));
            (kind2 = 8);
            (name2 = (t2_)->name);
            break;
        }
        case 8: {
            Type_Unknown* t2_ = (&((t2)->_8));
            (kind2 = 9);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 352);
            break;
        }
        }
        if ((kind1 != kind2))
        {
            return false;
        }
        if ((kind1 == 1))
        {
            return (builtin_kind1 == builtin_kind2);
        }
        else
if ((kind1 == 2))
        {
            return check_types(inner1, inner2);
        }
        else
if ((kind1 == 3))
        {
            if (((return_type1 == 0) && (return_type2 == 0)))
            {
                return true;
            }
            if (((return_type1 == 0) || (return_type2 == 0)))
            {
                return false;
            }
            return check_types(return_type1, return_type2);
        }
        else
if ((kind1 == 4))
        {
            return check_types(array_type1, array_type2);
        }
        else
if ((kind1 == 5))
        {
            return check_types(array_type1, array_type2);
        }
        else
if ((kind1 == 6))
        {
            return true;
        }
        else
if ((kind1 == 7))
        {
            return strcmp((name1)->tok, (name2)->tok);
        }
        else
if ((kind1 == 8))
        {
            return strcmp((name1)->tok, (name2)->tok);
        }
        else
if ((kind1 == 9))
        {
            panic(s562, s563, 391);
        }
        assert(((kind1 != 69) || (kind2 != 69)), s564, s565, 394);
        return false;
    }
Type* construct_type_custom(Token* name)
    {
        Type_Custom ret_inner = (Type_Custom){name,0};
        Type* ret = calloc(1, sizeof(Type));
        Type ret_tmp = (Type){._tag = 7,._7=ret_inner};
        memcpy(ret, (&(ret_tmp)), sizeof(Type));
        return ret;
    }
void* array_get(int type_size, void* arr, int index)
    {
        assert((arr != 0), s566, s567, 410);
        if (((index >= array_size(arr)) || (index < 0)))
        {
            panic(s568, s569, 412);
        }
        return (arr + __lace_mul((int)(index), (int)(type_size), "static_analysis.lace", 415));
    }
Type* deep_copy_type(Type* t)
    {
        Type* ret = calloc(1, sizeof(Type));
        memcpy(ret, t, sizeof(Type));
        switch(((Type*)(t))->_tag) {
        case 0: {
            Type_Builtin* tt = (&((t)->_0));
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)->_1));
            Type_Pointer p = (ret)->_1;
            ((p).inner = deep_copy_type((tt)->inner));
            ((ret)->_1 = p);
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)->_2));
            Variable_Decl_Node* new_args = array_new(Variable_Decl_Node);
            for(int i = 0;
(i < array_size((tt)->args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 436)))
            {
                Variable_Decl_Node tmp = deep_copy_var_decl((&((tt)->args[i])));
                array_append((new_args), (tmp));
            }
            Type_Proc p = (ret)->_2;
            ((p).args = new_args);
            ((p).default_vals = (tt)->default_vals);
            ((p).attributes = (tt)->attributes);
            ((p).generic_type_symbols = (tt)->generic_type_symbols);
            ((p).name = (tt)->name);
            ((p).new_name = 0);
            ((p).is_generic = false);
            ((p).is_variadic = (tt)->is_variadic);
            ((p).variadic_param = (tt)->variadic_param);
            ((p).variadic_choice_name = (tt)->variadic_choice_name);
            if (((tt)->return_type != 0))
            {
                ((p).return_type = deep_copy_type((tt)->return_type));
            }
            else
            {
                ((p).return_type = 0);
            }
            if (((tt)->block != 0))
            {
                ((p).block = deep_copy_block((tt)->block));
            }
            else
            {
                ((p).block = 0);
            }
            ((ret)->_2 = p);
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)->_3));
            Type_Array a = (ret)->_3;
            ((a).array_type = deep_copy_type((tt)->array_type));
            ((ret)->_3 = a);
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)->_4));
            Type_Dynamic_Array a = (ret)->_4;
            ((a).array_type = deep_copy_type((tt)->array_type));
            ((ret)->_4 = a);
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 427);
            break;
        }
        }
        return ret;
    }
Variable_Decl_Node deep_copy_var_decl(Variable_Decl_Node* v)
    {
        Type* new_type = deep_copy_type((&((v)->var_type)));
        Variable_Decl_Node ret = (Variable_Decl_Node){(v)->symbol,(v)->rhs,new_type[0],(v)->is_arg,(v)->is_match_binding};
        return ret;
    }
Block_Node* deep_copy_block(Block_Node* b)
    {
        Block_Node* ret = calloc(1, sizeof(Block_Node));
        ((ret)->scope = (b)->scope);
        ((ret)->statements = array_new(Statement));
        for(int i = 0;
(i < array_size((b)->statements));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 496)))
        {
            array_append(((ret)->statements), ((b)->statements[i]));
        }
        ((ret)->defers = array_new(Expression));
        for(int i = 0;
(i < array_size((b)->defers));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 500)))
        {
            array_append(((ret)->defers), ((b)->defers[i]));
        }
        ((ret)->defer_positions = array_new(int));
        for(int i = 0;
(i < array_size((b)->defer_positions));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 504)))
        {
            array_append(((ret)->defer_positions), ((b)->defer_positions[i]));
        }
        return ret;
    }
string derive_generic_proc_name(State* s, string base_name, Variable_Decl_Node* args, Token** generic_type_symbols, Call_Node* call)
    {
        String_Builder sb = {0};
        sb_push_str((&(sb)), base_name);
        for(int i = 0;
(i < array_size(args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 521)))
        {
            Variable_Decl_Node* arg = (&((*__lace_dyn_addr(args, i, "static_analysis.lace", 522))));
            Type* arg_type = (&((arg)->var_type));
            for(int j = 0;
(j < array_size(generic_type_symbols));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 524)))
            {
                Token* type_symbol = (*__lace_dyn_addr(generic_type_symbols, j, "static_analysis.lace", 525));
                string type_symbol_str = (type_symbol)->tok;
                Concrete_Type* ct = find_underlying_type(arg_type);
                Token* at_name = 0;
                string at_name_str = {0};
                switch(((Concrete_Type*)(ct))->_tag) {
                case 0: {
                    Type_Builtin* t = (&((ct)->_0));
                    todo(s570, s571, 531);
                    break;
                }
                case 1: {
                    Type_Custom* t = (&((ct)->_1));
                    (at_name = (t)->name);
                    (at_name_str = (at_name)->tok);
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 530);
                    break;
                }
                }
                if (strcmp(at_name_str, type_symbol_str))
                {
                    Expression* expr = array_get(sizeof(Expression), (call)->args, i);
                    Type* expr_type = match_expression(s, expr);
                    Type* sub = underlying_substitution_type(arg_type, expr_type);
                    string type_str = get_c_type(sub[0], true);
                    sb_push((&(sb)), 95);
                    sb_push_str((&(sb)), type_symbol_str);
                    sb_push((&(sb)), 95);
                    sb_push_str((&(sb)), type_str);
                }
            }
        }
        string ret = sb_to_string((&(sb)));
        sb_free((&(sb)));
        return ret;
    }
void substitute_generic_arg_types(State* s, Variable_Decl_Node* args, Token** generic_type_symbols, Call_Node* call)
    {
        for(int i = 0;
(i < array_size(args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 566)))
        {
            Variable_Decl_Node* arg = (&((*__lace_dyn_addr(args, i, "static_analysis.lace", 567))));
            Type* arg_type = (&((arg)->var_type));
            for(int j = 0;
(j < array_size(generic_type_symbols));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 569)))
            {
                Token* type_symbol = (*__lace_dyn_addr(generic_type_symbols, j, "static_analysis.lace", 570));
                string type_symbol_str = (type_symbol)->tok;
                Concrete_Type* ct = find_underlying_type(arg_type);
                Token* at_name = 0;
                string at_name_str = {0};
                switch(((Concrete_Type*)(ct))->_tag) {
                case 0: {
                    Type_Builtin* t = (&((ct)->_0));
                    todo(s572, s573, 576);
                    break;
                }
                case 1: {
                    Type_Custom* t = (&((ct)->_1));
                    (at_name = (t)->name);
                    (at_name_str = (at_name)->tok);
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 575);
                    break;
                }
                }
                if (strcmp(at_name_str, type_symbol_str))
                {
                    Expression* expr = array_get(sizeof(Expression), (call)->args, i);
                    Type* expr_type = match_expression(s, expr);
                    Type* sub = underlying_substitution_type(arg_type, expr_type);
                    replace_underlying_type(arg_type, sub);
                }
            }
        }
    }
void substitute_generic_var_types(State* s, Variable_Decl_Node* var, Token* type_symbol, Call_Node* call, int call_index)
    {
        Type* var_type = (&((var)->var_type));
        string type_symbol_str = (type_symbol)->tok;
        Concrete_Type* ct = find_underlying_type(var_type);
        Token* at_name = 0;
        string at_name_str = {0};
        switch(((Concrete_Type*)(ct))->_tag) {
        case 0: {
            Type_Builtin* t = (&((ct)->_0));
            todo(s574, s575, 606);
            break;
        }
        case 1: {
            Type_Custom* t = (&((ct)->_1));
            (at_name = (t)->name);
            (at_name_str = (at_name)->tok);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 605);
            break;
        }
        }
        if (strcmp(at_name_str, type_symbol_str))
        {
            Expression* expr = array_get(sizeof(Expression), (call)->args, call_index);
            Type* expr_type = match_expression(s, expr);
            Concrete_Type* ct = find_underlying_type(expr_type);
            switch(((Concrete_Type*)(ct))->_tag) {
            case 0: {
                Type_Builtin* c = (&((ct)->_0));
                Type* concrete = create_type_builtin((c)->kind);
                replace_underlying_type(var_type, concrete);
                break;
            }
            case 1: {
                Type_Custom* c = (&((ct)->_1));
                Type* concrete = construct_type_custom((c)->name);
                replace_underlying_type(var_type, concrete);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 616);
                break;
            }
            }
        }
    }
Type* unwrap_one(Type* t_outer)
    {
        switch(((Type*)(t_outer))->_tag) {
        case 1: {
            Type_Pointer* t = (&((t_outer)->_1));
            return (t)->inner;
            break;
        }
        case 0: {
            Type_Builtin* t = (&((t_outer)->_0));
            unreachable(s576, s577, 633);
            break;
        }
        case 2: {
            Type_Proc* t = (&((t_outer)->_2));
            unreachable(s578, s579, 634);
            break;
        }
        case 3: {
            Type_Array* t = (&((t_outer)->_3));
            return (t)->array_type;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((t_outer)->_4));
            return (t)->array_type;
            break;
        }
        case 5: {
            Type_Choice* t = (&((t_outer)->_5));
            unreachable(s580, s581, 637);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((t_outer)->_6));
            unreachable(s582, s583, 638);
            break;
        }
        case 7: {
            Type_Custom* t = (&((t_outer)->_7));
            unreachable(s584, s585, 639);
            break;
        }
        case 8: {
            Type_Unknown* t = (&((t_outer)->_8));
            unreachable(s586, s587, 640);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 631);
            break;
        }
        }
    }
Type* underlying_substitution_type(Type* param_type, Type* arg_type)
    {
        switch(((Type*)(param_type))->_tag) {
        case 1: {
            Type_Pointer* t = (&((param_type)->_1));
            return underlying_substitution_type((t)->inner, unwrap_one(arg_type));
            break;
        }
        case 0: {
            Type_Builtin* t = (&((param_type)->_0));
            return deep_copy_type(arg_type);
            break;
        }
        case 2: {
            Type_Proc* t = (&((param_type)->_2));
            todo(s588, s589, 650);
            break;
        }
        case 3: {
            Type_Array* t = (&((param_type)->_3));
            return underlying_substitution_type((t)->array_type, unwrap_one(arg_type));
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((param_type)->_4));
            return underlying_substitution_type((t)->array_type, unwrap_one(arg_type));
            break;
        }
        case 5: {
            Type_Choice* t = (&((param_type)->_5));
            unreachable(s590, s591, 657);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((param_type)->_6));
            unreachable(s592, s593, 658);
            break;
        }
        case 7: {
            Type_Custom* t = (&((param_type)->_7));
            return deep_copy_type(arg_type);
            break;
        }
        case 8: {
            Type_Unknown* t = (&((param_type)->_8));
            unreachable(s594, s595, 660);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 645);
            break;
        }
        }
    }
void substitute_generic_return_type(Type_Proc* new_proc_type, Variable_Decl_Node* orig_args, Token** generic_type_symbols)
    {
        Type* ret_type = (new_proc_type)->return_type;
        if ((ret_type == 0))
        {
            return;        }
        for(int j = 0;
(j < array_size(generic_type_symbols));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 675)))
        {
            Token* sym = (*__lace_dyn_addr(generic_type_symbols, j, "static_analysis.lace", 676));
            string sym_name = (sym)->tok;
            int found_idx = __lace_sub((long)(0), (long)(1), "static_analysis.lace", 678);
            for(int i = 0;
(i < array_size(orig_args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 679)))
            {
                Variable_Decl_Node* arg = (&((*__lace_dyn_addr(orig_args, i, "static_analysis.lace", 680))));
                Type* arg_type = (&((arg)->var_type));
                Concrete_Type* ct = find_underlying_type(arg_type);
                switch(((Concrete_Type*)(ct))->_tag) {
                case 0: {
                    Type_Builtin* c = (&((ct)->_0));
                    break;
                }
                case 1: {
                    Type_Custom* c = (&((ct)->_1));
                    Token* cname = (c)->name;
                    if (strcmp((cname)->tok, sym_name))
                    {
                        (found_idx = i);
                    }
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 683);
                    break;
                }
                }
            }
            if ((found_idx >= 0))
            {
                Concrete_Type* rct = find_underlying_type(ret_type);
                switch(((Concrete_Type*)(rct))->_tag) {
                case 0: {
                    Type_Builtin* rc = (&((rct)->_0));
                    break;
                }
                case 1: {
                    Type_Custom* rc = (&((rct)->_1));
                    Token* rname = (rc)->name;
                    if (strcmp((rname)->tok, sym_name))
                    {
                        Variable_Decl_Node* concrete_arg = (&((new_proc_type)->args[found_idx]));
                        Type* concrete_type = deep_copy_type((&((concrete_arg)->var_type)));
                        replace_underlying_type(ret_type, concrete_type);
                    }
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 695);
                    break;
                }
                }
            }
        }
    }
void unify_generic_type(State* s, Type* param_type, Type* actual_type, Token** symbols, Type* concrete_args, int* found)
    {
        Type* pt = normalize_variadic_type(param_type);
        Type* at = normalize_variadic_type(actual_type);
        if (((pt == 0) || (at == 0)))
        {
            return;        }
        switch(((Type*)(pt))->_tag) {
        case 7: {
            Type_Custom* p = (&((pt)->_7));
            Token* pname = (p)->name;
            bool handled = false;
            for(int j = 0;
(j < array_size(symbols));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 727)))
            {
                Token* sym = (*__lace_dyn_addr(symbols, j, "static_analysis.lace", 728));
                if (strcmp((pname)->tok, (sym)->tok))
                {
                    ((*__lace_dyn_addr(concrete_args, j, "static_analysis.lace", 730)) = at[0]);
                    ((*__lace_dyn_addr(found, j, "static_analysis.lace", 731)) = 1);
                    (handled = true);
                }
            }
            if (!handled)
            {
                Generic_Type_Request* req_p = find_generic_request((s)->ast, pname);
                if ((req_p != 0))
                {
                    switch(((Type*)(at))->_tag) {
                    case 7: {
                        Type_Custom* a = (&((at)->_7));
                        Generic_Type_Request* req_a = find_generic_request((s)->ast, (a)->name);
                        if ((req_a != 0))
                        {
                            if (strcmp(((req_p)->base_name)->tok, ((req_a)->base_name)->tok))
                            {
                                if ((array_size((req_p)->args) == array_size((req_a)->args)))
                                {
                                    for(int k = 0;
(k < array_size((req_p)->args));(k = __lace_add((long)(k), (long)(1), "static_analysis.lace", 744)))
                                    {
                                        Type* p_arg = (&((req_p)->args[k]));
                                        Type* a_arg = (&((req_a)->args[k]));
                                        unify_generic_type(s, p_arg, a_arg, symbols, concrete_args, found);
                                    }
                                }
                            }
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* a = (&((at)->_0));
                        break;
                    }
                    case 1: {
                        Type_Pointer* a = (&((at)->_1));
                        break;
                    }
                    case 2: {
                        Type_Proc* a = (&((at)->_2));
                        break;
                    }
                    case 3: {
                        Type_Array* a = (&((at)->_3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* a = (&((at)->_4));
                        break;
                    }
                    case 5: {
                        Type_Choice* a = (&((at)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* a = (&((at)->_6));
                        break;
                    }
                    case 8: {
                        Type_Unknown* a = (&((at)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 738);
                        break;
                    }
                    }
                }
            }
            break;
        }
        case 1: {
            Type_Pointer* p = (&((pt)->_1));
            switch(((Type*)(at))->_tag) {
            case 1: {
                Type_Pointer* a = (&((at)->_1));
                unify_generic_type(s, (p)->inner, (a)->inner, symbols, concrete_args, found);
                break;
            }
            case 0: {
                Type_Builtin* a = (&((at)->_0));
                break;
            }
            case 2: {
                Type_Proc* a = (&((at)->_2));
                break;
            }
            case 3: {
                Type_Array* a = (&((at)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* a = (&((at)->_4));
                break;
            }
            case 5: {
                Type_Choice* a = (&((at)->_5));
                break;
            }
            case 7: {
                Type_Custom* a = (&((at)->_7));
                break;
            }
            case 6: {
                Type_Custom_Decl* a = (&((at)->_6));
                break;
            }
            case 8: {
                Type_Unknown* a = (&((at)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 766);
                break;
            }
            }
            break;
        }
        case 4: {
            Type_Dynamic_Array* p = (&((pt)->_4));
            switch(((Type*)(at))->_tag) {
            case 4: {
                Type_Dynamic_Array* a = (&((at)->_4));
                unify_generic_type(s, (p)->array_type, (a)->array_type, symbols, concrete_args, found);
                break;
            }
            case 0: {
                Type_Builtin* a = (&((at)->_0));
                break;
            }
            case 1: {
                Type_Pointer* a = (&((at)->_1));
                break;
            }
            case 2: {
                Type_Proc* a = (&((at)->_2));
                break;
            }
            case 3: {
                Type_Array* a = (&((at)->_3));
                break;
            }
            case 5: {
                Type_Choice* a = (&((at)->_5));
                break;
            }
            case 7: {
                Type_Custom* a = (&((at)->_7));
                break;
            }
            case 6: {
                Type_Custom_Decl* a = (&((at)->_6));
                break;
            }
            case 8: {
                Type_Unknown* a = (&((at)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 781);
                break;
            }
            }
            break;
        }
        case 3: {
            Type_Array* p = (&((pt)->_3));
            switch(((Type*)(at))->_tag) {
            case 3: {
                Type_Array* a = (&((at)->_3));
                unify_generic_type(s, (p)->array_type, (a)->array_type, symbols, concrete_args, found);
                break;
            }
            case 0: {
                Type_Builtin* a = (&((at)->_0));
                break;
            }
            case 1: {
                Type_Pointer* a = (&((at)->_1));
                break;
            }
            case 2: {
                Type_Proc* a = (&((at)->_2));
                break;
            }
            case 4: {
                Type_Dynamic_Array* a = (&((at)->_4));
                break;
            }
            case 5: {
                Type_Choice* a = (&((at)->_5));
                break;
            }
            case 7: {
                Type_Custom* a = (&((at)->_7));
                break;
            }
            case 6: {
                Type_Custom_Decl* a = (&((at)->_6));
                break;
            }
            case 8: {
                Type_Unknown* a = (&((at)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 796);
                break;
            }
            }
            break;
        }
        case 0: {
            Type_Builtin* p = (&((pt)->_0));
            break;
        }
        case 2: {
            Type_Proc* p = (&((pt)->_2));
            break;
        }
        case 5: {
            Type_Choice* p = (&((pt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* p = (&((pt)->_6));
            break;
        }
        case 8: {
            Type_Unknown* p = (&((pt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 723);
            break;
        }
        }
    }
Token* substitute_generic_ctor_name(State* s, Token* name_tok, Token** symbols, Type* args)
    {
        Generic_Type_Request* req = find_generic_request((s)->ast, name_tok);
        if ((req == 0))
        {
            return name_tok;
        }
        Type_Custom tc = (Type_Custom){name_tok,array_new(Attribute)};
        Type wrapped = (Type){._tag = 7,._7=tc};
        Type* tmp_t = calloc(1, sizeof(Type));
        memcpy(tmp_t, (&(wrapped)), sizeof(Type));
        Type* sub_t = substitute_generic_field_type((s)->ast, tmp_t, symbols, args);
        Token* result = name_tok;
        switch(((Type*)(sub_t))->_tag) {
        case 7: {
            Type_Custom* st = (&((sub_t)->_7));
            (result = (st)->name);
            break;
        }
        case 0: {
            Type_Builtin* st = (&((sub_t)->_0));
            break;
        }
        case 1: {
            Type_Pointer* st = (&((sub_t)->_1));
            break;
        }
        case 2: {
            Type_Proc* st = (&((sub_t)->_2));
            break;
        }
        case 3: {
            Type_Array* st = (&((sub_t)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* st = (&((sub_t)->_4));
            break;
        }
        case 5: {
            Type_Choice* st = (&((sub_t)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* st = (&((sub_t)->_6));
            break;
        }
        case 8: {
            Type_Unknown* st = (&((sub_t)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 834);
            break;
        }
        }
        return result;
    }
Expression* substitute_generic_expr_copy(State* s, Expression* expr, Token** symbols, Type* args)
    {
        switch(((Expression*)(expr))->_tag) {
        case 0: {
            Binary_Node* e = (&((expr)->_0));
            Expression* new_lhs = substitute_generic_expr_copy(s, (e)->lhs, symbols, args);
            Expression* new_rhs = substitute_generic_expr_copy(s, (e)->rhs, symbols, args);
            Binary_Node nb = (Binary_Node){(e)->op,new_lhs,new_rhs,(e)->needs_ptr_deref,(e)->token,(e)->arith_kind,(e)->arith_bits,(e)->deref_checked,(e)->deref_pointee,(e)->deref_raw,(e)->ptr_cmp,(e)->ptr_arith,(e)->ptr_nil};
            Expression ne = (Expression){._tag = 0,._0=nb};
            return allocate_expression((&(ne)));
            break;
        }
        case 1: {
            Number_Node* e = (&((expr)->_1));
            Number_Node nn = (Number_Node){(e)->val};
            Expression ne = (Expression){._tag = 1,._1=nn};
            return allocate_expression((&(ne)));
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr)->_2));
            Variable_Node nv = (Variable_Node){(e)->symbol,(e)->skip_check};
            Expression ne = (Expression){._tag = 2,._2=nv};
            return allocate_expression((&(ne)));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr)->_3));
            Expression* new_args = array_new(Expression);
            for(int i = 0;
(i < array_size((e)->args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 874)))
            {
                Expression* na = substitute_generic_expr_copy(s, (&((e)->args[i])), symbols, args);
                array_append((new_args), (na[0]));
            }
            Call_Node nc = (Call_Node){(e)->name,new_args,(e)->new_name,(e)->variadic_choice_name,(e)->variadic_fixed_count,(e)->variadic_tags,(e)->arg_conv};
            Expression ne = (Expression){._tag = 3,._3=nc};
            return allocate_expression((&(ne)));
            break;
        }
        case 4: {
            String_Literal* e = (&((expr)->_4));
            String_Literal ns = (String_Literal){(e)->str,(e)->index};
            Expression ne = (Expression){._tag = 4,._4=ns};
            return allocate_expression((&(ne)));
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr)->_5));
            Expression* new_base = 0;
            if (((e)->base != 0))
            {
                (new_base = substitute_generic_expr_copy(s, (e)->base, symbols, args));
            }
            Expression* new_expr = 0;
            if (((e)->expr != 0))
            {
                (new_expr = substitute_generic_expr_copy(s, (e)->expr, symbols, args));
            }
            Type* new_cast = 0;
            if (((e)->cast_to != 0))
            {
                (new_cast = substitute_generic_field_type((s)->ast, (e)->cast_to, symbols, args));
            }
            Unary_Node nu = (Unary_Node){(e)->op,new_base,new_expr,new_cast,(e)->token,(e)->arith_kind,(e)->index_check_kind,(e)->index_bound_expr,(e)->arith_bits,(e)->deref_checked,(e)->deref_pointee,(e)->deref_raw,(e)->ref_raw,(e)->ref_scope_id};
            Expression ne = (Expression){._tag = 5,._5=nu};
            return allocate_expression((&(ne)));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr)->_6));
            Token* new_name = substitute_generic_ctor_name(s, (e)->name, symbols, args);
            Expression* new_exprs = array_new(Expression);
            for(int i = 0;
(i < array_size((e)->exprs));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 907)))
            {
                Expression* na = substitute_generic_expr_copy(s, (&((e)->exprs[i])), symbols, args);
                array_append((new_exprs), (na[0]));
            }
            Struct_Init_Node ns = (Struct_Init_Node){new_name,new_exprs,(e)->is_choice,(e)->tag};
            Expression ne = (Expression){._tag = 6,._6=ns};
            return allocate_expression((&(ne)));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr)->_7));
            Expression* new_elems = array_new(Expression);
            for(int i = 0;
(i < array_size((e)->elements));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 917)))
            {
                Expression* na = substitute_generic_expr_copy(s, (&((e)->elements[i])), symbols, args);
                array_append((new_elems), (na[0]));
            }
            Array_Literal na_arr = (Array_Literal){new_elems,(e)->size};
            Expression ne = (Expression){._tag = 7,._7=na_arr};
            return allocate_expression((&(ne)));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 854);
            break;
        }
        }
        return expr;
    }
If_Node* substitute_generic_if_copy(State* s, If_Node* node, Token** symbols, Type* args)
    {
        Block_Node* new_block = substitute_generic_block_copy(s, (&((node)->block)), symbols, args);
        Expression* new_cond = 0;
        if (((node)->condition != 0))
        {
            (new_cond = substitute_generic_expr_copy(s, (node)->condition, symbols, args));
        }
        If_Node* new_next = 0;
        if (((node)->next != 0))
        {
            (new_next = substitute_generic_if_copy(s, (node)->next, symbols, args));
        }
        If_Node ni = (If_Node){new_block[0],new_cond,new_next,(node)->is_else};
        If_Node* ret = calloc(1, sizeof(If_Node));
        memcpy(ret, (&(ni)), sizeof(If_Node));
        return ret;
    }
For_Node* substitute_generic_for_copy(State* s, For_Node* node, Token** symbols, Type* args)
    {
        Block_Node* new_block = substitute_generic_block_copy(s, (&((node)->block)), symbols, args);
        Statement* new_init = 0;
        if (((node)->init != 0))
        {
            Statement init_val = substitute_generic_statement_copy(s, (node)->init, symbols, args);
            (new_init = calloc(1, sizeof(Statement)));
            memcpy(new_init, (&(init_val)), sizeof(Statement));
        }
        Expression* new_cond = 0;
        if (((node)->condition != 0))
        {
            (new_cond = substitute_generic_expr_copy(s, (node)->condition, symbols, args));
        }
        Expression* new_post = 0;
        if (((node)->post != 0))
        {
            (new_post = substitute_generic_expr_copy(s, (node)->post, symbols, args));
        }
        For_Node nf = (For_Node){new_block[0],(node)->is_classic_for,new_init,new_cond,new_post};
        For_Node* ret = calloc(1, sizeof(For_Node));
        memcpy(ret, (&(nf)), sizeof(For_Node));
        return ret;
    }
Match_Node* substitute_generic_match_copy(State* s, Match_Node* node, Token** symbols, Type* args)
    {
        Field* new_fields = array_new(Field);
        for(int i = 0;
(i < array_size((node)->fields));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 984)))
        {
            array_append((new_fields), ((node)->fields[i]));
        }
        Variable_Decl_Node old_sub = (node)->subject[0];
        Expression* new_rhs = 0;
        if (((old_sub).rhs != 0))
        {
            (new_rhs = substitute_generic_expr_copy(s, (old_sub).rhs, symbols, args));
        }
        Type* sub_type = substitute_generic_field_type((s)->ast, (&((old_sub).var_type)), symbols, args);
        Variable_Decl_Node new_sub_val = (Variable_Decl_Node){(old_sub).symbol,new_rhs,sub_type[0],(old_sub).is_arg,(old_sub).is_match_binding};
        Variable_Decl_Node* new_sub = calloc(1, sizeof(Variable_Decl_Node));
        memcpy(new_sub, (&(new_sub_val)), sizeof(Variable_Decl_Node));
        Block_Node* new_blocks = array_new(Block_Node);
        for(int i = 0;
(i < array_size((node)->blocks));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 997)))
        {
            Block_Node* nb = substitute_generic_block_copy(s, (&((node)->blocks[i])), symbols, args);
            array_append((new_blocks), (nb[0]));
        }
        Match_Node nm = (Match_Node){(node)->match_kind,new_fields,new_sub,new_blocks,(node)->needs_deref,(node)->token};
        Match_Node* ret = calloc(1, sizeof(Match_Node));
        memcpy(ret, (&(nm)), sizeof(Match_Node));
        return ret;
    }
Statement substitute_generic_statement_copy(State* s, Statement* stmt, Token** symbols, Type* args)
    {
        switch(((Statement*)(stmt))->_tag) {
        case 0: {
            Expression_Statement* st = (&((stmt)->_0));
            Expression_Statement* es_ptr = st;
            switch(((Expression_Statement*)(es_ptr))->_tag) {
            case 0: {
                Expression* inner = (&((es_ptr)->_0));
                Expression* new_expr = substitute_generic_expr_copy(s, inner, symbols, args);
                Expression_Statement es_new = (Expression_Statement){._tag = 0,._0=new_expr[0]};
                return (Statement){._tag = 0,._0=es_new};
                break;
            }
            case 1: {
                Expression_Statement_With_Block* inner = (&((es_ptr)->_1));
                switch(((Expression_Statement_With_Block*)(inner))->_tag) {
                case 0: {
                    If_Node* wb = (&((inner)->_0));
                    If_Node* new_if = substitute_generic_if_copy(s, wb, symbols, args);
                    Expression_Statement_With_Block wb_val = (Expression_Statement_With_Block){._tag = 0,._0=new_if[0]};
                    Expression_Statement es_new = (Expression_Statement){._tag = 1,._1=wb_val};
                    return (Statement){._tag = 0,._0=es_new};
                    break;
                }
                case 1: {
                    For_Node* wb = (&((inner)->_1));
                    For_Node* new_for = substitute_generic_for_copy(s, wb, symbols, args);
                    Expression_Statement_With_Block wb_val = (Expression_Statement_With_Block){._tag = 1,._1=new_for[0]};
                    Expression_Statement es_new = (Expression_Statement){._tag = 1,._1=wb_val};
                    return (Statement){._tag = 0,._0=es_new};
                    break;
                }
                case 2: {
                    Match_Node* wb = (&((inner)->_2));
                    Match_Node* new_match = substitute_generic_match_copy(s, wb, symbols, args);
                    Expression_Statement_With_Block wb_val = (Expression_Statement_With_Block){._tag = 2,._2=new_match[0]};
                    Expression_Statement es_new = (Expression_Statement){._tag = 1,._1=wb_val};
                    return (Statement){._tag = 0,._0=es_new};
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 1023);
                    break;
                }
                }
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 1016);
                break;
            }
            }
            break;
        }
        case 1: {
            Decl_Node* st = (&((stmt)->_1));
            Decl_Node* d_choice = st;
            switch(((Decl_Node*)(d_choice))->_tag) {
            case 0: {
                Variable_Decl_Node* d = (&((d_choice)->_0));
                Expression* new_rhs = 0;
                if (((d)->rhs != 0))
                {
                    (new_rhs = substitute_generic_expr_copy(s, (d)->rhs, symbols, args));
                }
                Type* new_type = substitute_generic_field_type((s)->ast, (&((d)->var_type)), symbols, args);
                Variable_Decl_Node nv = (Variable_Decl_Node){(d)->symbol,new_rhs,new_type[0],(d)->is_arg,(d)->is_match_binding};
                Decl_Node nd = (Decl_Node){._tag = 0,._0=nv};
                return (Statement){._tag = 1,._1=nd};
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 1048);
                break;
            }
            }
            break;
        }
        case 2: {
            Return_Node* st = (&((stmt)->_2));
            Expression* new_expr = 0;
            if (((st)->expr != 0))
            {
                (new_expr = substitute_generic_expr_copy(s, (st)->expr, symbols, args));
            }
            Return_Node nr = (Return_Node){new_expr};
            return (Statement){._tag = 2,._2=nr};
            break;
        }
        case 3: {
            Continue_Node* st = (&((stmt)->_3));
            Continue_Node c = (Continue_Node){0};
            return (Statement){._tag = 3,._3=c};
            break;
        }
        case 4: {
            Break_Node* st = (&((stmt)->_4));
            Break_Node b = (Break_Node){0};
            return (Statement){._tag = 4,._4=b};
            break;
        }
        case 5: {
            Reserve_Statement* st = (&((stmt)->_5));
            Reserve_Statement r = (Reserve_Statement){0};
            return (Statement){._tag = 5,._5=r};
            break;
        }
        case 6: {
            Unchecked_Block_Node* st = (&((stmt)->_6));
            Block_Node* new_block = substitute_generic_block_copy(s, (&((st)->block)), symbols, args);
            Unchecked_Block_Node ub = (Unchecked_Block_Node){new_block[0]};
            return (Statement){._tag = 6,._6=ub};
            break;
        }
        case 7: {
            Arena_Block_Node* st = (&((stmt)->_7));
            Block_Node* new_block = substitute_generic_block_copy(s, (&((st)->block)), symbols, args);
            Arena_Block_Node ab = (Arena_Block_Node){(st)->token,(st)->name,new_block[0]};
            return (Statement){._tag = 7,._7=ab};
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1013);
            break;
        }
        }
        return stmt[0];
    }
int scope_remap_find(State* s, int old_id)
    {
        for(int i = 0;
(i < array_size((s)->scope_remap_old));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1096)))
        {
            if (((s)->scope_remap_old[i] == old_id))
            {
                return (s)->scope_remap_new[i];
            }
        }
        return __lace_sub((long)(0), (long)(1), "static_analysis.lace", 1101);
    }
void scope_remap_add(State* s, int old_id, int new_id)
    {
        array_append(((s)->scope_remap_old), (old_id));
        array_append(((s)->scope_remap_new), (new_id));
    }
unsigned int clone_generic_scope(State* s, unsigned int old_scope_id, Token** symbols, Type* args)
    {
        int old_i = old_scope_id;
        int existing = scope_remap_find(s, old_i);
        if ((existing >= 0))
        {
            return existing;
        }
        Ast* ast = (s)->ast;
        Scope old_scope = (ast)->scopes[old_scope_id];
        unsigned int parent_new = (old_scope).parent_scope;
        if ((parent_new != 0))
        {
            int mapped_parent = scope_remap_find(s, parent_new);
            if ((mapped_parent >= 0))
            {
                (parent_new = mapped_parent);
            }
        }
        Variable_Decl_Node* new_map = array_new(Variable_Decl_Node);
        Variable_Decl_Node* old_map = (old_scope).map;
        for(int i = 0;
(i < array_size(old_map));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1131)))
        {
            Variable_Decl_Node vd = (*__lace_dyn_addr(old_map, i, "static_analysis.lace", 1132));
            Expression* new_rhs = 0;
            if (((vd).rhs != 0))
            {
                (new_rhs = substitute_generic_expr_copy(s, (vd).rhs, symbols, args));
            }
            Type* new_type = substitute_generic_field_type(ast, (&((vd).var_type)), symbols, args);
            Variable_Decl_Node nvd = (Variable_Decl_Node){(vd).symbol,new_rhs,new_type[0],(vd).is_arg,(vd).is_match_binding};
            array_append((new_map), (nvd));
        }
        unsigned int new_id = array_size((ast)->scopes);
        Scope new_scope = (Scope){parent_new,new_id,new_map};
        array_append(((ast)->scopes), (new_scope));
        scope_remap_add(s, old_i, new_id);
        return new_id;
    }
Block_Node* substitute_generic_block_copy(State* s, Block_Node* block, Token** symbols, Type* args)
    {
        Block_Node* ret = calloc(1, sizeof(Block_Node));
        ((ret)->scope = clone_generic_scope(s, (block)->scope, symbols, args));
        ((ret)->statements = array_new(Statement));
        for(int i = 0;
(i < array_size((block)->statements));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1157)))
        {
            Statement new_st = substitute_generic_statement_copy(s, (&((block)->statements[i])), symbols, args);
            array_append(((ret)->statements), (new_st));
        }
        ((ret)->defers = array_new(Expression));
        ((ret)->defer_positions = array_new(int));
        for(int i = 0;
(i < array_size((block)->defers));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1163)))
        {
            Expression defer_expr = (block)->defers[i];
            Expression* new_defer = substitute_generic_expr_copy(s, (&(defer_expr)), symbols, args);
            array_append(((ret)->defers), (new_defer[0]));
        }
        for(int i = 0;
(i < array_size((block)->defer_positions));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1168)))
        {
            array_append(((ret)->defer_positions), ((block)->defer_positions[i]));
        }
        return ret;
    }
string* create_new_typed_proc(State* s, Variable_Decl_Node* proc_decl, Type_Proc* proc_type, Call_Node* call)
    {
        Ast* ast = (s)->ast;
        assert((proc_type)->is_generic, s596, s597, 1183);
        Type* proc_decl_type = (&((proc_decl)->var_type));
        Variable_Decl_Node* new_proc_decl = calloc(1, sizeof(Variable_Decl_Node));
        memcpy(new_proc_decl, proc_decl, sizeof(Variable_Decl_Node));
        Type* new_proc_decl_type = (&((new_proc_decl)->var_type));
        Token** generic_type_symbols = array_new(Token*);
        Variable_Decl_Node* orig_args = 0;
        Type_Proc* new_proc_type = 0;
        switch(((Type*)(proc_decl_type))->_tag) {
        case 1: {
            Type_Pointer* pt = (&((proc_decl_type)->_1));
            unreachable(s598, s599, 1193);
            break;
        }
        case 0: {
            Type_Builtin* pt = (&((proc_decl_type)->_0));
            unreachable(s600, s601, 1194);
            break;
        }
        case 2: {
            Type_Proc* pt = (&((proc_decl_type)->_2));
            switch(((Type*)(new_proc_decl_type))->_tag) {
            case 1: {
                Type_Pointer* new_pt = (&((new_proc_decl_type)->_1));
                unreachable(s602, s603, 1197);
                break;
            }
            case 0: {
                Type_Builtin* new_pt = (&((new_proc_decl_type)->_0));
                unreachable(s604, s605, 1198);
                break;
            }
            case 2: {
                Type_Proc* new_pt = (&((new_proc_decl_type)->_2));
                ((new_pt)->is_generic = false);
                (generic_type_symbols = (pt)->generic_type_symbols);
                (orig_args = (pt)->args);
                ((new_pt)->args = array_new(Variable_Decl_Node));
                for(int i = 0;
(i < array_size((pt)->args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1206)))
                {
                    Variable_Decl_Node tmp = deep_copy_var_decl((&((pt)->args[i])));
                    array_append(((new_pt)->args), (tmp));
                }
                if (((pt)->return_type != 0))
                {
                    ((new_pt)->return_type = deep_copy_type((pt)->return_type));
                }
                else
                {
                    ((new_pt)->return_type = 0);
                }
                if (((pt)->block != 0))
                {
                    ((new_pt)->block = deep_copy_block((pt)->block));
                }
                else
                {
                    ((new_pt)->block = 0);
                }
                ((new_pt)->new_name = calloc(1, sizeof(Token)));
                memcpy((new_pt)->new_name, (pt)->name, sizeof(Token));
                ((new_pt)->attributes = (pt)->attributes);
                ((new_pt)->default_vals = (pt)->default_vals);
                ((new_pt)->name = (pt)->name);
                ((new_pt)->is_variadic = (pt)->is_variadic);
                ((new_pt)->variadic_param = (pt)->variadic_param);
                ((new_pt)->variadic_choice_name = (pt)->variadic_choice_name);
                (new_proc_type = new_pt);
                break;
            }
            case 3: {
                Type_Array* new_pt = (&((new_proc_decl_type)->_3));
                unreachable(s606, s607, 1240);
                break;
            }
            case 4: {
                Type_Dynamic_Array* new_pt = (&((new_proc_decl_type)->_4));
                unreachable(s608, s609, 1241);
                break;
            }
            case 5: {
                Type_Choice* new_pt = (&((new_proc_decl_type)->_5));
                unreachable(s610, s611, 1242);
                break;
            }
            case 6: {
                Type_Custom_Decl* new_pt = (&((new_proc_decl_type)->_6));
                unreachable(s612, s613, 1243);
                break;
            }
            case 7: {
                Type_Custom* new_pt = (&((new_proc_decl_type)->_7));
                unreachable(s614, s615, 1244);
                break;
            }
            case 8: {
                Type_Unknown* new_pt = (&((new_proc_decl_type)->_8));
                unreachable(s616, s617, 1245);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 1196);
                break;
            }
            }
            break;
        }
        case 3: {
            Type_Array* pt = (&((proc_decl_type)->_3));
            unreachable(s618, s619, 1248);
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = (&((proc_decl_type)->_4));
            unreachable(s620, s621, 1249);
            break;
        }
        case 5: {
            Type_Choice* pt = (&((proc_decl_type)->_5));
            unreachable(s622, s623, 1250);
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = (&((proc_decl_type)->_6));
            unreachable(s624, s625, 1251);
            break;
        }
        case 7: {
            Type_Custom* pt = (&((proc_decl_type)->_7));
            unreachable(s626, s627, 1252);
            break;
        }
        case 8: {
            Type_Unknown* pt = (&((proc_decl_type)->_8));
            unreachable(s628, s629, 1253);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1192);
            break;
        }
        }
        assert((array_size((new_proc_type)->default_vals) == 0), s630, s631, 1260);
        assert((new_proc_type != 0), s632, s633, 1261);
        ((new_proc_type)->is_generic = false);
        Token* new_name = (new_proc_type)->new_name;
        Type* concrete_args = array_new(Type);
        int* found_args = array_new(int);
        for(int j = 0;
(j < array_size(generic_type_symbols));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 1267)))
        {
            Type* dummy = create_type_builtin(TYPE_I32);
            array_append((concrete_args), (dummy[0]));
            array_append((found_args), (0));
        }
        for(int i = 0;
(i < array_size(orig_args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1272)))
        {
            if ((i < array_size((call)->args)))
            {
                Variable_Decl_Node* param_arg = (&((*__lace_dyn_addr(orig_args, i, "static_analysis.lace", 1274))));
                Expression* actual_expr = (&((call)->args[i]));
                Type* actual_type = match_expression(s, actual_expr);
                unify_generic_type(s, (&((param_arg)->var_type)), actual_type, generic_type_symbols, concrete_args, found_args);
            }
        }
        for(int j = 0;
(j < array_size(found_args));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 1280)))
        {
            if (((*__lace_dyn_addr(found_args, j, "static_analysis.lace", 1281)) == 0))
            {
                compile_error((call)->name, s634, s635, 1282);
            }
        }
        String_Builder name_sb = {0};
        sb_push_str((&(name_sb)), (new_name)->tok);
        for(int j = 0;
(j < array_size(generic_type_symbols));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 1287)))
        {
            Token* sym = (*__lace_dyn_addr(generic_type_symbols, j, "static_analysis.lace", 1288));
            sb_push_str((&(name_sb)), s636);
            sb_push_str((&(name_sb)), (sym)->tok);
            sb_push_str((&(name_sb)), s637);
            string t_str = type_mangle_string((*__lace_dyn_addr(concrete_args, j, "static_analysis.lace", 1292)));
            sb_push_str((&(name_sb)), t_str);
        }
        string derived_name = sb_to_string((&(name_sb)));
        sb_free((&(name_sb)));
        ((new_name)->tok = derived_name);
        for(int i = 0;
(i < array_size((new_proc_type)->args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1298)))
        {
            Variable_Decl_Node* arg_copy = (&((new_proc_type)->args[i]));
            Type* arg_type_ptr = (&((arg_copy)->var_type));
            Type* arg_sub = substitute_generic_field_type(ast, arg_type_ptr, generic_type_symbols, concrete_args);
            ((arg_copy)->var_type = arg_sub[0]);
        }
        if (((new_proc_type)->return_type != 0))
        {
            Type* ret_sub = substitute_generic_field_type(ast, (new_proc_type)->return_type, generic_type_symbols, concrete_args);
            ((new_proc_type)->return_type = ret_sub);
        }
        if (((new_proc_type)->block != 0))
        {
            ((s)->scope_remap_old = array_new(int));
            ((s)->scope_remap_new = array_new(int));
            ((new_proc_type)->block = substitute_generic_block_copy(s, (new_proc_type)->block, generic_type_symbols, concrete_args));
        }
        process_generic_type_requests(s);
        ((new_proc_type)->new_name = new_name);
        ((new_proc_decl)->symbol = new_name);
        string* ret = (&((new_name)->tok));
        Proc_Header_Node new_proc_header = (Proc_Header_Node){(new_proc_decl)->symbol,(new_proc_type)->args,(new_proc_type)->return_type,(new_proc_type)->attributes,false,false,0,0};
        array_append(((ast)->procs), (new_proc_header));
        Block_Node* root_block = (&((ast)->root_block));
        Statement* statements = (root_block)->statements;
        Variable_Decl_Node new_proc_var = new_proc_decl[0];
        Decl_Node decl = (Decl_Node){._tag = 0,._0=new_proc_var};
        Statement new_stmt = (Statement){._tag = 1,._1=decl};
        array_append((statements), (new_stmt));
        return ret;
    }
Concrete_Type* find_underlying_type(Type* big_type)
    {
        switch(((Type*)(big_type))->_tag) {
        case 1: {
            Type_Pointer* t = (&((big_type)->_1));
            Concrete_Type* ret = find_underlying_type((t)->inner);
            return ret;
            break;
        }
        case 0: {
            Type_Builtin* t = (&((big_type)->_0));
            Concrete_Type* ret = calloc(1, sizeof(Concrete_Type));
            Type_Builtin val = t[0];
            Concrete_Type ret_tmp = (Concrete_Type){._tag = 0,._0=val};
            memcpy(ret, (&(ret_tmp)), sizeof(Concrete_Type));
            return ret;
            break;
        }
        case 2: {
            Type_Proc* t = (&((big_type)->_2));
            break;
        }
        case 3: {
            Type_Array* t = (&((big_type)->_3));
            Concrete_Type* ret = find_underlying_type((t)->array_type);
            return ret;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((big_type)->_4));
            Concrete_Type* ret = find_underlying_type((t)->array_type);
            return ret;
            break;
        }
        case 5: {
            Type_Choice* t = (&((big_type)->_5));
            unreachable(s638, s639, 1357);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((big_type)->_6));
            unreachable(s640, s641, 1358);
            break;
        }
        case 7: {
            Type_Custom* t = (&((big_type)->_7));
            Concrete_Type* ret = calloc(1, sizeof(Concrete_Type));
            Type_Custom val = t[0];
            Concrete_Type ret_tmp = (Concrete_Type){._tag = 1,._1=val};
            memcpy(ret, (&(ret_tmp)), sizeof(Concrete_Type));
            return ret;
            break;
        }
        case 8: {
            Type_Unknown* t = (&((big_type)->_8));
            unreachable(s642, s643, 1366);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1336);
            break;
        }
        }
    }
void replace_underlying_type(Type* t1, Type* t2)
    {
        bool both_dyn_array = false;
        Type* t2_dyn_arry_inner = 0;
        switch(((Type*)(t2))->_tag) {
        case 1: {
            Type_Pointer* t = (&((t2)->_1));
            break;
        }
        case 0: {
            Type_Builtin* t = (&((t2)->_0));
            break;
        }
        case 2: {
            Type_Proc* t = (&((t2)->_2));
            break;
        }
        case 3: {
            Type_Array* t = (&((t2)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((t2)->_4));
            (both_dyn_array = true);
            (t2_dyn_arry_inner = (t)->array_type);
            break;
        }
        case 5: {
            Type_Choice* t = (&((t2)->_5));
            unreachable(s644, s645, 1384);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((t2)->_6));
            unreachable(s646, s647, 1385);
            break;
        }
        case 7: {
            Type_Custom* t = (&((t2)->_7));
            break;
        }
        case 8: {
            Type_Unknown* t = (&((t2)->_8));
            assert((t)->resolved, s648, s649, 1388);
            (t2 = (t)->type_);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1375);
            break;
        }
        }
        switch(((Type*)(t1))->_tag) {
        case 1: {
            Type_Pointer* t = (&((t1)->_1));
            replace_underlying_type((t)->inner, t2);
            break;
        }
        case 0: {
            Type_Builtin* t = (&((t1)->_0));
            memcpy(t1, t2, sizeof(Type));
            break;
        }
        case 2: {
            Type_Proc* t = (&((t1)->_2));
            break;
        }
        case 3: {
            Type_Array* t = (&((t1)->_3));
            replace_underlying_type((t)->array_type, t2);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((t1)->_4));
            if (both_dyn_array)
            {
                replace_underlying_type((t)->array_type, t2_dyn_arry_inner);
            }
            else
            {
                replace_underlying_type((t)->array_type, t2);
            }
            break;
        }
        case 5: {
            Type_Choice* t = (&((t1)->_5));
            unreachable(s650, s651, 1412);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((t1)->_6));
            unreachable(s652, s653, 1413);
            break;
        }
        case 7: {
            Type_Custom* t = (&((t1)->_7));
            memcpy(t1, t2, sizeof(Type));
            break;
        }
        case 8: {
            Type_Unknown* t = (&((t1)->_8));
            unreachable(s654, s655, 1418);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1393);
            break;
        }
        }
    }
bool handle_generic_procs(State* s, Variable_Decl_Node* proc_decl, Call_Node* call)
    {
        Type* proc_type = (&((proc_decl)->var_type));
        Ast* ast = (s)->ast;
        Scope* scopes = (ast)->scopes;
        Proc_Header_Node* procs = (ast)->procs;
        switch(((Type*)(proc_type))->_tag) {
        case 1: {
            Type_Pointer* pt = (&((proc_type)->_1));
            unreachable(s656, s657, 1431);
            break;
        }
        case 0: {
            Type_Builtin* pt = (&((proc_type)->_0));
            unreachable(s658, s659, 1432);
            break;
        }
        case 2: {
            Type_Proc* pt = (&((proc_type)->_2));
            if ((pt)->is_generic)
            {
                string* new_name = create_new_typed_proc(s, proc_decl, pt, call);
                ((call)->new_name = new_name);
            }
            return (pt)->is_generic;
            break;
        }
        case 3: {
            Type_Array* pt = (&((proc_type)->_3));
            unreachable(s660, s661, 1443);
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = (&((proc_type)->_4));
            unreachable(s662, s663, 1444);
            break;
        }
        case 5: {
            Type_Choice* pt = (&((proc_type)->_5));
            unreachable(s664, s665, 1445);
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = (&((proc_type)->_6));
            unreachable(s666, s667, 1446);
            break;
        }
        case 7: {
            Type_Custom* pt = (&((proc_type)->_7));
            unreachable(s668, s669, 1447);
            break;
        }
        case 8: {
            Type_Unknown* pt = (&((proc_type)->_8));
            unreachable(s670, s671, 1448);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1430);
            break;
        }
        }
        unreachable(s672, s673, 1450);
    }
Type* lookup_field_type(State* s, Type* base, Token* field_name)
    {
        if ((base == 0))
        {
            return 0;
        }
        switch(((Type*)(base))->_tag) {
        case 7: {
            Type_Custom* t = (&((base)->_7));
            Type* def = lookup_type(s, (t)->name);
            if ((def != 0))
            {
                switch(((Type*)(def))->_tag) {
                case 6: {
                    Type_Custom_Decl* d = (&((def)->_6));
                    Field* fields = (d)->fields;
                    for(int i = 0;
(i < array_size(fields));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1467)))
                    {
                        Field* f = (&((*__lace_dyn_addr(fields, i, "static_analysis.lace", 1468))));
                        Token* fn = (f)->name;
                        if (strcmp((fn)->tok, (field_name)->tok))
                        {
                            return (&((f)->type_name));
                        }
                    }
                    return 0;
                    break;
                }
                case 5: {
                    Type_Choice* d = (&((def)->_5));
                    Token* fname = field_name;
                    if (strcmp((fname)->tok, s674))
                    {
                        return create_type_builtin(TYPE_I32);
                    }
                    string tok_s = (fname)->tok;
                    if ((((tok_s).length >= 2) && ((tok_s).ptr[0] == 95)))
                    {
                        int idx = 0;
                        bool valid = true;
                        for(int k = 1;
(k < (tok_s).length);(k = __lace_add((long)(k), (long)(1), "static_analysis.lace", 1485)))
                        {
                            unsigned char c = (tok_s).ptr[k];
                            if (((c < 48) || (c > 57)))
                            {
                                (valid = false);
                            }
                            else
                            {
                                int dval = __lace_sub((int)((int)(__lace_cast_us(c, 2147483647LL, "static_analysis.lace", 1490))), (int)(48), "static_analysis.lace", 1490);
                                (idx = __lace_add((int)(__lace_mul((int)(idx), (int)(10), "static_analysis.lace", 1491)), (int)(dval), "static_analysis.lace", 1491));
                            }
                        }
                        if ((valid && ((idx >= 0) && (idx < array_size((d)->fields)))))
                        {
                            Field* fields = (d)->fields;
                            Field* f = (&((*__lace_dyn_addr(fields, idx, "static_analysis.lace", 1496))));
                            return (&((f)->type_name));
                        }
                    }
                    return 0;
                    break;
                }
                case 0: {
                    Type_Builtin* d = (&((def)->_0));
                    break;
                }
                case 1: {
                    Type_Pointer* d = (&((def)->_1));
                    break;
                }
                case 2: {
                    Type_Proc* d = (&((def)->_2));
                    break;
                }
                case 3: {
                    Type_Array* d = (&((def)->_3));
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* d = (&((def)->_4));
                    break;
                }
                case 7: {
                    Type_Custom* d = (&((def)->_7));
                    break;
                }
                case 8: {
                    Type_Unknown* d = (&((def)->_8));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 1464);
                    break;
                }
                }
            }
            return 0;
            break;
        }
        case 0: {
            Type_Builtin* t = (&((base)->_0));
            if (((t)->kind == TYPE_STRING))
            {
                Token* fname = field_name;
                if (strcmp((fname)->tok, s675))
                {
                    return create_type_builtin(TYPE_U32);
                }
                if (strcmp((fname)->tok, s676))
                {
                    Type* inner_u8 = create_type_builtin(TYPE_U8);
                    return create_type_raw_pointer(inner_u8);
                }
            }
            return 0;
            break;
        }
        case 1: {
            Type_Pointer* t = (&((base)->_1));
            break;
        }
        case 2: {
            Type_Proc* t = (&((base)->_2));
            break;
        }
        case 3: {
            Type_Array* t = (&((base)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((base)->_4));
            break;
        }
        case 5: {
            Type_Choice* t = (&((base)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((base)->_6));
            break;
        }
        case 8: {
            Type_Unknown* t = (&((base)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1460);
            break;
        }
        }
        return 0;
    }
Type* index_result_type(Type* base)
    {
        if ((base == 0))
        {
            return 0;
        }
        switch(((Type*)(base))->_tag) {
        case 1: {
            Type_Pointer* t = (&((base)->_1));
            return (t)->inner;
            break;
        }
        case 3: {
            Type_Array* t = (&((base)->_3));
            return (t)->array_type;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((base)->_4));
            return (t)->array_type;
            break;
        }
        case 0: {
            Type_Builtin* t = (&((base)->_0));
            break;
        }
        case 2: {
            Type_Proc* t = (&((base)->_2));
            break;
        }
        case 5: {
            Type_Choice* t = (&((base)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((base)->_6));
            break;
        }
        case 7: {
            Type_Custom* t = (&((base)->_7));
            break;
        }
        case 8: {
            Type_Unknown* t = (&((base)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1542);
            break;
        }
        }
        return 0;
    }
Type* analyze_access_selector(State* s, Expression* sel, Type* cur_type)
    {
        switch(((Expression*)(sel))->_tag) {
        case 2: {
            Variable_Node* e = (&((sel)->_2));
            return lookup_field_type(s, cur_type, (e)->symbol);
            break;
        }
        case 5: {
            Unary_Node* e = (&((sel)->_5));
            if (((e)->op == OP_ARRAY_INDEX))
            {
                Type* field_type = analyze_access_selector(s, (e)->base, cur_type);
                match_expression(s, (e)->expr);
                if ((is_pointer_like_type(field_type) && !is_dynamic_array_type(field_type)))
                {
                    require_unchecked(s, (e)->token, s677);
                    switch(((Type*)(field_type))->_tag) {
                    case 1: {
                        Type_Pointer* ft = (&((field_type)->_1));
                        ((e)->index_check_kind = 3);
                        ((e)->deref_pointee = (ft)->inner);
                        ((e)->deref_raw = (ft)->is_raw);
                        break;
                    }
                    case 0: {
                        Type_Builtin* ft = (&((field_type)->_0));
                        break;
                    }
                    case 2: {
                        Type_Proc* ft = (&((field_type)->_2));
                        break;
                    }
                    case 3: {
                        Type_Array* ft = (&((field_type)->_3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* ft = (&((field_type)->_4));
                        break;
                    }
                    case 5: {
                        Type_Choice* ft = (&((field_type)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* ft = (&((field_type)->_6));
                        break;
                    }
                    case 7: {
                        Type_Custom* ft = (&((field_type)->_7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* ft = (&((field_type)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 1570);
                        break;
                    }
                    }
                }
                return index_result_type(field_type);
            }
            match_expression(s, sel);
            return 0;
            break;
        }
        case 0: {
            Binary_Node* e = (&((sel)->_0));
            match_expression(s, sel);
            return 0;
            break;
        }
        case 1: {
            Number_Node* e = (&((sel)->_1));
            return 0;
            break;
        }
        case 3: {
            Call_Node* e = (&((sel)->_3));
            return match_expression(s, sel);
            break;
        }
        case 4: {
            String_Literal* e = (&((sel)->_4));
            return 0;
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((sel)->_6));
            match_expression(s, sel);
            return 0;
            break;
        }
        case 7: {
            Array_Literal* e = (&((sel)->_7));
            match_expression(s, sel);
            return 0;
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1560);
            break;
        }
        }
        return 0;
    }
Type* analyze_access_rhs(State* s, Expression* rhs, Type* cur_type)
    {
        switch(((Expression*)(rhs))->_tag) {
        case 2: {
            Variable_Node* r = (&((rhs)->_2));
            return lookup_field_type(s, cur_type, (r)->symbol);
            break;
        }
        case 5: {
            Unary_Node* r = (&((rhs)->_5));
            if (((r)->op == OP_ARRAY_INDEX))
            {
                return analyze_access_selector(s, rhs, cur_type);
            }
            match_expression(s, rhs);
            return 0;
            break;
        }
        case 0: {
            Binary_Node* r = (&((rhs)->_0));
            if (((r)->op == OP_ACCESS))
            {
                Type* next_type = analyze_access_selector(s, (r)->lhs, cur_type);
                if ((next_type == 0))
                {
                    match_expression(s, (r)->rhs);
                    return 0;
                }
                if (type_is_choice(s, next_type))
                {
                    require_unchecked(s, (r)->token, s678);
                }
                switch(((Type*)(next_type))->_tag) {
                case 1: {
                    Type_Pointer* nt = (&((next_type)->_1));
                    ((r)->needs_ptr_deref = true);
                    ((r)->deref_pointee = (nt)->inner);
                    ((r)->deref_raw = (nt)->is_raw);
                    if ((nt)->is_raw)
                    {
                        require_unchecked(s, (r)->token, s679);
                    }
                    ((r)->deref_checked = ((s)->unchecked_depth == 0));
                    return analyze_access_rhs(s, (r)->rhs, (nt)->inner);
                    break;
                }
                case 0: {
                    Type_Builtin* nt = (&((next_type)->_0));
                    return analyze_access_rhs(s, (r)->rhs, next_type);
                    break;
                }
                case 2: {
                    Type_Proc* nt = (&((next_type)->_2));
                    return analyze_access_rhs(s, (r)->rhs, next_type);
                    break;
                }
                case 3: {
                    Type_Array* nt = (&((next_type)->_3));
                    return analyze_access_rhs(s, (r)->rhs, next_type);
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* nt = (&((next_type)->_4));
                    return analyze_access_rhs(s, (r)->rhs, next_type);
                    break;
                }
                case 5: {
                    Type_Choice* nt = (&((next_type)->_5));
                    return analyze_access_rhs(s, (r)->rhs, next_type);
                    break;
                }
                case 6: {
                    Type_Custom_Decl* nt = (&((next_type)->_6));
                    return analyze_access_rhs(s, (r)->rhs, next_type);
                    break;
                }
                case 7: {
                    Type_Custom* nt = (&((next_type)->_7));
                    return analyze_access_rhs(s, (r)->rhs, next_type);
                    break;
                }
                case 8: {
                    Type_Unknown* nt = (&((next_type)->_8));
                    return analyze_access_rhs(s, (r)->rhs, next_type);
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 1630);
                    break;
                }
                }
            }
            match_expression(s, rhs);
            return 0;
            break;
        }
        case 1: {
            Number_Node* r = (&((rhs)->_1));
            return 0;
            break;
        }
        case 3: {
            Call_Node* r = (&((rhs)->_3));
            return match_expression(s, rhs);
            break;
        }
        case 4: {
            String_Literal* r = (&((rhs)->_4));
            return 0;
            break;
        }
        case 6: {
            Struct_Init_Node* r = (&((rhs)->_6));
            match_expression(s, rhs);
            return 0;
            break;
        }
        case 7: {
            Array_Literal* r = (&((rhs)->_7));
            match_expression(s, rhs);
            return 0;
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1609);
            break;
        }
        }
        return 0;
    }
Variable_Decl_Node* find_proc_decl_by_name(Ast* ast, string proc_name)
    {
        Block_Node* rb = (&((ast)->root_block));
        for(int i = 0;
(i < array_size((rb)->statements));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1665)))
        {
            Statement* stmt = (&((rb)->statements[i]));
            switch(((Statement*)(stmt))->_tag) {
            case 1: {
                Decl_Node* st = (&((stmt)->_1));
                Decl_Node* d_choice = st;
                switch(((Decl_Node*)(d_choice))->_tag) {
                case 0: {
                    Variable_Decl_Node* d = (&((d_choice)->_0));
                    Type* vt = (&((d)->var_type));
                    switch(((Type*)(vt))->_tag) {
                    case 2: {
                        Type_Proc* p = (&((vt)->_2));
                        Token* dsym = (d)->symbol;
                        if (strcmp((dsym)->tok, proc_name))
                        {
                            return d;
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* p = (&((vt)->_0));
                        break;
                    }
                    case 1: {
                        Type_Pointer* p = (&((vt)->_1));
                        break;
                    }
                    case 3: {
                        Type_Array* p = (&((vt)->_3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* p = (&((vt)->_4));
                        break;
                    }
                    case 5: {
                        Type_Choice* p = (&((vt)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* p = (&((vt)->_6));
                        break;
                    }
                    case 7: {
                        Type_Custom* p = (&((vt)->_7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* p = (&((vt)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 1673);
                        break;
                    }
                    }
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 1670);
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = (&((stmt)->_0));
                break;
            }
            case 2: {
                Return_Node* st = (&((stmt)->_2));
                break;
            }
            case 3: {
                Continue_Node* st = (&((stmt)->_3));
                break;
            }
            case 4: {
                Break_Node* st = (&((stmt)->_4));
                break;
            }
            case 5: {
                Reserve_Statement* st = (&((stmt)->_5));
                break;
            }
            case 6: {
                Unchecked_Block_Node* st = (&((stmt)->_6));
                break;
            }
            case 7: {
                Arena_Block_Node* st = (&((stmt)->_7));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 1667);
                break;
            }
            }
        }
        return 0;
    }
int arith_bits_for_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return 0;
        }
        switch(((Type*)(nt))->_tag) {
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            unsigned char kind = (tt)->kind;
            if (((kind == TYPE_I8) || (kind == TYPE_U8)))
            {
                return 8;
            }
            if (((kind == TYPE_I16) || (kind == TYPE_U16)))
            {
                return 16;
            }
            if (((kind == TYPE_I32) || (kind == TYPE_U32)))
            {
                return 32;
            }
            if (((kind == TYPE_I64) || (kind == TYPE_U64)))
            {
                return 64;
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1709);
            break;
        }
        }
        return 0;
    }
bool const_int_fits(long value, int kind, int bits)
    {
        if ((kind == 3))
        {
            return ((value == 0) || (value == 1));
        }
        if ((kind == 1))
        {
            if ((bits == 8))
            {
                return ((value >= __lace_neg((long)(128), "static_analysis.lace", 1742)) && (value <= 127));
            }
            if ((bits == 16))
            {
                return ((value >= __lace_neg((long)(32768), "static_analysis.lace", 1743)) && (value <= 32767));
            }
            if ((bits == 32))
            {
                return ((value >= __lace_neg((long)(2147483648), "static_analysis.lace", 1744)) && (value <= 2147483647));
            }
            if ((bits == 64))
            {
                return true;
            }
            return false;
        }
        if ((kind == 2))
        {
            if ((value < 0))
            {
                return false;
            }
            if ((bits == 64))
            {
                return true;
            }
            unsigned long u = (unsigned long)(__lace_cast_su(value, 18446744073709551615ULL, "static_analysis.lace", 1755));
            if ((bits == 1))
            {
                return (u <= 1);
            }
            if ((bits == 8))
            {
                return (u <= 255);
            }
            if ((bits == 16))
            {
                return (u <= 65535);
            }
            if ((bits == 32))
            {
                return (u <= 4294967295);
            }
            return false;
        }
        return false;
    }
int cast_value_kind_for_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return 0;
        }
        switch(((Type*)(nt))->_tag) {
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            unsigned char kind = (tt)->kind;
            if (((kind == TYPE_I8) || ((kind == TYPE_I16) || ((kind == TYPE_I32) || (kind == TYPE_I64)))))
            {
                return 1;
            }
            if (((kind == TYPE_U8) || ((kind == TYPE_U16) || ((kind == TYPE_U32) || (kind == TYPE_U64)))))
            {
                return 2;
            }
            if ((kind == TYPE_BOOL))
            {
                return 3;
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1770);
            break;
        }
        }
        return 0;
    }
int cast_value_bits_for_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return 0;
        }
        switch(((Type*)(nt))->_tag) {
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            unsigned char kind = (tt)->kind;
            if (((kind == TYPE_I8) || (kind == TYPE_U8)))
            {
                return 8;
            }
            if (((kind == TYPE_I16) || (kind == TYPE_U16)))
            {
                return 16;
            }
            if (((kind == TYPE_I32) || (kind == TYPE_U32)))
            {
                return 32;
            }
            if (((kind == TYPE_I64) || (kind == TYPE_U64)))
            {
                return 64;
            }
            if ((kind == TYPE_BOOL))
            {
                return 1;
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1800);
            break;
        }
        }
        return 0;
    }
int arith_kind_for_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return 0;
        }
        switch(((Type*)(nt))->_tag) {
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            unsigned char kind = (tt)->kind;
            if (((kind == TYPE_I8) || ((kind == TYPE_I16) || ((kind == TYPE_I32) || (kind == TYPE_I64)))))
            {
                return 1;
            }
            if (((kind == TYPE_U8) || ((kind == TYPE_U16) || ((kind == TYPE_U32) || (kind == TYPE_U64)))))
            {
                return 2;
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1836);
            break;
        }
        }
        return 0;
    }
bool proc_has_attribute(Attribute* attrs, unsigned char kind)
    {
        for(int i = 0;
(i < array_size(attrs));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 1859)))
        {
            Attribute a = (*__lace_dyn_addr(attrs, i, "static_analysis.lace", 1860));
            if (((a).kind == kind))
            {
                return true;
            }
        }
        return false;
    }
void require_unchecked(State* s, Token* tok, string what)
    {
        if (((s)->unchecked_depth > 0))
        {
            return;        }
        if ((tok == 0))
        {
            panic(s680, s681, 1873);
        }
        String_Builder sb = {0};
        sb_push_str((&(sb)), what);
        sb_push_str((&(sb)), s682);
        string msg = sb_to_string((&(sb)));
        sb_free((&(sb)));
        compile_error(tok, msg, s683, 1880);
    }
bool is_dynamic_array_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return false;
        }
        switch(((Type*)(nt))->_tag) {
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            return true;
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1888);
            break;
        }
        }
        return false;
    }
bool is_pointer_like_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return false;
        }
        switch(((Type*)(nt))->_tag) {
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            return true;
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            return true;
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            if (((tt)->kind == TYPE_VOID_PTR))
            {
                return true;
            }
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1907);
            break;
        }
        }
        return false;
    }
bool is_raw_pointer_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return false;
        }
        switch(((Type*)(nt))->_tag) {
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            return (tt)->is_raw;
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1930);
            break;
        }
        }
        return false;
    }
bool is_safe_pointer_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return false;
        }
        switch(((Type*)(nt))->_tag) {
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            return !(tt)->is_raw;
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1949);
            break;
        }
        }
        return false;
    }
bool is_zero_number_expr(Expression* expr)
    {
        if ((expr == 0))
        {
            return false;
        }
        switch(expr[0]._tag) {
        case 1: {
            Number_Node* e = (&((expr[0])._1));
            return ((e)->val == 0);
            break;
        }
        case 0: {
            Binary_Node* e = (&((expr[0])._0));
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr[0])._2));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr[0])._3));
            break;
        }
        case 4: {
            String_Literal* e = (&((expr[0])._4));
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr[0])._5));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr[0])._6));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr[0])._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1967);
            break;
        }
        }
        return false;
    }
Token* find_root_var_token(Expression* expr)
    {
        if ((expr == 0))
        {
            return 0;
        }
        switch(expr[0]._tag) {
        case 2: {
            Variable_Node* e = (&((expr[0])._2));
            return (e)->symbol;
            break;
        }
        case 0: {
            Binary_Node* e = (&((expr[0])._0));
            if (((e)->op == OP_ACCESS))
            {
                return find_root_var_token((e)->lhs);
            }
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr[0])._5));
            if (((e)->op == OP_ARRAY_INDEX))
            {
                return find_root_var_token((e)->base);
            }
            break;
        }
        case 1: {
            Number_Node* e = (&((expr[0])._1));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr[0])._3));
            break;
        }
        case 4: {
            String_Literal* e = (&((expr[0])._4));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr[0])._6));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr[0])._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 1984);
            break;
        }
        }
        return 0;
    }
unsigned int find_var_scope_id(Scope* scopes, unsigned int current_scope, Token* tok)
    {
        if ((tok == 0))
        {
            return 0;
        }
        string name = (tok)->tok;
        unsigned int scope_index = current_scope;
        while(true)
        {
            Scope scope_ = (*__lace_dyn_addr(scopes, scope_index, "static_analysis.lace", 2012));
            for(int i = 0;
(i < array_size((scope_).map));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2013)))
            {
                Variable_Decl_Node* vd = (&((scope_).map[i]));
                Token* sym = (vd)->symbol;
                if (strcmp((sym)->tok, name))
                {
                    return (scope_).id;
                }
            }
            if ((scope_index == 0))
            {
                break;
            }
            (scope_index = (scope_).parent_scope);
        }
        return 0;
    }
bool type_is_choice(State* s, Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return false;
        }
        switch(((Type*)(nt))->_tag) {
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            return true;
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            Type* def = lookup_type(s, (tt)->name);
            if ((def != 0))
            {
                switch(((Type*)(def))->_tag) {
                case 5: {
                    Type_Choice* d = (&((def)->_5));
                    return true;
                    break;
                }
                case 0: {
                    Type_Builtin* d = (&((def)->_0));
                    break;
                }
                case 1: {
                    Type_Pointer* d = (&((def)->_1));
                    break;
                }
                case 2: {
                    Type_Proc* d = (&((def)->_2));
                    break;
                }
                case 3: {
                    Type_Array* d = (&((def)->_3));
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* d = (&((def)->_4));
                    break;
                }
                case 6: {
                    Type_Custom_Decl* d = (&((def)->_6));
                    break;
                }
                case 7: {
                    Type_Custom* d = (&((def)->_7));
                    break;
                }
                case 8: {
                    Type_Unknown* d = (&((def)->_8));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 2038);
                    break;
                }
                }
            }
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2033);
            break;
        }
        }
        return false;
    }
bool expression_is_match_binding(State* s, Expression* expr)
    {
        switch(((Expression*)(expr))->_tag) {
        case 2: {
            Variable_Node* e = (&((expr)->_2));
            Variable_Decl_Node* vd = lookup_name(((s)->ast)->scopes, ((s)->ast)->current_scope, ((e)->symbol)->tok);
            if (((vd != 0) && (vd)->is_match_binding))
            {
                return true;
            }
            break;
        }
        case 0: {
            Binary_Node* e = (&((expr)->_0));
            break;
        }
        case 1: {
            Number_Node* e = (&((expr)->_1));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr)->_3));
            break;
        }
        case 4: {
            String_Literal* e = (&((expr)->_4));
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr)->_5));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr)->_6));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr)->_7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2063);
            break;
        }
        }
        return false;
    }
bool access_rhs_is_generated(Expression* rhs)
    {
        switch(((Expression*)(rhs))->_tag) {
        case 2: {
            Variable_Node* r = (&((rhs)->_2));
            if ((r)->skip_check)
            {
                return true;
            }
            Token* tok = (r)->symbol;
            if (((tok != 0) && ((tok)->x < 0)))
            {
                return true;
            }
            break;
        }
        case 0: {
            Binary_Node* r = (&((rhs)->_0));
            break;
        }
        case 1: {
            Number_Node* r = (&((rhs)->_1));
            break;
        }
        case 3: {
            Call_Node* r = (&((rhs)->_3));
            break;
        }
        case 4: {
            String_Literal* r = (&((rhs)->_4));
            break;
        }
        case 5: {
            Unary_Node* r = (&((rhs)->_5));
            break;
        }
        case 6: {
            Struct_Init_Node* r = (&((rhs)->_6));
            break;
        }
        case 7: {
            Array_Literal* r = (&((rhs)->_7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2082);
            break;
        }
        }
        return false;
    }
Type* match_expression(State* s, Expression* _expr)
    {
        Expression* expr = _expr;
        Ast* ast = (s)->ast;
        switch(((Expression*)(expr))->_tag) {
        case 0: {
            Binary_Node* e = (&((expr)->_0));
            Type* lhs_type = match_expression(s, (e)->lhs);
            if (((e)->op == OP_ACCESS))
            {
                Type* base_type = lhs_type;
                bool generated_access = access_rhs_is_generated((e)->rhs);
                bool binding_deref = expression_is_match_binding(s, (e)->lhs);
                if ((lhs_type != 0))
                {
                    switch(((Type*)(lhs_type))->_tag) {
                    case 1: {
                        Type_Pointer* bt = (&((lhs_type)->_1));
                        ((e)->needs_ptr_deref = true);
                        (base_type = (bt)->inner);
                        ((e)->deref_pointee = (bt)->inner);
                        ((e)->deref_raw = (bt)->is_raw);
                        if ((bt)->is_raw)
                        {
                            require_unchecked(s, (e)->token, s684);
                        }
                        ((e)->deref_checked = (((s)->unchecked_depth == 0) && (!generated_access && !binding_deref)));
                        break;
                    }
                    case 0: {
                        Type_Builtin* bt = (&((lhs_type)->_0));
                        break;
                    }
                    case 2: {
                        Type_Proc* bt = (&((lhs_type)->_2));
                        break;
                    }
                    case 3: {
                        Type_Array* bt = (&((lhs_type)->_3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* bt = (&((lhs_type)->_4));
                        break;
                    }
                    case 5: {
                        Type_Choice* bt = (&((lhs_type)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* bt = (&((lhs_type)->_6));
                        break;
                    }
                    case 7: {
                        Type_Custom* bt = (&((lhs_type)->_7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* bt = (&((lhs_type)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 2121);
                        break;
                    }
                    }
                }
                if ((!generated_access && type_is_choice(s, base_type)))
                {
                    require_unchecked(s, (e)->token, s685);
                }
                return analyze_access_rhs(s, (e)->rhs, base_type);
            }
            Type* rhs_type = match_expression(s, (e)->rhs);
            if ((((e)->op == OP_ASSIGN) && (is_safe_pointer_type(lhs_type) && is_zero_number_expr((e)->rhs))))
            {
                ((e)->ptr_nil = true);
            }
            if ((((e)->op == OP_EQUAL) || ((e)->op == OP_NOT_EQUAL)))
            {
                bool lhs_safe = is_safe_pointer_type(lhs_type);
                bool rhs_safe = is_safe_pointer_type(rhs_type);
                if ((lhs_safe || rhs_safe))
                {
                    if ((lhs_safe && rhs_safe))
                    {
                        ((e)->ptr_cmp = 3);
                    }
                    else
if ((lhs_safe && is_zero_number_expr((e)->rhs)))
                    {
                        ((e)->ptr_cmp = 1);
                    }
                    else
if ((rhs_safe && is_zero_number_expr((e)->lhs)))
                    {
                        ((e)->ptr_cmp = 2);
                    }
                    else
                    {
                        compile_error((e)->token, s686, s687, 2162);
                    }
                }
            }
            if ((((e)->op == OP_EQUAL) || (((e)->op == OP_NOT_EQUAL) || (((e)->op == OP_LT) || (((e)->op == OP_LTE) || (((e)->op == OP_GT) || (((e)->op == OP_GTE) || (((e)->op == OP_LOGICAL_AND) || ((e)->op == OP_LOGICAL_OR)))))))))
            {
                return create_type_builtin(TYPE_BOOL);
            }
            if ((((e)->op == OP_ADD) || (((e)->op == OP_SUB) || (((e)->op == OP_MUL) || (((e)->op == OP_DIV) || (((e)->op == OP_MOD) || (((e)->op == OP_LEFT_SHIFT) || (((e)->op == OP_RIGHT_SHIFT) || (((e)->op == OP_ADD_ASSIGN) || ((e)->op == OP_SUB_ASSIGN))))))))))
            {
                if ((((e)->op == OP_ADD) || (((e)->op == OP_SUB) || (((e)->op == OP_ADD_ASSIGN) || ((e)->op == OP_SUB_ASSIGN)))))
                {
                    if ((is_pointer_like_type(lhs_type) || is_pointer_like_type(rhs_type)))
                    {
                        require_unchecked(s, (e)->token, s688);
                        if ((((e)->op == OP_ADD) || ((e)->op == OP_SUB)))
                        {
                            if (is_safe_pointer_type(lhs_type))
                            {
                                switch(((Type*)(lhs_type))->_tag) {
                                case 1: {
                                    Type_Pointer* lt = (&((lhs_type)->_1));
                                    ((e)->deref_pointee = (lt)->inner);
                                    if (((e)->op == OP_ADD))
                                    {
                                        ((e)->ptr_arith = 1);
                                    }
                                    else
                                    {
                                        if (is_pointer_like_type(rhs_type))
                                        {
                                            ((e)->ptr_arith = 4);
                                        }
                                        else
                                        {
                                            ((e)->ptr_arith = 3);
                                        }
                                    }
                                    break;
                                }
                                case 0: {
                                    Type_Builtin* lt = (&((lhs_type)->_0));
                                    break;
                                }
                                case 2: {
                                    Type_Proc* lt = (&((lhs_type)->_2));
                                    break;
                                }
                                case 3: {
                                    Type_Array* lt = (&((lhs_type)->_3));
                                    break;
                                }
                                case 4: {
                                    Type_Dynamic_Array* lt = (&((lhs_type)->_4));
                                    break;
                                }
                                case 5: {
                                    Type_Choice* lt = (&((lhs_type)->_5));
                                    break;
                                }
                                case 6: {
                                    Type_Custom_Decl* lt = (&((lhs_type)->_6));
                                    break;
                                }
                                case 7: {
                                    Type_Custom* lt = (&((lhs_type)->_7));
                                    break;
                                }
                                case 8: {
                                    Type_Unknown* lt = (&((lhs_type)->_8));
                                    break;
                                }
                                default: {
                                    __lace_panic("invalid choice tag", "static_analysis.lace", 2181);
                                    break;
                                }
                                }
                            }
                            else
if ((is_safe_pointer_type(rhs_type) && ((e)->op == OP_ADD)))
                            {
                                switch(((Type*)(rhs_type))->_tag) {
                                case 1: {
                                    Type_Pointer* rt = (&((rhs_type)->_1));
                                    ((e)->deref_pointee = (rt)->inner);
                                    ((e)->ptr_arith = 2);
                                    break;
                                }
                                case 0: {
                                    Type_Builtin* rt = (&((rhs_type)->_0));
                                    break;
                                }
                                case 2: {
                                    Type_Proc* rt = (&((rhs_type)->_2));
                                    break;
                                }
                                case 3: {
                                    Type_Array* rt = (&((rhs_type)->_3));
                                    break;
                                }
                                case 4: {
                                    Type_Dynamic_Array* rt = (&((rhs_type)->_4));
                                    break;
                                }
                                case 5: {
                                    Type_Choice* rt = (&((rhs_type)->_5));
                                    break;
                                }
                                case 6: {
                                    Type_Custom_Decl* rt = (&((rhs_type)->_6));
                                    break;
                                }
                                case 7: {
                                    Type_Custom* rt = (&((rhs_type)->_7));
                                    break;
                                }
                                case 8: {
                                    Type_Unknown* rt = (&((rhs_type)->_8));
                                    break;
                                }
                                default: {
                                    __lace_panic("invalid choice tag", "static_analysis.lace", 2204);
                                    break;
                                }
                                }
                            }
                        }
                    }
                }
                Type* check_type = lhs_type;
                if ((check_type == 0))
                {
                    (check_type = rhs_type);
                }
                ((e)->arith_kind = arith_kind_for_type(check_type));
                ((e)->arith_bits = arith_bits_for_type(check_type));
            }
            if ((lhs_type != 0))
            {
                return lhs_type;
            }
            return rhs_type;
            break;
        }
        case 1: {
            Number_Node* e = (&((expr)->_1));
            return create_type_builtin(TYPE_I64);
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr)->_2));
            Token* name_tok = (e)->symbol;
            string name = (name_tok)->tok;
            Variable_Decl_Node* var_decl = lookup_name((ast)->scopes, (ast)->current_scope, name);
            if ((var_decl == 0))
            {
                if (strcmp(name, s689))
                {
                    return create_type_builtin(TYPE_BOOL);
                }
                if (strcmp(name, s690))
                {
                    return create_type_builtin(TYPE_BOOL);
                }
                return 0;
            }
            return (&((var_decl)->var_type));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr)->_3));
            Token* name_tok = (e)->name;
            string name = (name_tok)->tok;
            Variable_Decl_Node* var_decl = lookup_name((ast)->scopes, (ast)->current_scope, name);
            Type* builtin = get_builtin_proc_type(name);
            if ((builtin != 0))
            {
                if ((strcmp(name, s691) || strcmp(name, s692)))
                {
                    require_unchecked(s, name_tok, s693);
                }
                if (strcmp(name, s694))
                {
                    if ((array_size((e)->args) != 1))
                    {
                        compile_error(name_tok, s695, s696, 2266);
                    }
                    Type* arg_type = match_expression(s, (&((e)->args[0])));
                    if (!is_safe_pointer_type(arg_type))
                    {
                        compile_error(name_tok, s697, s698, 2270);
                    }
                    return builtin;
                }
                for(int i = 0;
(i < array_size((e)->args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2275)))
                {
                    Expression* expr = (&((e)->args[i]));
                    match_expression(s, expr);
                }
                return builtin;
            }
            if ((var_decl == 0))
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = name}}, 1);
                panic(s699, s700, 2283);
            }
            bool proc_is_variadic = false;
            switch((var_decl)->var_type._tag) {
            case 2: {
                Type_Proc* vt = (&(((var_decl)->var_type)._2));
                (proc_is_variadic = (vt)->is_variadic);
                if (proc_has_attribute((vt)->attributes, ATTRIBUTE_EXTERN))
                {
                    require_unchecked(s, name_tok, s701);
                }
                break;
            }
            case 0: {
                Type_Builtin* vt = (&(((var_decl)->var_type)._0));
                break;
            }
            case 1: {
                Type_Pointer* vt = (&(((var_decl)->var_type)._1));
                break;
            }
            case 3: {
                Type_Array* vt = (&(((var_decl)->var_type)._3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* vt = (&(((var_decl)->var_type)._4));
                break;
            }
            case 5: {
                Type_Choice* vt = (&(((var_decl)->var_type)._5));
                break;
            }
            case 6: {
                Type_Custom_Decl* vt = (&(((var_decl)->var_type)._6));
                break;
            }
            case 7: {
                Type_Custom* vt = (&(((var_decl)->var_type)._7));
                break;
            }
            case 8: {
                Type_Unknown* vt = (&(((var_decl)->var_type)._8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 2286);
                break;
            }
            }
            if (proc_is_variadic)
            {
                return sa_handle_variadic_call(s, e, var_decl, name_tok);
            }
            bool is_generic = handle_generic_procs(s, var_decl, e);
            if (is_generic)
            {
                if (((e)->new_name != 0))
                {
                    string mono_name = (e)->new_name[0];
                    Variable_Decl_Node* mono_decl = find_proc_decl_by_name(ast, mono_name);
                    if ((mono_decl != 0))
                    {
                        (var_decl = mono_decl);
                    }
                }
            }
            Type* ret_type = get_proc_return_type(var_decl);
            Variable_Decl_Node* proc_args = get_proc_args(var_decl);
            int proc_args_len = array_size(proc_args);
            int call_args_len = array_size((e)->args);
            Expression* default_vals = get_proc_default_values(var_decl);
            int default_vals_len = array_size(default_vals);
            int provided_args = __lace_sub((int)(proc_args_len), (int)(call_args_len), "static_analysis.lace", 2324);
            if ((provided_args > 0))
            {
                if ((__lace_add((int)(default_vals_len), (int)(call_args_len), "static_analysis.lace", 2328) < proc_args_len))
                {
                    compile_error(name_tok, s702, s703, 2329);
                }
                else
                {
                    for(int i = 0;
(i < default_vals_len);(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2331)))
                    {
                        array_append(((e)->args), ((*__lace_dyn_addr(default_vals, i, "static_analysis.lace", 2332))));
                    }
                }
            }
            else
if ((provided_args < 0))
            {
                compile_error(name_tok, s704, s705, 2336);
            }
            for(int i = 0;
(i < array_size(default_vals));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2340)))
            {
                Expression* d = (&((*__lace_dyn_addr(default_vals, i, "static_analysis.lace", 2341))));
            }
            ((e)->arg_conv = array_new(int));
            for(int i = 0;
(i < array_size((e)->args));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2346)))
            {
                Expression* expr = (&((e)->args[i]));
                Type* arg_t = match_expression(s, expr);
                int conv = 0;
                if ((i < array_size(proc_args)))
                {
                    Type* param_t = (&(((*__lace_dyn_addr(proc_args, i, "static_analysis.lace", 2351))).var_type));
                    if (is_safe_pointer_type(param_t))
                    {
                        if (((arg_t == 0) && is_zero_number_expr(expr)))
                        {
                            (conv = 2);
                        }
                    }
                    else
if (is_pointer_like_type(param_t))
                    {
                        if (is_safe_pointer_type(arg_t))
                        {
                            (conv = 1);
                        }
                    }
                }
                array_append(((e)->arg_conv), (conv));
            }
            return ret_type;
            break;
        }
        case 4: {
            String_Literal* e = (&((expr)->_4));
            return create_type_builtin(TYPE_STRING);
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr)->_5));
            if (((e)->op == OP_REFERENCE))
            {
                Type* inner_type = match_expression(s, (e)->base);
                if (((s)->unchecked_depth > 0))
                {
                    ((e)->ref_raw = true);
                    return create_type_raw_pointer(inner_type);
                }
                ((e)->ref_raw = false);
                bool generated_ref = ((e)->token == 0);
                Token* root_tok = find_root_var_token((e)->base);
                if (((root_tok == 0) && !generated_ref))
                {
                    compile_error((e)->token, s706, s707, 2381);
                }
                Variable_Decl_Node* root_var = 0;
                if ((root_tok != 0))
                {
                    (root_var = lookup_name((ast)->scopes, (ast)->current_scope, (root_tok)->tok));
                }
                if (((root_var != 0) && !generated_ref))
                {
                    Type* root_type = (&((root_var)->var_type));
                    bool base_is_var = false;
                    if (((e)->base != 0))
                    {
                        switch((e)->base[0]._tag) {
                        case 2: {
                            Variable_Node* bx = (&(((e)->base[0])._2));
                            (base_is_var = true);
                            break;
                        }
                        case 0: {
                            Binary_Node* bx = (&(((e)->base[0])._0));
                            break;
                        }
                        case 1: {
                            Number_Node* bx = (&(((e)->base[0])._1));
                            break;
                        }
                        case 3: {
                            Call_Node* bx = (&(((e)->base[0])._3));
                            break;
                        }
                        case 4: {
                            String_Literal* bx = (&(((e)->base[0])._4));
                            break;
                        }
                        case 5: {
                            Unary_Node* bx = (&(((e)->base[0])._5));
                            break;
                        }
                        case 6: {
                            Struct_Init_Node* bx = (&(((e)->base[0])._6));
                            break;
                        }
                        case 7: {
                            Array_Literal* bx = (&(((e)->base[0])._7));
                            break;
                        }
                        default: {
                            __lace_panic("invalid choice tag", "static_analysis.lace", 2391);
                            break;
                        }
                        }
                    }
                    if ((!base_is_var && (is_raw_pointer_type(root_type) || (is_safe_pointer_type(root_type) || is_dynamic_array_type(root_type)))))
                    {
                        compile_error((e)->token, s708, s709, 2403);
                    }
                }
                if ((root_tok != 0))
                {
                    ((e)->ref_scope_id = find_var_scope_id((ast)->scopes, (ast)->current_scope, root_tok));
                }
                else
                {
                    ((e)->ref_scope_id = 0);
                }
                return create_type_pointer(inner_type);
            }
            else
if (((e)->op == OP_NOT))
            {
                match_expression(s, (e)->base);
                return create_type_builtin(TYPE_BOOL);
            }
            else
if (((e)->op == OP_NEG))
            {
                Type* base_t = match_expression(s, (e)->base);
                ((e)->arith_kind = arith_kind_for_type(base_t));
                ((e)->arith_bits = arith_bits_for_type(base_t));
                return base_t;
            }
            else
if (((e)->op == OP_NEW))
            {
                Type* target_t = (e)->cast_to;
                if ((target_t == 0))
                {
                    compile_error((e)->token, s710, s711, 2423);
                }
                switch(target_t[0]._tag) {
                case 0: {
                    Type_Builtin* tt = (&((target_t[0])._0));
                    break;
                }
                case 1: {
                    Type_Pointer* tt = (&((target_t[0])._1));
                    break;
                }
                case 2: {
                    Type_Proc* tt = (&((target_t[0])._2));
                    compile_error((e)->token, s712, s713, 2429);
                    break;
                }
                case 3: {
                    Type_Array* tt = (&((target_t[0])._3));
                    compile_error((e)->token, s714, s715, 2432);
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* tt = (&((target_t[0])._4));
                    compile_error((e)->token, s716, s717, 2435);
                    break;
                }
                case 5: {
                    Type_Choice* tt = (&((target_t[0])._5));
                    break;
                }
                case 6: {
                    Type_Custom_Decl* tt = (&((target_t[0])._6));
                    break;
                }
                case 7: {
                    Type_Custom* tt = (&((target_t[0])._7));
                    Type* def = lookup_type(s, (tt)->name);
                    if ((def == 0))
                    {
                        unknown_type_name_error((tt)->name);
                    }
                    switch(def[0]._tag) {
                    case 6: {
                        Type_Custom_Decl* d = (&((def[0])._6));
                        if ((d)->is_generic)
                        {
                            compile_error((tt)->name, s718, s719, 2447);
                        }
                        break;
                    }
                    case 5: {
                        Type_Choice* d = (&((def[0])._5));
                        break;
                    }
                    case 0: {
                        Type_Builtin* d = (&((def[0])._0));
                        break;
                    }
                    case 1: {
                        Type_Pointer* d = (&((def[0])._1));
                        break;
                    }
                    case 2: {
                        Type_Proc* d = (&((def[0])._2));
                        break;
                    }
                    case 3: {
                        Type_Array* d = (&((def[0])._3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* d = (&((def[0])._4));
                        break;
                    }
                    case 7: {
                        Type_Custom* d = (&((def[0])._7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* d = (&((def[0])._8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 2444);
                        break;
                    }
                    }
                    break;
                }
                case 8: {
                    Type_Unknown* tt = (&((target_t[0])._8));
                    compile_error((e)->token, s720, s721, 2461);
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 2425);
                    break;
                }
                }
                return create_type_pointer(target_t);
            }
            else
if (((e)->op == OP_CAST))
            {
                Type* src_t = match_expression(s, (e)->base);
                Type* target_t = (e)->cast_to;
                int src_kind = cast_value_kind_for_type(src_t);
                int dst_kind = cast_value_kind_for_type(target_t);
                if (((src_kind != 0) && (dst_kind != 0)))
                {
                    ((e)->arith_kind = src_kind);
                    ((e)->arith_bits = cast_value_bits_for_type(src_t));
                    int dst_bits = cast_value_bits_for_type(target_t);
                    bool const_ok = false;
                    long const_val = 0;
                    if (((e)->base != 0))
                    {
                        switch((e)->base[0]._tag) {
                        case 1: {
                            Number_Node* bc = (&(((e)->base[0])._1));
                            unsigned long nval = (bc)->val;
                            (const_val = (long)(__lace_cast_us(nval, 9223372036854775807LL, "static_analysis.lace", 2480)));
                            (const_ok = true);
                            break;
                        }
                        case 5: {
                            Unary_Node* bc = (&(((e)->base[0])._5));
                            if ((((bc)->op == OP_NEG) && ((bc)->base != 0)))
                            {
                                switch((bc)->base[0]._tag) {
                                case 1: {
                                    Number_Node* nb = (&(((bc)->base[0])._1));
                                    unsigned long nbval = (nb)->val;
                                    long nb_i = (long)(__lace_cast_us(nbval, 9223372036854775807LL, "static_analysis.lace", 2488));
                                    (const_val = __lace_sub((long)(0), (long)(nb_i), "static_analysis.lace", 2489));
                                    (const_ok = true);
                                    break;
                                }
                                case 0: {
                                    Binary_Node* nb = (&(((bc)->base[0])._0));
                                    break;
                                }
                                case 2: {
                                    Variable_Node* nb = (&(((bc)->base[0])._2));
                                    break;
                                }
                                case 3: {
                                    Call_Node* nb = (&(((bc)->base[0])._3));
                                    break;
                                }
                                case 4: {
                                    String_Literal* nb = (&(((bc)->base[0])._4));
                                    break;
                                }
                                case 5: {
                                    Unary_Node* nb = (&(((bc)->base[0])._5));
                                    break;
                                }
                                case 6: {
                                    Struct_Init_Node* nb = (&(((bc)->base[0])._6));
                                    break;
                                }
                                case 7: {
                                    Array_Literal* nb = (&(((bc)->base[0])._7));
                                    break;
                                }
                                default: {
                                    __lace_panic("invalid choice tag", "static_analysis.lace", 2485);
                                    break;
                                }
                                }
                            }
                            break;
                        }
                        case 0: {
                            Binary_Node* bc = (&(((e)->base[0])._0));
                            break;
                        }
                        case 2: {
                            Variable_Node* bc = (&(((e)->base[0])._2));
                            break;
                        }
                        case 3: {
                            Call_Node* bc = (&(((e)->base[0])._3));
                            break;
                        }
                        case 4: {
                            String_Literal* bc = (&(((e)->base[0])._4));
                            break;
                        }
                        case 6: {
                            Struct_Init_Node* bc = (&(((e)->base[0])._6));
                            break;
                        }
                        case 7: {
                            Array_Literal* bc = (&(((e)->base[0])._7));
                            break;
                        }
                        default: {
                            __lace_panic("invalid choice tag", "static_analysis.lace", 2477);
                            break;
                        }
                        }
                    }
                    if ((const_ok && !const_int_fits(const_val, dst_kind, dst_bits)))
                    {
                        compile_error((e)->token, s722, s723, 2511);
                    }
                }
                else
                {
                    if ((is_pointer_like_type(src_t) || (is_pointer_like_type(target_t) || is_safe_pointer_type(target_t))))
                    {
                        require_unchecked(s, (e)->token, s724);
                        bool src_safe = is_safe_pointer_type(src_t);
                        bool dst_safe = is_safe_pointer_type(target_t);
                        if (dst_safe)
                        {
                            if (src_safe)
                            {
                                ((e)->index_check_kind = 2);
                            }
                            else
                            {
                                ((e)->index_check_kind = 1);
                            }
                        }
                        else
if (src_safe)
                        {
                            ((e)->index_check_kind = 3);
                        }
                        else
                        {
                            ((e)->index_check_kind = 4);
                        }
                    }
                    else
                    {
                        require_unchecked(s, (e)->token, s725);
                    }
                    ((e)->arith_kind = 0);
                }
                return target_t;
            }
            else
if (((e)->op == OP_DEREF))
            {
                Type* base_t = match_expression(s, (e)->base);
                ((e)->deref_checked = ((s)->unchecked_depth == 0));
                if ((base_t != 0))
                {
                    switch(((Type*)(base_t))->_tag) {
                    case 1: {
                        Type_Pointer* bt = (&((base_t)->_1));
                        ((e)->deref_pointee = (bt)->inner);
                        ((e)->deref_raw = (bt)->is_raw);
                        if ((bt)->is_raw)
                        {
                            require_unchecked(s, (e)->token, s726);
                        }
                        return (bt)->inner;
                        break;
                    }
                    case 0: {
                        Type_Builtin* bt = (&((base_t)->_0));
                        break;
                    }
                    case 2: {
                        Type_Proc* bt = (&((base_t)->_2));
                        break;
                    }
                    case 3: {
                        Type_Array* bt = (&((base_t)->_3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* bt = (&((base_t)->_4));
                        break;
                    }
                    case 5: {
                        Type_Choice* bt = (&((base_t)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* bt = (&((base_t)->_6));
                        break;
                    }
                    case 7: {
                        Type_Custom* bt = (&((base_t)->_7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* bt = (&((base_t)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 2539);
                        break;
                    }
                    }
                }
                return base_t;
            }
            else
if (((e)->op == OP_ARRAY_INDEX))
            {
                Type* base_type = match_expression(s, (e)->base);
                match_expression(s, (e)->expr);
                if ((base_type != 0))
                {
                    Type* nbt = normalize_variadic_type(base_type);
                    switch(((Type*)(nbt))->_tag) {
                    case 3: {
                        Type_Array* bt = (&((nbt)->_3));
                        ((e)->index_check_kind = 1);
                        ((e)->index_bound_expr = (bt)->size);
                        if ((((e)->expr != 0) && ((bt)->size != 0)))
                        {
                            switch((e)->expr[0]._tag) {
                            case 1: {
                                Number_Node* idx = (&(((e)->expr[0])._1));
                                switch((bt)->size[0]._tag) {
                                case 1: {
                                    Number_Node* bnd = (&(((bt)->size[0])._1));
                                    if (((idx)->val >= (bnd)->val))
                                    {
                                        compile_error((e)->token, s727, s728, 2574);
                                    }
                                    break;
                                }
                                case 0: {
                                    Binary_Node* bnd = (&(((bt)->size[0])._0));
                                    break;
                                }
                                case 2: {
                                    Variable_Node* bnd = (&(((bt)->size[0])._2));
                                    break;
                                }
                                case 3: {
                                    Call_Node* bnd = (&(((bt)->size[0])._3));
                                    break;
                                }
                                case 4: {
                                    String_Literal* bnd = (&(((bt)->size[0])._4));
                                    break;
                                }
                                case 5: {
                                    Unary_Node* bnd = (&(((bt)->size[0])._5));
                                    break;
                                }
                                case 6: {
                                    Struct_Init_Node* bnd = (&(((bt)->size[0])._6));
                                    break;
                                }
                                case 7: {
                                    Array_Literal* bnd = (&(((bt)->size[0])._7));
                                    break;
                                }
                                default: {
                                    __lace_panic("invalid choice tag", "static_analysis.lace", 2571);
                                    break;
                                }
                                }
                                break;
                            }
                            case 5: {
                                Unary_Node* idx = (&(((e)->expr[0])._5));
                                if ((((idx)->op == OP_NEG) && ((idx)->base != 0)))
                                {
                                    switch((idx)->base[0]._tag) {
                                    case 1: {
                                        Number_Node* nb = (&(((idx)->base[0])._1));
                                        if (((nb)->val != 0))
                                        {
                                            compile_error((e)->token, s729, s730, 2591);
                                        }
                                        break;
                                    }
                                    case 0: {
                                        Binary_Node* nb = (&(((idx)->base[0])._0));
                                        break;
                                    }
                                    case 2: {
                                        Variable_Node* nb = (&(((idx)->base[0])._2));
                                        break;
                                    }
                                    case 3: {
                                        Call_Node* nb = (&(((idx)->base[0])._3));
                                        break;
                                    }
                                    case 4: {
                                        String_Literal* nb = (&(((idx)->base[0])._4));
                                        break;
                                    }
                                    case 5: {
                                        Unary_Node* nb = (&(((idx)->base[0])._5));
                                        break;
                                    }
                                    case 6: {
                                        Struct_Init_Node* nb = (&(((idx)->base[0])._6));
                                        break;
                                    }
                                    case 7: {
                                        Array_Literal* nb = (&(((idx)->base[0])._7));
                                        break;
                                    }
                                    default: {
                                        __lace_panic("invalid choice tag", "static_analysis.lace", 2588);
                                        break;
                                    }
                                    }
                                }
                                break;
                            }
                            case 0: {
                                Binary_Node* idx = (&(((e)->expr[0])._0));
                                break;
                            }
                            case 2: {
                                Variable_Node* idx = (&(((e)->expr[0])._2));
                                break;
                            }
                            case 3: {
                                Call_Node* idx = (&(((e)->expr[0])._3));
                                break;
                            }
                            case 4: {
                                String_Literal* idx = (&(((e)->expr[0])._4));
                                break;
                            }
                            case 6: {
                                Struct_Init_Node* idx = (&(((e)->expr[0])._6));
                                break;
                            }
                            case 7: {
                                Array_Literal* idx = (&(((e)->expr[0])._7));
                                break;
                            }
                            default: {
                                __lace_panic("invalid choice tag", "static_analysis.lace", 2569);
                                break;
                            }
                            }
                        }
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* bt = (&((nbt)->_4));
                        ((e)->index_check_kind = 2);
                        break;
                    }
                    case 0: {
                        Type_Builtin* bt = (&((nbt)->_0));
                        break;
                    }
                    case 1: {
                        Type_Pointer* bt = (&((nbt)->_1));
                        require_unchecked(s, (e)->token, s731);
                        ((e)->index_check_kind = 3);
                        ((e)->deref_pointee = (bt)->inner);
                        ((e)->deref_raw = (bt)->is_raw);
                        break;
                    }
                    case 2: {
                        Type_Proc* bt = (&((nbt)->_2));
                        break;
                    }
                    case 5: {
                        Type_Choice* bt = (&((nbt)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* bt = (&((nbt)->_6));
                        break;
                    }
                    case 7: {
                        Type_Custom* bt = (&((nbt)->_7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* bt = (&((nbt)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 2564);
                        break;
                    }
                    }
                }
                return index_result_type(base_type);
            }
            return match_expression(s, (e)->base);
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr)->_6));
            Type* type_def = lookup_type(s, (e)->name);
            if ((type_def == 0))
            {
                unknown_type_name_error((e)->name);
            }
            switch(((Type*)(type_def))->_tag) {
            case 0: {
                Type_Builtin* t = (&((type_def)->_0));
                break;
            }
            case 1: {
                Type_Pointer* t = (&((type_def)->_1));
                break;
            }
            case 2: {
                Type_Proc* t = (&((type_def)->_2));
                break;
            }
            case 3: {
                Type_Array* t = (&((type_def)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((type_def)->_4));
                break;
            }
            case 5: {
                Type_Choice* t = (&((type_def)->_5));
                ((e)->is_choice = true);
                determine_choice_tags(s, e, t);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = (&((type_def)->_6));
                if ((t)->is_generic)
                {
                    compile_error((e)->name, s732, s733, 2652);
                }
                assert((array_size((e)->exprs) <= array_size((t)->fields)), s734, s735, 2663);
                break;
            }
            case 7: {
                Type_Custom* t = (&((type_def)->_7));
                break;
            }
            case 8: {
                Type_Unknown* t = (&((type_def)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 2639);
                break;
            }
            }
            for(int i = 0;
(i < array_size((e)->exprs));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2669)))
            {
                Expression* expr = (&((e)->exprs[i]));
                match_expression(s, expr);
            }
            Type* ret = construct_type_custom((e)->name);
            return ret;
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr)->_7));
            Expression* elements = (e)->elements;
            for(int i = 0;
(i < array_size(elements));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2679)))
            {
                Expression* expr = (&((*__lace_dyn_addr(elements, i, "static_analysis.lace", 2680))));
                match_expression(s, expr);
            }
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2107);
            break;
        }
        }
    }
Type* sa_find_custom_type_def(State* s, Token* name)
    {
        Ast* ast = (s)->ast;
        Type* types = (ast)->types;
        for(int i = 0;
(i < array_size(types));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2692)))
        {
            Type* t_ = (&((*__lace_dyn_addr(types, i, "static_analysis.lace", 2693))));
            switch(((Type*)(t_))->_tag) {
            case 0: {
                Type_Builtin* t = (&((t_)->_0));
                break;
            }
            case 1: {
                Type_Pointer* t = (&((t_)->_1));
                todo(s736, s737, 2697);
                break;
            }
            case 2: {
                Type_Proc* t = (&((t_)->_2));
                todo(s738, s739, 2700);
                break;
            }
            case 3: {
                Type_Array* t = (&((t_)->_3));
                todo(s740, s741, 2703);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((t_)->_4));
                todo(s742, s743, 2706);
                break;
            }
            case 5: {
                Type_Choice* t = (&((t_)->_5));
                todo(s744, s745, 2709);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = (&((t_)->_6));
                panic(s746, s747, 2712);
                break;
            }
            case 7: {
                Type_Custom* t = (&((t_)->_7));
                todo(s748, s749, 2715);
                break;
            }
            case 8: {
                Type_Unknown* t = (&((t_)->_8));
                panic(s750, s751, 2718);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 2694);
                break;
            }
            }
        }
    }
void sa_walk_var_decl(State* s, Variable_Decl_Node* v)
    {
        Type* var_type = (&((v)->var_type));
        bool skip = false;
        switch(((Type*)(var_type))->_tag) {
        case 0: {
            Type_Builtin* t = (&((var_type)->_0));
            break;
        }
        case 1: {
            Type_Pointer* t = (&((var_type)->_1));
            break;
        }
        case 2: {
            Type_Proc* t = (&((var_type)->_2));
            if ((((t)->block != 0) && (!(t)->is_generic && !(t)->is_variadic)))
            {
                int prev_unchecked = (s)->unchecked_depth;
                if (proc_has_attribute((t)->attributes, ATTRIBUTE_UNCHECKED))
                {
                    ((s)->unchecked_depth = __lace_add((int)((s)->unchecked_depth), (int)(1), "static_analysis.lace", 2737));
                }
                sa_walk_block(s, (t)->block);
                ((s)->unchecked_depth = prev_unchecked);
            }
            break;
        }
        case 3: {
            Type_Array* t = (&((var_type)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((var_type)->_4));
            break;
        }
        case 5: {
            Type_Choice* t = (&((var_type)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((var_type)->_6));
            unreachable(s752, s753, 2752);
            break;
        }
        case 7: {
            Type_Custom* t = (&((var_type)->_7));
            Type* type_declaration = lookup_type(s, (t)->name);
            if ((type_declaration == 0))
            {
                unknown_type_name_error((t)->name);
            }
            switch(((Type*)(type_declaration))->_tag) {
            case 6: {
                Type_Custom_Decl* td = (&((type_declaration)->_6));
                if ((td)->is_generic)
                {
                    compile_error((t)->name, s754, s755, 2763);
                }
                break;
            }
            case 0: {
                Type_Builtin* td = (&((type_declaration)->_0));
                break;
            }
            case 1: {
                Type_Pointer* td = (&((type_declaration)->_1));
                break;
            }
            case 2: {
                Type_Proc* td = (&((type_declaration)->_2));
                break;
            }
            case 3: {
                Type_Array* td = (&((type_declaration)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* td = (&((type_declaration)->_4));
                break;
            }
            case 5: {
                Type_Choice* td = (&((type_declaration)->_5));
                break;
            }
            case 7: {
                Type_Custom* td = (&((type_declaration)->_7));
                break;
            }
            case 8: {
                Type_Unknown* td = (&((type_declaration)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 2760);
                break;
            }
            }
            break;
        }
        case 8: {
            Type_Unknown* t = (&((var_type)->_8));
            Type* resolved_type = match_expression(s, (v)->rhs);
            if ((resolved_type == 0))
            {
                compile_error((v)->symbol, s756, s757, 2780);
            }
            ((t)->resolved = true);
            ((t)->type_ = resolved_type);
            (skip = true);
            Ast* ast = (s)->ast;
            Token* name = (v)->symbol;
            string name_str = (name)->tok;
            Variable_Decl_Node* map_var_decl = lookup_name((ast)->scopes, (ast)->current_scope, (name)->tok);
            Type* map_var_decl_var_type = (&((map_var_decl)->var_type));
            if ((map_var_decl != 0))
            {
                switch(((Type*)(map_var_decl_var_type))->_tag) {
                case 8: {
                    Type_Unknown* mt = (&((map_var_decl_var_type)->_8));
                    ((mt)->resolved = true);
                    ((mt)->type_ = resolved_type);
                    break;
                }
                case 0: {
                    Type_Builtin* mt = (&((map_var_decl_var_type)->_0));
                    break;
                }
                case 1: {
                    Type_Pointer* mt = (&((map_var_decl_var_type)->_1));
                    break;
                }
                case 2: {
                    Type_Proc* mt = (&((map_var_decl_var_type)->_2));
                    break;
                }
                case 3: {
                    Type_Array* mt = (&((map_var_decl_var_type)->_3));
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* mt = (&((map_var_decl_var_type)->_4));
                    break;
                }
                case 5: {
                    Type_Choice* mt = (&((map_var_decl_var_type)->_5));
                    break;
                }
                case 6: {
                    Type_Custom_Decl* mt = (&((map_var_decl_var_type)->_6));
                    break;
                }
                case 7: {
                    Type_Custom* mt = (&((map_var_decl_var_type)->_7));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 2795);
                    break;
                }
                }
            }
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2729);
            break;
        }
        }
        if ((((v)->rhs != 0) && !skip))
        {
            match_expression(s, (v)->rhs);
        }
    }
void sa_walk_decl(State* s, Decl_Node* _decl)
    {
        Decl_Node* decl = _decl;
        switch(((Decl_Node*)(decl))->_tag) {
        case 0: {
            Variable_Decl_Node* d = (&((decl)->_0));
            sa_walk_var_decl(s, d);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2820);
            break;
        }
        }
    }
void sa_match_subject_inference(State* s, Variable_Decl_Node* v)
    {
        Type subject_type_container = (v)->var_type;
        switch(subject_type_container._tag) {
        case 0: {
            Type_Builtin* subject_type = (&((subject_type_container)._0));
            panic(s758, s759, 2834);
            break;
        }
        case 1: {
            Type_Pointer* subject_type = (&((subject_type_container)._1));
            panic(s760, s761, 2835);
            break;
        }
        case 2: {
            Type_Proc* subject_type = (&((subject_type_container)._2));
            panic(s762, s763, 2836);
            break;
        }
        case 3: {
            Type_Array* subject_type = (&((subject_type_container)._3));
            panic(s764, s765, 2837);
            break;
        }
        case 4: {
            Type_Dynamic_Array* subject_type = (&((subject_type_container)._4));
            panic(s766, s767, 2838);
            break;
        }
        case 5: {
            Type_Choice* subject_type = (&((subject_type_container)._5));
            panic(s768, s769, 2839);
            break;
        }
        case 6: {
            Type_Custom_Decl* subject_type = (&((subject_type_container)._6));
            panic(s770, s771, 2840);
            break;
        }
        case 7: {
            Type_Custom* subject_type = (&((subject_type_container)._7));
            panic(s772, s773, 2841);
            break;
        }
        case 8: {
            Type_Unknown* subject_type = (&((subject_type_container)._8));
            sa_walk_var_decl(s, v);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2832);
            break;
        }
        }
    }
Scope* get_scope_from_id(Scope* scopes, unsigned int id)
    {
        for(int i = 0;
(i < array_size(scopes));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2849)))
        {
            Scope* scope = (&((*__lace_dyn_addr(scopes, i, "static_analysis.lace", 2850))));
            if (((scope)->id == id))
            {
                return scope;
            }
        }
        return 0;
    }
Type* get_type_unknown_inner(Type* type_unknown)
    {
        switch(((Type*)(type_unknown))->_tag) {
        case 0: {
            Type_Builtin* t = (&((type_unknown)->_0));
            unreachable(s774, s775, 2862);
            break;
        }
        case 1: {
            Type_Pointer* t = (&((type_unknown)->_1));
            unreachable(s776, s777, 2863);
            break;
        }
        case 2: {
            Type_Proc* t = (&((type_unknown)->_2));
            unreachable(s778, s779, 2864);
            break;
        }
        case 3: {
            Type_Array* t = (&((type_unknown)->_3));
            unreachable(s780, s781, 2865);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((type_unknown)->_4));
            unreachable(s782, s783, 2866);
            break;
        }
        case 5: {
            Type_Choice* t = (&((type_unknown)->_5));
            unreachable(s784, s785, 2867);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((type_unknown)->_6));
            unreachable(s786, s787, 2868);
            break;
        }
        case 7: {
            Type_Custom* t = (&((type_unknown)->_7));
            unreachable(s788, s789, 2869);
            break;
        }
        case 8: {
            Type_Unknown* t = (&((type_unknown)->_8));
            assert((t)->resolved, s790, s791, 2871);
            return (t)->type_;
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2860);
            break;
        }
        }
    }
Type_Choice* get_type_choice_inner(Type* type_choice)
    {
        switch(((Type*)(type_choice))->_tag) {
        case 0: {
            Type_Builtin* t = (&((type_choice)->_0));
            panic(s792, s793, 2880);
            break;
        }
        case 1: {
            Type_Pointer* t = (&((type_choice)->_1));
            panic(s794, s795, 2881);
            break;
        }
        case 2: {
            Type_Proc* t = (&((type_choice)->_2));
            panic(s796, s797, 2882);
            break;
        }
        case 3: {
            Type_Array* t = (&((type_choice)->_3));
            panic(s798, s799, 2883);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((type_choice)->_4));
            panic(s800, s801, 2884);
            break;
        }
        case 5: {
            Type_Choice* t = (&((type_choice)->_5));
            return t;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((type_choice)->_6));
            panic(s802, s803, 2889);
            break;
        }
        case 7: {
            Type_Custom* t = (&((type_choice)->_7));
            unreachable(s804, s805, 2891);
            break;
        }
        case 8: {
            Type_Unknown* t = (&((type_choice)->_8));
            unreachable(s806, s807, 2892);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2879);
            break;
        }
        }
    }
Type_Custom* get_custom_type_from_pointer_inner(Type_Pointer* type_pointer)
    {
        Type* t_inner = (type_pointer)->inner;
        switch(((Type*)(t_inner))->_tag) {
        case 0: {
            Type_Builtin* t = (&((t_inner)->_0));
            panic(s808, s809, 2901);
            break;
        }
        case 1: {
            Type_Pointer* t = (&((t_inner)->_1));
            panic(s810, s811, 2902);
            break;
        }
        case 2: {
            Type_Proc* t = (&((t_inner)->_2));
            panic(s812, s813, 2903);
            break;
        }
        case 3: {
            Type_Array* t = (&((t_inner)->_3));
            panic(s814, s815, 2904);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((t_inner)->_4));
            panic(s816, s817, 2905);
            break;
        }
        case 5: {
            Type_Choice* t = (&((t_inner)->_5));
            panic(s818, s819, 2907);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((t_inner)->_6));
            panic(s820, s821, 2910);
            break;
        }
        case 7: {
            Type_Custom* t = (&((t_inner)->_7));
            return t;
            break;
        }
        case 8: {
            Type_Unknown* t = (&((t_inner)->_8));
            unreachable(s822, s823, 2915);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2900);
            break;
        }
        }
    }
Type_Choice* get_choice_type_from_pointer_inner(Type_Pointer* type_pointer)
    {
        Type* t_inner = (type_pointer)->inner;
        switch(((Type*)(t_inner))->_tag) {
        case 0: {
            Type_Builtin* t = (&((t_inner)->_0));
            panic(s824, s825, 2924);
            break;
        }
        case 1: {
            Type_Pointer* t = (&((t_inner)->_1));
            panic(s826, s827, 2925);
            break;
        }
        case 2: {
            Type_Proc* t = (&((t_inner)->_2));
            panic(s828, s829, 2926);
            break;
        }
        case 3: {
            Type_Array* t = (&((t_inner)->_3));
            panic(s830, s831, 2927);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((t_inner)->_4));
            panic(s832, s833, 2928);
            break;
        }
        case 5: {
            Type_Choice* t = (&((t_inner)->_5));
            return t;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((t_inner)->_6));
            panic(s834, s835, 2933);
            break;
        }
        case 7: {
            Type_Custom* t = (&((t_inner)->_7));
            unreachable(s836, s837, 2935);
            break;
        }
        case 8: {
            Type_Unknown* t = (&((t_inner)->_8));
            unreachable(s838, s839, 2936);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 2923);
            break;
        }
        }
    }
bool sa_check_custom_type_exists(Ast* ast, Token* type_name)
    {
        Type* types = (ast)->types;
        for(int i = 0;
(i < array_size(types));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 2943)))
        {
            Type* type_declaration = (&((*__lace_dyn_addr(types, i, "static_analysis.lace", 2944))));
            switch(((Type*)(type_declaration))->_tag) {
            case 0: {
                Type_Builtin* t_inner = (&((type_declaration)->_0));
                panic(s840, s841, 2947);
                break;
            }
            case 1: {
                Type_Pointer* t_inner = (&((type_declaration)->_1));
                panic(s842, s843, 2950);
                break;
            }
            case 2: {
                Type_Proc* t_inner = (&((type_declaration)->_2));
                panic(s844, s845, 2953);
                break;
            }
            case 3: {
                Type_Array* t_inner = (&((type_declaration)->_3));
                panic(s846, s847, 2956);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t_inner = (&((type_declaration)->_4));
                panic(s848, s849, 2959);
                break;
            }
            case 5: {
                Type_Choice* t_inner = (&((type_declaration)->_5));
                string type_name_str = (type_name)->tok;
                Token* t_inner_name = (t_inner)->name;
                string t_inner_name_str = (t_inner_name)->tok;
                if (strcmp(type_name_str, t_inner_name_str))
                {
                    return true;
                }
                break;
            }
            case 6: {
                Type_Custom_Decl* t_inner = (&((type_declaration)->_6));
                string type_name_str = (type_name)->tok;
                Token* t_inner_name = (t_inner)->name;
                string t_inner_name_str = (t_inner_name)->tok;
                if (strcmp(type_name_str, t_inner_name_str))
                {
                    return true;
                }
                break;
            }
            case 7: {
                Type_Custom* t_inner = (&((type_declaration)->_7));
                panic(s850, s851, 2978);
                break;
            }
            case 8: {
                Type_Unknown* t_inner = (&((type_declaration)->_8));
                panic(s852, s853, 2981);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 2945);
                break;
            }
            }
        }
        return false;
    }
void sa_create_match_statement_rhs(Variable_Decl_Node* var_decl, Field* field, Expression* subject_rhs, bool needs_deref, bool by_value)
    {
        Expression lhs_tmp = subject_rhs[0];
        Expression* lhs = calloc(1, sizeof(Expression));
        memcpy(lhs, (&(lhs_tmp)), sizeof(Expression));
        String_Builder sb = {0};
        sb_push((&(sb)), 95);
        sb_push_int((&(sb)), (field)->tag);
        string tag_name = sb_to_string((&(sb)));
        sb_free((&(sb)));
        Token tag_token_tmp = create_token(__lace_sub((long)(0), (long)(1), "static_analysis.lace", 3017), __lace_sub((long)(0), (long)(1), "static_analysis.lace", 3017), tag_name, s854);
        Token* tag_token = calloc(1, sizeof(Token));
        memcpy(tag_token, (&(tag_token_tmp)), sizeof(Token));
        Variable_Node tag = (Variable_Node){tag_token,true};
        Expression rhs_tmp = (Expression){._tag = 2,._2=tag};
        Expression* rhs = calloc(1, sizeof(Expression));
        memcpy(rhs, (&(rhs_tmp)), sizeof(Expression));
        Binary_Node bin = (Binary_Node){OP_ACCESS,lhs,rhs,needs_deref};
        Expression bin_expr_tmp = (Expression){._tag = 0,._0=bin};
        Expression* bin_expr = calloc(1, sizeof(Expression));
        memcpy(bin_expr, (&(bin_expr_tmp)), sizeof(Expression));
        if (by_value)
        {
            ((var_decl)->rhs = bin_expr);
        }
        else
        {
            Unary_Node unary = (Unary_Node){OP_REFERENCE,bin_expr,0};
            Expression* final_expr = calloc(1, sizeof(Expression));
            Expression final_expr_tmp = (Expression){._tag = 5,._5=unary};
            memcpy(final_expr, (&(final_expr_tmp)), sizeof(Expression));
            ((var_decl)->rhs = final_expr);
        }
    }
void sa_add_statement_to_match_blocks(State* s, Ast* ast, Match_Node* m, Type_Choice* choice_type)
    {
        Variable_Decl_Node* subject = (m)->subject;
        for(int i = 0;
(i < array_size((m)->fields));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3045)))
        {
            Field field = (m)->fields[i];
            Block_Node* current_block = (&((m)->blocks[i]));
            unsigned int current_scope_id = (current_block)->scope;
            Type var_type = {._tag = -1};
            bool by_value = false;
            if ((choice_type)->is_variadic)
            {
                (by_value = true);
                Token* field_name_tok = (field).name;
                Type* payload_type = 0;
                for(int j = 0;
(j < array_size((choice_type)->fields));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 3055)))
                {
                    Field* cf = (&((choice_type)->fields[j]));
                    Token* cf_name = (cf)->name;
                    if (strcmp((cf_name)->tok, (field_name_tok)->tok))
                    {
                        (payload_type = (&((cf)->type_name)));
                    }
                }
                if ((payload_type == 0))
                {
                    compile_error((field).name, s855, s856, 3063);
                }
                (var_type = payload_type[0]);
            }
            else
            {
                bool exists = sa_check_custom_type_exists(ast, (field).name);
                if (!exists)
                {
                    compile_error((field).name, s857, s858, 3070);
                }
                Type_Custom var_type_custom = (Type_Custom){(field).name,0};
                Type* inner = calloc(1, sizeof(Type));
                Type inner_tmp = (Type){._tag = 7,._7=var_type_custom};
                memcpy(inner, (&(inner_tmp)), sizeof(Type));
                Type_Pointer var_type_pointer = (Type_Pointer){inner,array_new(Attribute),((s)->unchecked_depth > 0)};
                Type tmp = (Type){._tag = 1,._1=var_type_pointer};
                (var_type = tmp);
            }
            Variable_Decl_Node var_decl = (Variable_Decl_Node){(subject)->symbol,0,var_type,false,true};
            sa_create_match_statement_rhs((&(var_decl)), (&(field)), (subject)->rhs, (m)->needs_deref, by_value);
            Decl_Node decl = (Decl_Node){._tag = 0,._0=var_decl};
            Statement stmt_tmp = (Statement){._tag = 1,._1=decl};
            Statement* stmt = calloc(1, sizeof(Statement));
            memcpy(stmt, (&(stmt_tmp)), sizeof(Statement));
            ((current_block)->statements[0] = stmt[0]);
            Scope* scope = get_scope_from_id((ast)->scopes, current_scope_id);
            array_append(((scope)->map), (var_decl));
        }
    }
void sa_walk_statement(State* s, Statement* statement_)
    {
        Statement* statement = statement_;
        switch(((Statement*)(statement))->_tag) {
        case 0: {
            Expression_Statement* st = (&((statement)->_0));
            Expression_Statement* stmt = st;
            switch(((Expression_Statement*)(stmt))->_tag) {
            case 0: {
                Expression* e = (&((stmt)->_0));
                match_expression(s, e);
                break;
            }
            case 1: {
                Expression_Statement_With_Block* e = (&((stmt)->_1));
                sa_walk_expression_statement_with_block(s, e);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3104);
                break;
            }
            }
            break;
        }
        case 1: {
            Decl_Node* st = (&((statement)->_1));
            sa_walk_decl(s, st);
            break;
        }
        case 2: {
            Return_Node* st = (&((statement)->_2));
            if (((st)->expr != 0))
            {
                match_expression(s, (st)->expr);
            }
            break;
        }
        case 3: {
            Continue_Node* st = (&((statement)->_3));
            break;
        }
        case 4: {
            Break_Node* st = (&((statement)->_4));
            break;
        }
        case 5: {
            Reserve_Statement* st = (&((statement)->_5));
            panic(s859, s860, 3124);
            break;
        }
        case 6: {
            Unchecked_Block_Node* st = (&((statement)->_6));
            unsigned int save_scope_u = ((s)->ast)->current_scope;
            ((s)->unchecked_depth = __lace_add((int)((s)->unchecked_depth), (int)(1), "static_analysis.lace", 3128));
            sa_walk_block(s, (&((st)->block)));
            ((s)->unchecked_depth = __lace_sub((int)((s)->unchecked_depth), (int)(1), "static_analysis.lace", 3130));
            (((s)->ast)->current_scope = save_scope_u);
            break;
        }
        case 7: {
            Arena_Block_Node* st = (&((statement)->_7));
            unsigned int save_scope_u = ((s)->ast)->current_scope;
            sa_walk_block(s, (&((st)->block)));
            (((s)->ast)->current_scope = save_scope_u);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 3101);
            break;
        }
        }
    }
void sa_walk_if_node(State* s, If_Node* if_node)
    {
        Ast* ast = (s)->ast;
        if (((if_node)->condition != 0))
        {
            match_expression(s, (if_node)->condition);
        }
        unsigned int save_scope = (ast)->current_scope;
        sa_walk_block(s, (&((if_node)->block)));
        ((ast)->current_scope = save_scope);
        if (((if_node)->next != 0))
        {
            sa_walk_if_node(s, (if_node)->next);
        }
    }
void sa_walk_expression_statement_with_block(State* s, Expression_Statement_With_Block* es)
    {
        Ast* ast = (s)->ast;
        Scope* scopes = (ast)->scopes;
        switch(((Expression_Statement_With_Block*)(es))->_tag) {
        case 0: {
            If_Node* eswb = (&((es)->_0));
            sa_walk_if_node(s, eswb);
            break;
        }
        case 1: {
            For_Node* eswb = (&((es)->_1));
            Ast* ast = (s)->ast;
            if (((eswb)->init != 0))
            {
                sa_walk_statement(s, (eswb)->init);
            }
            if (((eswb)->condition != 0))
            {
                match_expression(s, (eswb)->condition);
            }
            if (((eswb)->post != 0))
            {
                match_expression(s, (eswb)->post);
            }
            unsigned int save_scope = (ast)->current_scope;
            sa_walk_block(s, (&((eswb)->block)));
            ((ast)->current_scope = save_scope);
            break;
        }
        case 2: {
            Match_Node* eswb = (&((es)->_2));
            Block_Node* local_block = (&((eswb)->blocks[0]));
            Scope* local_block_scope = get_scope_from_id(scopes, (local_block)->scope);
            unsigned int match_node_scope_id = (local_block_scope)->parent_scope;
            Variable_Decl_Node* subject = (eswb)->subject;
            sa_match_subject_inference(s, subject);
            Type* subject_type_def = 0;
            Type* subject_type_container = get_type_unknown_inner((&((subject)->var_type)));
            Type_Choice* choice_type = 0;
            switch(((Type*)(subject_type_container))->_tag) {
            case 0: {
                Type_Builtin* subject_type = (&((subject_type_container)->_0));
                panic(s861, s862, 3203);
                break;
            }
            case 1: {
                Type_Pointer* subject_type = (&((subject_type_container)->_1));
                Type_Custom* t = get_custom_type_from_pointer_inner(subject_type);
                (subject_type_def = lookup_type(s, (t)->name));
                (choice_type = get_type_choice_inner(subject_type_def));
                ((eswb)->needs_deref = true);
                break;
            }
            case 2: {
                Type_Proc* subject_type = (&((subject_type_container)->_2));
                panic(s863, s864, 3210);
                break;
            }
            case 3: {
                Type_Array* subject_type = (&((subject_type_container)->_3));
                panic(s865, s866, 3211);
                break;
            }
            case 4: {
                Type_Dynamic_Array* subject_type = (&((subject_type_container)->_4));
                panic(s867, s868, 3212);
                break;
            }
            case 5: {
                Type_Choice* subject_type = (&((subject_type_container)->_5));
                panic(s869, s870, 3213);
                break;
            }
            case 6: {
                Type_Custom_Decl* subject_type = (&((subject_type_container)->_6));
                panic(s871, s872, 3214);
                break;
            }
            case 7: {
                Type_Custom* subject_type = (&((subject_type_container)->_7));
                (subject_type_def = lookup_type(s, (subject_type)->name));
                (choice_type = get_type_choice_inner(subject_type_def));
                break;
            }
            case 8: {
                Type_Unknown* subject_type = (&((subject_type_container)->_8));
                unreachable(s873, s874, 3220);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3202);
                break;
            }
            }
            assert(((choice_type != 0) && (subject_type_def != 0)), s875, s876, 3225);
            if ((choice_type)->is_variadic)
            {
                for(int i = 0;
(i < array_size((eswb)->fields));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3227)))
                {
                    Field* arm_field = (&((eswb)->fields[i]));
                    Token* arm_name = (arm_field)->name;
                    bool found_arm = false;
                    for(int j = 0;
(j < array_size((choice_type)->fields));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 3231)))
                    {
                        Field* cf = (&((choice_type)->fields[j]));
                        Token* cf_name = (cf)->name;
                        if (strcmp((cf_name)->tok, (arm_name)->tok))
                        {
                            (found_arm = true);
                        }
                    }
                    if (!found_arm)
                    {
                        Type* arm_type = variant_type_from_label(s, arm_name);
                        if ((arm_type == 0))
                        {
                            compile_error(arm_name, s877, s878, 3241);
                        }
                        int new_tag = array_size((choice_type)->fields);
                        Field new_field = (Field){arm_name,arm_type[0],new_tag};
                        array_append(((choice_type)->fields), (new_field));
                    }
                }
            }
            if ((array_size((eswb)->blocks) != array_size((choice_type)->fields)))
            {
                if ((choice_type)->is_variadic)
                {
                    compile_error((eswb)->token, s879, s880, 3251);
                }
                compile_error((eswb)->token, s881, s882, 3253);
            }
            if ((array_size((eswb)->fields) != array_size((choice_type)->fields)))
            {
                compile_error((eswb)->token, s883, s884, 3259);
            }
            for(int i = 0;
(i < array_size((eswb)->fields));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3261)))
            {
                Field* field = (&((eswb)->fields[i]));
                Token* field_name = (field)->name;
                bool found = false;
                for(int j = 0;
(j < array_size((choice_type)->fields));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 3265)))
                {
                    Field* field_j = (&((choice_type)->fields[j]));
                    Token* field_j_name = (field_j)->name;
                    if (strcmp((field_j_name)->tok, (field_name)->tok))
                    {
                        ((field)->tag = (field_j)->tag);
                        (found = true);
                    }
                }
                if (!found)
                {
                    compile_error(field_name, s885, s886, 3275);
                }
            }
            sa_add_statement_to_match_blocks(s, ast, eswb, choice_type);
            for(int i = 0;
(i < array_size((eswb)->blocks));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3283)))
            {
                sa_walk_block(s, (&((eswb)->blocks[i])));
            }
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 3157);
            break;
        }
        }
    }
void sa_check_call_result_is_used(State* s, Expression* expr)
    {
        Ast* ast = (s)->ast;
        switch(((Expression*)(expr))->_tag) {
        case 0: {
            Binary_Node* e = (&((expr)->_0));
            break;
        }
        case 1: {
            Number_Node* e = (&((expr)->_1));
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr)->_2));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr)->_3));
            Token* name_tok = (e)->name;
            string name = (name_tok)->tok;
            bool is_void = false;
            Variable_Decl_Node* var_decl = lookup_name((ast)->scopes, (ast)->current_scope, name);
            Type* builtin = get_builtin_proc_type(name);
            if (((var_decl == 0) && (builtin == 0)))
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = name}}, 1);
                panic(s887, s888, 3304);
            }
            else
if (((var_decl == 0) && (builtin != 0)))
            {
                switch(((Type*)(builtin))->_tag) {
                case 0: {
                    Type_Builtin* b = (&((builtin)->_0));
                    if (((b)->kind == TYPE_VOID))
                    {
                        (is_void = true);
                    }
                    break;
                }
                case 1: {
                    Type_Pointer* b = (&((builtin)->_1));
                    break;
                }
                case 2: {
                    Type_Proc* b = (&((builtin)->_2));
                    break;
                }
                case 3: {
                    Type_Array* b = (&((builtin)->_3));
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* b = (&((builtin)->_4));
                    break;
                }
                case 5: {
                    Type_Choice* b = (&((builtin)->_5));
                    break;
                }
                case 6: {
                    Type_Custom_Decl* b = (&((builtin)->_6));
                    break;
                }
                case 7: {
                    Type_Custom* b = (&((builtin)->_7));
                    break;
                }
                case 8: {
                    Type_Unknown* b = (&((builtin)->_8));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 3306);
                    break;
                }
                }
            }
            else
            {
            }
            Type* ret_type = 0;
            if ((builtin != 0))
            {
                (ret_type = builtin);
            }
            else
            {
                (ret_type = get_proc_return_type(var_decl));
            }
            if (((ret_type != 0) && !is_void))
            {
                string filename = (name_tok)->filename;
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s889}, (__lace_variadic_println){._tag = 0, ._0 = filename}, (__lace_variadic_println){._tag = 0, ._0 = s890}, (__lace_variadic_println){._tag = 2, ._2 = (name_tok)->y}, (__lace_variadic_println){._tag = 0, ._0 = s891}, (__lace_variadic_println){._tag = 2, ._2 = (name_tok)->x}, (__lace_variadic_println){._tag = 0, ._0 = s892}, (__lace_variadic_println){._tag = 0, ._0 = name}, (__lace_variadic_println){._tag = 0, ._0 = s893}}, 9);
            }
            break;
        }
        case 4: {
            String_Literal* e = (&((expr)->_4));
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr)->_5));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr)->_6));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr)->_7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 3292);
            break;
        }
        }
    }
void sa_walk_block(State* s, Block_Node* block)
    {
        bool isRoot = ((block)->scope == 0);
        Ast* ast = (s)->ast;
        ((ast)->current_scope = (block)->scope);
        for(int i = 0;
(i < array_size((block)->statements));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3354)))
        {
            Statement* statement = (&((block)->statements[i]));
            switch(((Statement*)(statement))->_tag) {
            case 0: {
                Expression_Statement* st = (&((statement)->_0));
                Expression_Statement* stmt = st;
                switch(((Expression_Statement*)(stmt))->_tag) {
                case 0: {
                    Expression* es = (&((stmt)->_0));
                    sa_check_call_result_is_used(s, es);
                    match_expression(s, es);
                    break;
                }
                case 1: {
                    Expression_Statement_With_Block* es = (&((stmt)->_1));
                    sa_walk_expression_statement_with_block(s, es);
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 3360);
                    break;
                }
                }
                break;
            }
            case 1: {
                Decl_Node* st = (&((statement)->_1));
                sa_walk_decl(s, st);
                break;
            }
            case 2: {
                Return_Node* st = (&((statement)->_2));
                if (((st)->expr != 0))
                {
                    match_expression(s, (st)->expr);
                }
                break;
            }
            case 3: {
                Continue_Node* st = (&((statement)->_3));
                break;
            }
            case 4: {
                Break_Node* st = (&((statement)->_4));
                break;
            }
            case 5: {
                Reserve_Statement* st = (&((statement)->_5));
                panic(s894, s895, 3382);
                break;
            }
            case 6: {
                Unchecked_Block_Node* st = (&((statement)->_6));
                unsigned int save_scope_u = (ast)->current_scope;
                ((s)->unchecked_depth = __lace_add((int)((s)->unchecked_depth), (int)(1), "static_analysis.lace", 3386));
                sa_walk_block(s, (&((st)->block)));
                ((s)->unchecked_depth = __lace_sub((int)((s)->unchecked_depth), (int)(1), "static_analysis.lace", 3388));
                ((ast)->current_scope = save_scope_u);
                break;
            }
            case 7: {
                Arena_Block_Node* st = (&((statement)->_7));
                unsigned int save_scope_u = (ast)->current_scope;
                sa_walk_block(s, (&((st)->block)));
                ((ast)->current_scope = save_scope_u);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3357);
                break;
            }
            }
        }
        for(int i = 0;
(i < array_size((block)->defers));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3398)))
        {
            Expression* defer_expr = (&((block)->defers[i]));
            match_expression(s, defer_expr);
        }
    }
Type* normalize_variadic_type(Type* t)
    {
        if ((t == 0))
        {
            return 0;
        }
        Type* resolved_ret = 0;
        switch(((Type*)(t))->_tag) {
        case 8: {
            Type_Unknown* tt = (&((t)->_8));
            if ((tt)->resolved)
            {
                (resolved_ret = normalize_variadic_type((tt)->type_));
            }
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((t)->_0));
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)->_1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)->_4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)->_6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)->_7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 3411);
            break;
        }
        }
        if ((resolved_ret != 0))
        {
            return resolved_ret;
        }
        return t;
    }
string variant_label_from_type(Type* t)
    {
        Type* nt = normalize_variadic_type(t);
        if ((nt == 0))
        {
            return s896;
        }
        string label = s897;
        switch(((Type*)(nt))->_tag) {
        case 0: {
            Type_Builtin* tt = (&((nt)->_0));
            unsigned char kind = (tt)->kind;
            if ((kind == TYPE_U8))
            {
                (label = s898);
            }
            else
if ((kind == TYPE_U16))
            {
                (label = s899);
            }
            else
if ((kind == TYPE_U32))
            {
                (label = s900);
            }
            else
if ((kind == TYPE_U64))
            {
                (label = s901);
            }
            else
if ((kind == TYPE_I8))
            {
                (label = s902);
            }
            else
if ((kind == TYPE_I16))
            {
                (label = s903);
            }
            else
if ((kind == TYPE_I32))
            {
                (label = s904);
            }
            else
if ((kind == TYPE_I64))
            {
                (label = s905);
            }
            else
if ((kind == TYPE_BOOL))
            {
                (label = s906);
            }
            else
if ((kind == TYPE_STRING))
            {
                (label = s907);
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                (label = s908);
            }
            break;
        }
        case 7: {
            Type_Custom* tt = (&((nt)->_7));
            Token* name_tok = (tt)->name;
            (label = (name_tok)->tok);
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((nt)->_1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((nt)->_2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((nt)->_3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((nt)->_4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((nt)->_5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((nt)->_6));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((nt)->_8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 3438);
            break;
        }
        }
        return label;
    }
Type* variant_type_from_label(State* s, Token* label)
    {
        string name = (label)->tok;
        if (strcmp(name, s909))
        {
            return create_type_builtin(TYPE_U8);
        }
        else
if (strcmp(name, s910))
        {
            return create_type_builtin(TYPE_U16);
        }
        else
if (strcmp(name, s911))
        {
            return create_type_builtin(TYPE_U32);
        }
        else
if (strcmp(name, s912))
        {
            return create_type_builtin(TYPE_U64);
        }
        else
if (strcmp(name, s913))
        {
            return create_type_builtin(TYPE_I8);
        }
        else
if (strcmp(name, s914))
        {
            return create_type_builtin(TYPE_I16);
        }
        else
if (strcmp(name, s915))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s916))
        {
            return create_type_builtin(TYPE_I64);
        }
        else
if (strcmp(name, s917))
        {
            return create_type_builtin(TYPE_BOOL);
        }
        else
if (strcmp(name, s918))
        {
            return create_type_builtin(TYPE_STRING);
        }
        else
if (strcmp(name, s919))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        Type* decl = lookup_type(s, label);
        if ((decl != 0))
        {
            bool good = false;
            switch(((Type*)(decl))->_tag) {
            case 6: {
                Type_Custom_Decl* d = (&((decl)->_6));
                (good = true);
                break;
            }
            case 5: {
                Type_Choice* d = (&((decl)->_5));
                (good = true);
                break;
            }
            case 0: {
                Type_Builtin* d = (&((decl)->_0));
                break;
            }
            case 1: {
                Type_Pointer* d = (&((decl)->_1));
                break;
            }
            case 2: {
                Type_Proc* d = (&((decl)->_2));
                break;
            }
            case 3: {
                Type_Array* d = (&((decl)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* d = (&((decl)->_4));
                break;
            }
            case 7: {
                Type_Custom* d = (&((decl)->_7));
                break;
            }
            case 8: {
                Type_Unknown* d = (&((decl)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3508);
                break;
            }
            }
            if (good)
            {
                return construct_type_custom(label);
            }
        }
        return 0;
    }
int get_or_add_variadic_variant(State* s, Type_Choice* ct, Type* arg_type, Token* err_tok)
    {
        string label = variant_label_from_type(arg_type);
        if (((label).length == 0))
        {
            compile_error(err_tok, s920, s921, 3529);
            return __lace_sub((long)(0), (long)(1), "static_analysis.lace", 3530);
        }
        for(int i = 0;
(i < array_size((ct)->fields));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3532)))
        {
            Field* f = (&((ct)->fields[i]));
            Token* fname = (f)->name;
            if (strcmp((fname)->tok, label))
            {
                return (f)->tag;
            }
        }
        Token tok_tmp = create_token(__lace_sub((long)(0), (long)(1), "static_analysis.lace", 3539), __lace_sub((long)(0), (long)(1), "static_analysis.lace", 3539), label, s922);
        Token* label_tok = calloc(1, sizeof(Token));
        memcpy(label_tok, (&(tok_tmp)), sizeof(Token));
        int new_tag = array_size((ct)->fields);
        Type* norm_type = normalize_variadic_type(arg_type);
        Field new_field = (Field){label_tok,norm_type[0],new_tag};
        array_append(((ct)->fields), (new_field));
        return new_tag;
    }
Type* sa_handle_variadic_call(State* s, Call_Node* e, Variable_Decl_Node* proc_decl, Token* name_tok)
    {
        Type_Proc* proc_type = 0;
        switch((proc_decl)->var_type._tag) {
        case 2: {
            Type_Proc* pt = (&(((proc_decl)->var_type)._2));
            (proc_type = pt);
            break;
        }
        case 0: {
            Type_Builtin* pt = (&(((proc_decl)->var_type)._0));
            break;
        }
        case 1: {
            Type_Pointer* pt = (&(((proc_decl)->var_type)._1));
            break;
        }
        case 3: {
            Type_Array* pt = (&(((proc_decl)->var_type)._3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = (&(((proc_decl)->var_type)._4));
            break;
        }
        case 5: {
            Type_Choice* pt = (&(((proc_decl)->var_type)._5));
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = (&(((proc_decl)->var_type)._6));
            break;
        }
        case 7: {
            Type_Custom* pt = (&(((proc_decl)->var_type)._7));
            break;
        }
        case 8: {
            Type_Unknown* pt = (&(((proc_decl)->var_type)._8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 3551);
            break;
        }
        }
        if ((proc_type == 0))
        {
            panic(s923, s924, 3563);
        }
        Variable_Decl_Node* proc_args = (proc_type)->args;
        int fixed_count = array_size(proc_args);
        int call_count = array_size((e)->args);
        if ((call_count < fixed_count))
        {
            compile_error(name_tok, s925, s926, 3569);
        }
        Token* choice_tok = (proc_type)->variadic_choice_name;
        Type* choice_def = lookup_type(s, choice_tok);
        if ((choice_def == 0))
        {
            panic(s927, s928, 3574);
        }
        Type_Choice* ct = get_type_choice_inner(choice_def);
        ((e)->variadic_choice_name = choice_tok);
        ((e)->variadic_fixed_count = fixed_count);
        ((e)->variadic_tags = array_new(int));
        for(int i = 0;
(i < fixed_count);(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3580)))
        {
            Expression* fixed_arg = (&((e)->args[i]));
            match_expression(s, fixed_arg);
        }
        for(int i = fixed_count;
(i < call_count);(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3584)))
        {
            Expression* varg = (&((e)->args[i]));
            Type* arg_type = match_expression(s, varg);
            if ((arg_type == 0))
            {
                compile_error(name_tok, s929, s930, 3588);
            }
            int tag = get_or_add_variadic_variant(s, ct, arg_type, name_tok);
            array_append(((e)->variadic_tags), (tag));
        }
        return get_proc_return_type(proc_decl);
    }
void register_variadic_proc_types(State* s)
    {
        Ast* ast = (s)->ast;
        Block_Node* rb = (&((ast)->root_block));
        for(int i = 0;
(i < array_size((rb)->statements));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3599)))
        {
            Statement* stmt = (&((rb)->statements[i]));
            switch(((Statement*)(stmt))->_tag) {
            case 1: {
                Decl_Node* st = (&((stmt)->_1));
                Decl_Node* decl = st;
                switch(((Decl_Node*)(decl))->_tag) {
                case 0: {
                    Variable_Decl_Node* d = (&((decl)->_0));
                    Type* vtype = (&((d)->var_type));
                    switch(((Type*)(vtype))->_tag) {
                    case 2: {
                        Type_Proc* vt = (&((vtype)->_2));
                        if ((vt)->is_variadic)
                        {
                            Token* choice_tok = (vt)->variadic_choice_name;
                            Type* existing = lookup_type(s, choice_tok);
                            if ((existing == 0))
                            {
                                Field* fields = array_new(Field);
                                Attribute* attrs = array_new(Attribute);
                                Type_Choice choice_decl = (Type_Choice){choice_tok,fields,attrs,true};
                                Type choice_wrapped = (Type){._tag = 5,._5=choice_decl};
                                array_append(((ast)->types), (choice_wrapped));
                            }
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* vt = (&((vtype)->_0));
                        break;
                    }
                    case 1: {
                        Type_Pointer* vt = (&((vtype)->_1));
                        break;
                    }
                    case 3: {
                        Type_Array* vt = (&((vtype)->_3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* vt = (&((vtype)->_4));
                        break;
                    }
                    case 5: {
                        Type_Choice* vt = (&((vtype)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* vt = (&((vtype)->_6));
                        break;
                    }
                    case 7: {
                        Type_Custom* vt = (&((vtype)->_7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* vt = (&((vtype)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 3607);
                        break;
                    }
                    }
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 3604);
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = (&((stmt)->_0));
                break;
            }
            case 2: {
                Return_Node* st = (&((stmt)->_2));
                break;
            }
            case 3: {
                Continue_Node* st = (&((stmt)->_3));
                break;
            }
            case 4: {
                Break_Node* st = (&((stmt)->_4));
                break;
            }
            case 5: {
                Reserve_Statement* st = (&((stmt)->_5));
                break;
            }
            case 6: {
                Unchecked_Block_Node* st = (&((stmt)->_6));
                break;
            }
            case 7: {
                Arena_Block_Node* st = (&((stmt)->_7));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3601);
                break;
            }
            }
        }
    }
void walk_variadic_bodies(State* s)
    {
        Ast* ast = (s)->ast;
        Block_Node* rb = (&((ast)->root_block));
        for(int i = 0;
(i < array_size((rb)->statements));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3647)))
        {
            Statement* stmt = (&((rb)->statements[i]));
            switch(((Statement*)(stmt))->_tag) {
            case 1: {
                Decl_Node* st = (&((stmt)->_1));
                Decl_Node* decl = st;
                switch(((Decl_Node*)(decl))->_tag) {
                case 0: {
                    Variable_Decl_Node* d = (&((decl)->_0));
                    Type* vtype = (&((d)->var_type));
                    switch(((Type*)(vtype))->_tag) {
                    case 2: {
                        Type_Proc* vt = (&((vtype)->_2));
                        if (((vt)->is_variadic && ((vt)->block != 0)))
                        {
                            int prev_unchecked_v = (s)->unchecked_depth;
                            if (proc_has_attribute((vt)->attributes, ATTRIBUTE_UNCHECKED))
                            {
                                ((s)->unchecked_depth = __lace_add((int)((s)->unchecked_depth), (int)(1), "static_analysis.lace", 3660));
                            }
                            sa_walk_block(s, (vt)->block);
                            ((s)->unchecked_depth = prev_unchecked_v);
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* vt = (&((vtype)->_0));
                        break;
                    }
                    case 1: {
                        Type_Pointer* vt = (&((vtype)->_1));
                        break;
                    }
                    case 3: {
                        Type_Array* vt = (&((vtype)->_3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* vt = (&((vtype)->_4));
                        break;
                    }
                    case 5: {
                        Type_Choice* vt = (&((vtype)->_5));
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* vt = (&((vtype)->_6));
                        break;
                    }
                    case 7: {
                        Type_Custom* vt = (&((vtype)->_7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* vt = (&((vtype)->_8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "static_analysis.lace", 3655);
                        break;
                    }
                    }
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "static_analysis.lace", 3652);
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = (&((stmt)->_0));
                break;
            }
            case 2: {
                Return_Node* st = (&((stmt)->_2));
                break;
            }
            case 3: {
                Continue_Node* st = (&((stmt)->_3));
                break;
            }
            case 4: {
                Break_Node* st = (&((stmt)->_4));
                break;
            }
            case 5: {
                Reserve_Statement* st = (&((stmt)->_5));
                break;
            }
            case 6: {
                Unchecked_Block_Node* st = (&((stmt)->_6));
                break;
            }
            case 7: {
                Arena_Block_Node* st = (&((stmt)->_7));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3649);
                break;
            }
            }
        }
    }
Generic_Type_Request* find_generic_request(Ast* ast, Token* concrete)
    {
        Generic_Type_Request* reqs = (ast)->generic_requests;
        for(int i = 0;
(i < array_size(reqs));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3693)))
        {
            Generic_Type_Request* r = (&((*__lace_dyn_addr(reqs, i, "static_analysis.lace", 3694))));
            Token* rn = (r)->concrete_name;
            if (strcmp((rn)->tok, (concrete)->tok))
            {
                return r;
            }
        }
        return 0;
    }
Type* substitute_generic_field_type(Ast* ast, Type* t, Token** symbols, Type* args)
    {
        if ((t == 0))
        {
            return 0;
        }
        Type* ret = 0;
        switch(((Type*)(t))->_tag) {
        case 0: {
            Type_Builtin* tt = (&((t)->_0));
            (ret = deep_copy_type(t));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)->_7));
            Token* name_tok = (tt)->name;
            bool is_symbol = false;
            for(int j = 0;
(j < array_size(symbols));(j = __lace_add((long)(j), (long)(1), "static_analysis.lace", 3715)))
            {
                Token* sym = (*__lace_dyn_addr(symbols, j, "static_analysis.lace", 3716));
                if (strcmp((name_tok)->tok, (sym)->tok))
                {
                    (is_symbol = true);
                    Type* arg_t = (&((*__lace_dyn_addr(args, j, "static_analysis.lace", 3719))));
                    (ret = deep_copy_type(arg_t));
                }
            }
            if (!is_symbol)
            {
                Generic_Type_Request* req = find_generic_request(ast, name_tok);
                if ((req != 0))
                {
                    Generic_Type_Request old_req = req[0];
                    Token* base_tok = (old_req).base_name;
                    Type* old_args = (old_req).args;
                    Type* new_args = array_new(Type);
                    for(int k = 0;
(k < array_size(old_args));(k = __lace_add((long)(k), (long)(1), "static_analysis.lace", 3730)))
                    {
                        Type* old_arg_t = (&((*__lace_dyn_addr(old_args, k, "static_analysis.lace", 3731))));
                        Type* new_arg_t = substitute_generic_field_type(ast, old_arg_t, symbols, args);
                        array_append((new_args), (new_arg_t[0]));
                    }
                    Token* new_concrete = make_generic_type_name(base_tok, new_args);
                    if (strcmp((new_concrete)->tok, (name_tok)->tok))
                    {
                        (ret = deep_copy_type(t));
                    }
                    else
                    {
                        Generic_Type_Request new_req = (Generic_Type_Request){base_tok,new_concrete,new_args,false};
                        array_append(((ast)->generic_requests), (new_req));
                        Type_Custom inner = (Type_Custom){new_concrete,array_new(Attribute)};
                        Type wrapped = (Type){._tag = 7,._7=inner};
                        Type* ret_alloc = calloc(1, sizeof(Type));
                        memcpy(ret_alloc, (&(wrapped)), sizeof(Type));
                        (ret = ret_alloc);
                    }
                }
                else
                {
                    (ret = deep_copy_type(t));
                }
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)->_1));
            Type* inner = (tt)->inner;
            Type* new_inner = substitute_generic_field_type(ast, inner, symbols, args);
            Type* copy = deep_copy_type(t);
            switch(((Type*)(copy))->_tag) {
            case 1: {
                Type_Pointer* c = (&((copy)->_1));
                ((c)->inner = new_inner);
                break;
            }
            case 0: {
                Type_Builtin* c = (&((copy)->_0));
                break;
            }
            case 2: {
                Type_Proc* c = (&((copy)->_2));
                break;
            }
            case 3: {
                Type_Array* c = (&((copy)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* c = (&((copy)->_4));
                break;
            }
            case 5: {
                Type_Choice* c = (&((copy)->_5));
                break;
            }
            case 6: {
                Type_Custom_Decl* c = (&((copy)->_6));
                break;
            }
            case 7: {
                Type_Custom* c = (&((copy)->_7));
                break;
            }
            case 8: {
                Type_Unknown* c = (&((copy)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3756);
                break;
            }
            }
            (ret = copy);
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)->_3));
            Type* elem = (tt)->array_type;
            Type* new_elem = substitute_generic_field_type(ast, elem, symbols, args);
            Type* copy_a = deep_copy_type(t);
            switch(((Type*)(copy_a))->_tag) {
            case 3: {
                Type_Array* c = (&((copy_a)->_3));
                ((c)->array_type = new_elem);
                break;
            }
            case 0: {
                Type_Builtin* c = (&((copy_a)->_0));
                break;
            }
            case 1: {
                Type_Pointer* c = (&((copy_a)->_1));
                break;
            }
            case 2: {
                Type_Proc* c = (&((copy_a)->_2));
                break;
            }
            case 4: {
                Type_Dynamic_Array* c = (&((copy_a)->_4));
                break;
            }
            case 5: {
                Type_Choice* c = (&((copy_a)->_5));
                break;
            }
            case 6: {
                Type_Custom_Decl* c = (&((copy_a)->_6));
                break;
            }
            case 7: {
                Type_Custom* c = (&((copy_a)->_7));
                break;
            }
            case 8: {
                Type_Unknown* c = (&((copy_a)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3773);
                break;
            }
            }
            (ret = copy_a);
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)->_4));
            Type* elem_d = (tt)->array_type;
            Type* new_elem_d = substitute_generic_field_type(ast, elem_d, symbols, args);
            Type* copy_d = deep_copy_type(t);
            switch(((Type*)(copy_d))->_tag) {
            case 4: {
                Type_Dynamic_Array* c = (&((copy_d)->_4));
                ((c)->array_type = new_elem_d);
                break;
            }
            case 0: {
                Type_Builtin* c = (&((copy_d)->_0));
                break;
            }
            case 1: {
                Type_Pointer* c = (&((copy_d)->_1));
                break;
            }
            case 2: {
                Type_Proc* c = (&((copy_d)->_2));
                break;
            }
            case 3: {
                Type_Array* c = (&((copy_d)->_3));
                break;
            }
            case 5: {
                Type_Choice* c = (&((copy_d)->_5));
                break;
            }
            case 6: {
                Type_Custom_Decl* c = (&((copy_d)->_6));
                break;
            }
            case 7: {
                Type_Custom* c = (&((copy_d)->_7));
                break;
            }
            case 8: {
                Type_Unknown* c = (&((copy_d)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "static_analysis.lace", 3790);
                break;
            }
            }
            (ret = copy_d);
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)->_2));
            (ret = deep_copy_type(t));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)->_5));
            (ret = deep_copy_type(t));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)->_6));
            (ret = deep_copy_type(t));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)->_8));
            (ret = deep_copy_type(t));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 3708);
            break;
        }
        }
        return ret;
    }
bool generic_name_in_progress(State* s, Token* name)
    {
        Token* names = (s)->generic_in_progress;
        for(int i = 0;
(i < array_size(names));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3813)))
        {
            Token t = (*__lace_dyn_addr(names, i, "static_analysis.lace", 3814));
            if (strcmp((t).tok, (name)->tok))
            {
                return true;
            }
        }
        return false;
    }
void process_one_generic_request(State* s, Generic_Type_Request req)
    {
        if ((req).deferred)
        {
            return;        }
        Ast* ast = (s)->ast;
        Token* base_tok = (req).base_name;
        Token* concrete_tok = (req).concrete_name;
        Type* existing = lookup_type(s, concrete_tok);
        if ((existing != 0))
        {
            return;        }
        if (generic_name_in_progress(s, concrete_tok))
        {
            return;        }
        Type* decl = lookup_type(s, base_tok);
        if ((decl == 0))
        {
            compile_error(base_tok, s931, s932, 3838);
        }
        switch(((Type*)(decl))->_tag) {
        case 6: {
            Type_Custom_Decl* d = (&((decl)->_6));
            if (!(d)->is_generic)
            {
                compile_error(base_tok, s933, s934, 3843);
            }
            Token** syms = (d)->generic_type_symbols;
            Type* req_args = (req).args;
            if ((array_size(syms) != array_size(req_args)))
            {
                compile_error(base_tok, s935, s936, 3848);
            }
            Token in_prog_tok = concrete_tok[0];
            array_append(((s)->generic_in_progress), (in_prog_tok));
            int start_new = array_size((ast)->generic_requests);
            Field* new_fields = array_new(Field);
            Field* orig_fields = (d)->fields;
            for(int i = 0;
(i < array_size(orig_fields));(i = __lace_add((long)(i), (long)(1), "static_analysis.lace", 3855)))
            {
                Field* f = (&((*__lace_dyn_addr(orig_fields, i, "static_analysis.lace", 3856))));
                Type* f_type = (&((f)->type_name));
                Type* sub_t = substitute_generic_field_type(ast, f_type, syms, req_args);
                Token* f_name = (f)->name;
                Field nf = (Field){f_name,sub_t[0],(f)->tag};
                array_append((new_fields), (nf));
            }
            int ni = start_new;
            while((ni < array_size((ast)->generic_requests)))
            {
                Generic_Type_Request nested = (ast)->generic_requests[ni];
                (ni = __lace_add((int)(ni), (int)(1), "static_analysis.lace", 3866));
                process_one_generic_request(s, nested);
            }
            Attribute* new_attrs = array_new(Attribute);
            Type_Custom_Decl concrete_decl = (Type_Custom_Decl){concrete_tok,new_fields,new_attrs,false,0,0};
            Type wrapped = (Type){._tag = 6,._6=concrete_decl};
            array_append(((ast)->types), (wrapped));
            break;
        }
        case 0: {
            Type_Builtin* d = (&((decl)->_0));
            compile_error(base_tok, s937, s938, 3874);
            break;
        }
        case 1: {
            Type_Pointer* d = (&((decl)->_1));
            compile_error(base_tok, s939, s940, 3875);
            break;
        }
        case 2: {
            Type_Proc* d = (&((decl)->_2));
            compile_error(base_tok, s941, s942, 3876);
            break;
        }
        case 3: {
            Type_Array* d = (&((decl)->_3));
            compile_error(base_tok, s943, s944, 3877);
            break;
        }
        case 4: {
            Type_Dynamic_Array* d = (&((decl)->_4));
            compile_error(base_tok, s945, s946, 3878);
            break;
        }
        case 5: {
            Type_Choice* d = (&((decl)->_5));
            compile_error(base_tok, s947, s948, 3879);
            break;
        }
        case 7: {
            Type_Custom* d = (&((decl)->_7));
            compile_error(base_tok, s949, s950, 3880);
            break;
        }
        case 8: {
            Type_Unknown* d = (&((decl)->_8));
            compile_error(base_tok, s951, s952, 3881);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "static_analysis.lace", 3840);
            break;
        }
        }
    }
void process_generic_type_requests(State* s)
    {
        Ast* ast = (s)->ast;
        int idx = 0;
        while((idx < array_size((ast)->generic_requests)))
        {
            Generic_Type_Request req_copy = (ast)->generic_requests[idx];
            (idx = __lace_add((int)(idx), (int)(1), "static_analysis.lace", 3890));
            process_one_generic_request(s, req_copy);
        }
    }
void start_analysis(Ast* ast)
    {
        State s = (State){0,ast,array_new(Token),array_new(int),array_new(int),0};
        process_generic_type_requests((&(s)));
        register_variadic_proc_types((&(s)));
        sa_walk_block((&(s)), (&((ast)->root_block)));
        walk_variadic_bodies((&(s)));
    }
void generate_types(Generator* g)
    {
        for(int i = 0;
(i < array_size((g)->types));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 58)))
        {
            Type new_type = (g)->types[i];
            switch(new_type._tag) {
            case 0: {
                Type_Builtin* t = (&((new_type)._0));
                unreachable(s953, s954, 62);
                break;
            }
            case 1: {
                Type_Pointer* t = (&((new_type)._1));
                unreachable(s955, s956, 65);
                break;
            }
            case 2: {
                Type_Proc* t = (&((new_type)._2));
                unreachable(s957, s958, 68);
                break;
            }
            case 3: {
                Type_Array* t = (&((new_type)._3));
                unreachable(s959, s960, 71);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((new_type)._4));
                unreachable(s961, s962, 74);
                break;
            }
            case 5: {
                Type_Choice* t = (&((new_type)._5));
                if ((array_size((t)->attributes) > 0))
                {
                    todo(s963, s964, 78);
                }
                sb_push_str((g)->output, s965);
                Token* struct_name = (t)->name;
                string struct_name_str = (struct_name)->tok;
                sb_push_str((g)->output, struct_name_str);
                sb_push((g)->output, 32);
                sb_push_str((g)->output, struct_name_str);
                sb_push_str((g)->output, s966);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = (&((new_type)._6));
                if ((t)->is_generic)
                {
                    continue;
                }
                if ((array_size((t)->attributes) > 0))
                {
                    todo(s967, s968, 94);
                }
                sb_push_str((g)->output, s969);
                Token* struct_name = (t)->name;
                string struct_name_str = (struct_name)->tok;
                sb_push_str((g)->output, struct_name_str);
                sb_push((g)->output, 32);
                sb_push_str((g)->output, struct_name_str);
                sb_push_str((g)->output, s970);
                break;
            }
            case 7: {
                Type_Custom* t = (&((new_type)._7));
                unreachable(s971, s972, 105);
                break;
            }
            case 8: {
                Type_Unknown* t = (&((new_type)._8));
                unreachable(s973, s974, 108);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "codegen.lace", 60);
                break;
            }
            }
        }
        for(int i = 0;
(i < array_size((g)->types));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 113)))
        {
            Type new_type = (g)->types[i];
            switch(new_type._tag) {
            case 0: {
                Type_Builtin* t = (&((new_type)._0));
                unreachable(s975, s976, 117);
                break;
            }
            case 1: {
                Type_Pointer* t = (&((new_type)._1));
                unreachable(s977, s978, 120);
                break;
            }
            case 2: {
                Type_Proc* t = (&((new_type)._2));
                unreachable(s979, s980, 123);
                break;
            }
            case 3: {
                Type_Array* t = (&((new_type)._3));
                unreachable(s981, s982, 126);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((new_type)._4));
                unreachable(s983, s984, 129);
                break;
            }
            case 5: {
                Type_Choice* t = (&((new_type)._5));
                if ((array_size((t)->attributes) > 0))
                {
                    todo(s985, s986, 133);
                }
                sb_push_str((g)->output, s987);
                Token* choice_name = (t)->name;
                string choice_name_str = (choice_name)->tok;
                sb_push_str((g)->output, choice_name_str);
                sb_push_str((g)->output, s988);
                ((g)->indentation_level = __lace_add((int)((g)->indentation_level), (int)(1), "codegen.lace", 140));
                output_indentations(g);
                sb_push_str((g)->output, s989);
                output_indentations(g);
                sb_push_str((g)->output, s990);
                ((g)->indentation_level = __lace_add((int)((g)->indentation_level), (int)(1), "codegen.lace", 145));
                for(int i = 0;
(i < array_size((t)->fields));(i = __lace_add((int)(i), (int)(1), "codegen.lace", 146)))
                {
                    output_indentations(g);
                    Field field = (t)->fields[i];
                    string c_type = get_c_type((field).type_name, false);
                    Token* field_name = (field).name;
                    sb_push_str((g)->output, c_type);
                    sb_push_str((g)->output, s991);
                    sb_push_int((g)->output, i);
                    sb_push_str((g)->output, s992);
                }
                ((g)->indentation_level = __lace_sub((int)((g)->indentation_level), (int)(1), "codegen.lace", 156));
                output_indentations(g);
                sb_push_str((g)->output, s993);
                ((g)->indentation_level = __lace_sub((int)((g)->indentation_level), (int)(1), "codegen.lace", 159));
                sb_push_str((g)->output, s994);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = (&((new_type)._6));
                if ((t)->is_generic)
                {
                    continue;
                }
                if ((array_size((t)->attributes) > 0))
                {
                    todo(s995, s996, 168);
                }
                sb_push_str((g)->output, s997);
                Token* struct_name = (t)->name;
                string struct_name_str = (struct_name)->tok;
                sb_push_str((g)->output, struct_name_str);
                sb_push_str((g)->output, s998);
                ((g)->indentation_level = __lace_add((int)((g)->indentation_level), (int)(1), "codegen.lace", 175));
                for(int i = 0;
(i < array_size((t)->fields));(i = __lace_add((int)(i), (int)(1), "codegen.lace", 176)))
                {
                    output_indentations(g);
                    Field field = (t)->fields[i];
                    string c_type = get_c_type((field).type_name, false);
                    Token* field_name = (field).name;
                    sb_push_str((g)->output, c_type);
                    sb_push((g)->output, 32);
                    sb_push_str((g)->output, (field_name)->tok);
                    sb_push_str((g)->output, s999);
                }
                ((g)->indentation_level = __lace_sub((int)((g)->indentation_level), (int)(1), "codegen.lace", 186));
                sb_push_str((g)->output, s1000);
                break;
            }
            case 7: {
                Type_Custom* t = (&((new_type)._7));
                unreachable(s1001, s1002, 190);
                break;
            }
            case 8: {
                Type_Unknown* t = (&((new_type)._8));
                unreachable(s1003, s1004, 193);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "codegen.lace", 115);
                break;
            }
            }
        }
    }
void write_start(Generator* g)
    {
        sb_push_str((g)->output, s1005);
        sb_push_str((g)->output, s1006);
        sb_push_str((g)->output, s1007);
        sb_push_str((g)->output, s1008);
        sb_push_str((g)->output, s1009);
        sb_push_str((g)->output, s1010);
        sb_push_str((g)->output, s1011);
        sb_push_str((g)->output, s1012);
        sb_push_str((g)->output, s1013);
        sb_push_str((g)->output, s1014);
        sb_push_str((g)->output, s1015);
        sb_push_str((g)->output, s1016);
        sb_push_str((g)->output, s1017);
        string cel_main_call = {0};
        generate_types(g);
        for(int i = 0;
(i < array_size((g)->procs));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 220)))
        {
            Proc_Header_Node* procedure = (&((g)->procs[i]));
            if ((procedure)->is_generic)
            {
                continue;
            }
            Token* procedure_name = (procedure)->name;
            if (strcmp((procedure_name)->tok, s1018))
            {
                String_Builder sb_sig = {0};
                String_Builder sb_call = {0};
                int arg_count = array_size((procedure)->args);
                sb_push_str((&(sb_sig)), s1019);
                sb_push_str((&(sb_call)), s1020);
                for(int j = 0;
(j < arg_count);(j = __lace_add((long)(j), (long)(1), "codegen.lace", 232)))
                {
                    Variable_Decl_Node* main_arg = (&((procedure)->args[j]));
                    Token* main_arg_sym = (main_arg)->symbol;
                    string main_arg_type = get_c_type((main_arg)->var_type, false);
                    if (strcmp((main_arg_sym)->tok, s1021))
                    {
                        (main_arg_type = s1022);
                    }
                    sb_push_str((&(sb_sig)), main_arg_type);
                    sb_push((&(sb_sig)), 32);
                    sb_push_str((&(sb_sig)), (main_arg_sym)->tok);
                    sb_push_str((&(sb_call)), (main_arg_sym)->tok);
                    if ((j != __lace_sub((int)(arg_count), (int)(1), "codegen.lace", 243)))
                    {
                        sb_push_str((&(sb_sig)), s1023);
                        sb_push_str((&(sb_call)), s1024);
                    }
                }
                sb_push((&(sb_sig)), 41);
                sb_push_str((&(sb_call)), s1025);
                ((g)->main_declaration = sb_to_string((&(sb_sig))));
                sb_push_str((g)->output, (g)->main_declaration);
                sb_push_str((g)->output, s1026);
                (cel_main_call = sb_to_string((&(sb_call))));
                continue;
            }
            string attr_string = attributes_to_string((procedure)->attributes);
            sb_push_str((g)->output, attr_string);
            if (((procedure)->return_type == 0))
            {
                sb_push_str((g)->output, s1027);
            }
            else
            {
                Type return_type = (procedure)->return_type[0];
                string c_type_str = get_c_type(return_type, false);
                sb_push_str((g)->output, c_type_str);
                sb_push((g)->output, 32);
            }
            sb_push_str((g)->output, (procedure_name)->tok);
            sb_push((g)->output, 40);
            for(int i = 0;
(i < array_size((procedure)->args));(i = __lace_add((int)(i), (int)(1), "codegen.lace", 269)))
            {
                Variable_Decl_Node* arg = (&((procedure)->args[i]));
                walk_variable_decl(g, arg);
                if ((i != __lace_sub((int)(array_size((procedure)->args)), (int)(1), "codegen.lace", 272)))
                {
                    sb_push_str((g)->output, s1028);
                }
            }
            if ((procedure)->is_variadic)
            {
                if ((array_size((procedure)->args) > 0))
                {
                    sb_push_str((g)->output, s1029);
                }
                Token* v_choice = (procedure)->variadic_choice_name;
                Token* v_param = (procedure)->variadic_param;
                sb_push_str((g)->output, (v_choice)->tok);
                sb_push_str((g)->output, s1030);
                sb_push_str((g)->output, (v_param)->tok);
                sb_push_str((g)->output, s1031);
                sb_push_str((g)->output, (v_param)->tok);
            }
            sb_push_str((g)->output, s1032);
        }
        for(int i = 0;
(i < array_size((g)->strings));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 292)))
        {
            sb_push_str((g)->output, s1033);
            string index = itostr(i);
            sb_push((g)->output, 115);
            sb_push_str((g)->output, index);
            String_Literal string_literal = (g)->strings[i];
            string str = (string_literal).str;
            sb_push_str((g)->output, s1034);
            string length_str = itostr((str).length);
            sb_push_str((g)->output, length_str);
            sb_push_str((g)->output, s1035);
            sb_push_str((g)->output, length_str);
            sb_push_str((g)->output, s1036);
            for(int j = 0;
(j < (str).length);(j = __lace_add((long)(j), (long)(1), "codegen.lace", 305)))
            {
                unsigned char ch = (str).ptr[j];
                sb_push_int((g)->output, ch);
                if ((j < __lace_sub((unsigned int)((str).length), (unsigned int)(1), "codegen.lace", 308)))
                {
                    sb_push_str((g)->output, s1037);
                }
            }
            sb_push_str((g)->output, s1038);
        }
        sb_push_str((g)->output, s1039);
        sb_push_str((g)->output, cel_main_call);
        sb_push_str((g)->output, s1040);
        write_runtime(g);
    }
void compile(string out_c, string out_bin)
    {
        int args_len = 7;
        unsigned char* args[8] = {(s1041).ptr,(s1042).ptr,(s1043).ptr,(s1044).ptr,(out_c).ptr,(s1045).ptr,(out_bin).ptr,0};
        int res = run_process(s1046, args);
    }
void output_indentations(Generator* g)
    {
        for(int i = 0;
(i < (g)->indentation_level);(i = __lace_add((long)(i), (long)(1), "codegen.lace", 338)))
        {
            sb_push_str((g)->output, s1047);
        }
    }
string get_attribute_string(Attribute* attribute)
    {
        if (((attribute)->kind == ATTRIBUTE_EXTERN))
        {
            return s1048;
        }
        else
if (((attribute)->kind == ATTRIBUTE_STATIC))
        {
            return s1049;
        }
        else
if (((attribute)->kind == ATTRIBUTE_CONST))
        {
            return s1050;
        }
        else
if (((attribute)->kind == ATTRIBUTE_UNCHECKED))
        {
            return s1051;
        }
        else
        {
            unreachable(s1052, s1053, 354);
        }
    }
string attributes_to_string(Attribute* attributes)
    {
        String_Builder sb = {0};
        if ((attributes != 0))
        {
            for(int i = 0;
(i < array_size(attributes));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 363)))
            {
                Attribute attribute = (*__lace_dyn_addr(attributes, i, "codegen.lace", 364));
                string attribute_string = get_attribute_string((&(attribute)));
                if (((attribute_string).length > 0))
                {
                    sb_push_str((&(sb)), attribute_string);
                    sb_push((&(sb)), 32);
                }
            }
        }
        string ret = sb_to_string((&(sb)));
        sb_free((&(sb)));
        return ret;
    }
void write_runtime(Generator* g)
    {
        sb_push_str((g)->output, s1054);
        sb_push_str((g)->output, s1055);
        sb_push_str((g)->output, s1056);
        sb_push_str((g)->output, s1057);
        sb_push_str((g)->output, s1058);
        sb_push_str((g)->output, s1059);
        sb_push_str((g)->output, s1060);
        sb_push_str((g)->output, s1061);
        sb_push_str((g)->output, s1062);
        sb_push_str((g)->output, s1063);
        sb_push_str((g)->output, s1064);
        sb_push_str((g)->output, s1065);
        sb_push_str((g)->output, s1066);
        sb_push_str((g)->output, s1067);
        sb_push_str((g)->output, s1068);
        sb_push_str((g)->output, s1069);
        sb_push_str((g)->output, s1070);
        sb_push_str((g)->output, s1071);
        sb_push_str((g)->output, s1072);
        sb_push_str((g)->output, s1073);
        sb_push_str((g)->output, s1074);
        sb_push_str((g)->output, s1075);
        sb_push_str((g)->output, s1076);
        sb_push_str((g)->output, s1077);
        sb_push_str((g)->output, s1078);
        sb_push_str((g)->output, s1079);
        sb_push_str((g)->output, s1080);
        sb_push_str((g)->output, s1081);
        sb_push_str((g)->output, s1082);
        sb_push_str((g)->output, s1083);
        sb_push_str((g)->output, s1084);
        sb_push_str((g)->output, s1085);
        sb_push_str((g)->output, s1086);
        sb_push_str((g)->output, s1087);
        sb_push_str((g)->output, s1088);
        sb_push_str((g)->output, s1089);
        sb_push_str((g)->output, s1090);
        sb_push_str((g)->output, s1091);
        sb_push_str((g)->output, s1092);
        sb_push_str((g)->output, s1093);
        sb_push_str((g)->output, s1094);
        sb_push_str((g)->output, s1095);
        sb_push_str((g)->output, s1096);
        sb_push_str((g)->output, s1097);
        sb_push_str((g)->output, s1098);
        sb_push_str((g)->output, s1099);
        sb_push_str((g)->output, s1100);
        sb_push_str((g)->output, s1101);
        sb_push_str((g)->output, s1102);
        sb_push_str((g)->output, s1103);
        sb_push_str((g)->output, s1104);
        sb_push_str((g)->output, s1105);
        sb_push_str((g)->output, s1106);
        sb_push_str((g)->output, s1107);
        sb_push_str((g)->output, s1108);
        sb_push_str((g)->output, s1109);
        sb_push_str((g)->output, s1110);
        sb_push_str((g)->output, s1111);
        sb_push_str((g)->output, s1112);
        sb_push_str((g)->output, s1113);
        sb_push_str((g)->output, s1114);
        sb_push_str((g)->output, s1115);
        sb_push_str((g)->output, s1116);
        sb_push_str((g)->output, s1117);
        sb_push_str((g)->output, s1118);
        sb_push_str((g)->output, s1119);
        sb_push_str((g)->output, s1120);
        sb_push_str((g)->output, s1121);
        sb_push_str((g)->output, s1122);
        sb_push_str((g)->output, s1123);
        sb_push_str((g)->output, s1124);
        sb_push_str((g)->output, s1125);
        sb_push_str((g)->output, s1126);
        sb_push_str((g)->output, s1127);
        sb_push_str((g)->output, s1128);
        sb_push_str((g)->output, s1129);
        sb_push_str((g)->output, s1130);
        sb_push_str((g)->output, s1131);
        sb_push_str((g)->output, s1132);
        sb_push_str((g)->output, s1133);
        sb_push_str((g)->output, s1134);
        sb_push_str((g)->output, s1135);
        sb_push_str((g)->output, s1136);
        sb_push_str((g)->output, s1137);
        sb_push_str((g)->output, s1138);
        sb_push_str((g)->output, s1139);
        sb_push_str((g)->output, s1140);
        sb_push_str((g)->output, s1141);
        sb_push_str((g)->output, s1142);
        sb_push_str((g)->output, s1143);
        sb_push_str((g)->output, s1144);
        sb_push_str((g)->output, s1145);
        sb_push_str((g)->output, s1146);
        sb_push_str((g)->output, s1147);
        sb_push_str((g)->output, s1148);
        sb_push_str((g)->output, s1149);
        sb_push_str((g)->output, s1150);
        sb_push_str((g)->output, s1151);
        sb_push_str((g)->output, s1152);
        sb_push_str((g)->output, s1153);
        sb_push_str((g)->output, s1154);
        sb_push_str((g)->output, s1155);
        sb_push_str((g)->output, s1156);
        sb_push_str((g)->output, s1157);
        sb_push_str((g)->output, s1158);
        sb_push_str((g)->output, s1159);
        sb_push_str((g)->output, s1160);
        sb_push_str((g)->output, s1161);
        sb_push_str((g)->output, s1162);
        sb_push_str((g)->output, s1163);
        sb_push_str((g)->output, s1164);
        sb_push_str((g)->output, s1165);
        sb_push_str((g)->output, s1166);
        sb_push_str((g)->output, s1167);
        sb_push_str((g)->output, s1168);
        sb_push_str((g)->output, s1169);
        sb_push_str((g)->output, s1170);
        sb_push_str((g)->output, s1171);
        sb_push_str((g)->output, s1172);
        sb_push_str((g)->output, s1173);
        sb_push_str((g)->output, s1174);
        sb_push_str((g)->output, s1175);
        sb_push_str((g)->output, s1176);
        sb_push_str((g)->output, s1177);
        sb_push_str((g)->output, s1178);
        sb_push_str((g)->output, s1179);
        sb_push_str((g)->output, s1180);
        sb_push_str((g)->output, s1181);
        sb_push_str((g)->output, s1182);
        sb_push_str((g)->output, s1183);
        sb_push_str((g)->output, s1184);
        sb_push_str((g)->output, s1185);
        sb_push_str((g)->output, s1186);
        sb_push_str((g)->output, s1187);
        sb_push_str((g)->output, s1188);
        sb_push_str((g)->output, s1189);
        sb_push_str((g)->output, s1190);
        sb_push_str((g)->output, s1191);
        sb_push_str((g)->output, s1192);
        sb_push_str((g)->output, s1193);
        sb_push_str((g)->output, s1194);
        sb_push_str((g)->output, s1195);
        sb_push_str((g)->output, s1196);
        sb_push_str((g)->output, s1197);
        sb_push_str((g)->output, s1198);
        sb_push_str((g)->output, s1199);
        sb_push_str((g)->output, s1200);
        sb_push_str((g)->output, s1201);
        sb_push_str((g)->output, s1202);
        sb_push_str((g)->output, s1203);
        sb_push_str((g)->output, s1204);
        sb_push_str((g)->output, s1205);
        sb_push_str((g)->output, s1206);
        sb_push_str((g)->output, s1207);
        sb_push_str((g)->output, s1208);
        sb_push_str((g)->output, s1209);
        sb_push_str((g)->output, s1210);
        sb_push_str((g)->output, s1211);
        sb_push_str((g)->output, s1212);
        sb_push_str((g)->output, s1213);
        sb_push_str((g)->output, s1214);
        sb_push_str((g)->output, s1215);
        sb_push_str((g)->output, s1216);
        sb_push_str((g)->output, s1217);
        sb_push_str((g)->output, s1218);
        sb_push_str((g)->output, s1219);
        sb_push_str((g)->output, s1220);
        sb_push_str((g)->output, s1221);
        sb_push_str((g)->output, s1222);
        sb_push_str((g)->output, s1223);
        sb_push_str((g)->output, s1224);
        sb_push_str((g)->output, s1225);
        sb_push_str((g)->output, s1226);
        sb_push_str((g)->output, s1227);
        sb_push_str((g)->output, s1228);
        sb_push_str((g)->output, s1229);
        sb_push_str((g)->output, s1230);
        sb_push_str((g)->output, s1231);
        sb_push_str((g)->output, s1232);
        sb_push_str((g)->output, s1233);
        sb_push_str((g)->output, s1234);
        sb_push_str((g)->output, s1235);
        sb_push_str((g)->output, s1236);
        sb_push_str((g)->output, s1237);
        sb_push_str((g)->output, s1238);
        sb_push_str((g)->output, s1239);
        sb_push_str((g)->output, s1240);
        sb_push_str((g)->output, s1241);
        sb_push_str((g)->output, s1242);
        sb_push_str((g)->output, s1243);
        sb_push_str((g)->output, s1244);
        sb_push_str((g)->output, s1245);
        sb_push_str((g)->output, s1246);
        sb_push_str((g)->output, s1247);
        sb_push_str((g)->output, s1248);
        sb_push_str((g)->output, s1249);
        sb_push_str((g)->output, s1250);
        sb_push_str((g)->output, s1251);
        sb_push_str((g)->output, s1252);
        sb_push_str((g)->output, s1253);
        sb_push_str((g)->output, s1254);
        sb_push_str((g)->output, s1255);
        sb_push_str((g)->output, s1256);
        sb_push_str((g)->output, s1257);
        sb_push_str((g)->output, s1258);
        sb_push_str((g)->output, s1259);
        sb_push_str((g)->output, s1260);
        sb_push_str((g)->output, s1261);
        sb_push_str((g)->output, s1262);
        sb_push_str((g)->output, s1263);
        sb_push_str((g)->output, s1264);
        sb_push_str((g)->output, s1265);
        sb_push_str((g)->output, s1266);
        sb_push_str((g)->output, s1267);
        sb_push_str((g)->output, s1268);
        sb_push_str((g)->output, s1269);
        sb_push_str((g)->output, s1270);
        sb_push_str((g)->output, s1271);
        sb_push_str((g)->output, s1272);
        sb_push_str((g)->output, s1273);
        sb_push_str((g)->output, s1274);
        sb_push_str((g)->output, s1275);
        sb_push_str((g)->output, s1276);
        sb_push_str((g)->output, s1277);
        sb_push_str((g)->output, s1278);
        sb_push_str((g)->output, s1279);
        sb_push_str((g)->output, s1280);
        sb_push_str((g)->output, s1281);
        sb_push_str((g)->output, s1282);
        sb_push_str((g)->output, s1283);
        sb_push_str((g)->output, s1284);
        sb_push_str((g)->output, s1285);
        sb_push_str((g)->output, s1286);
        sb_push_str((g)->output, s1287);
        sb_push_str((g)->output, s1288);
        sb_push_str((g)->output, s1289);
        sb_push_str((g)->output, s1290);
        sb_push_str((g)->output, s1291);
        sb_push_str((g)->output, s1292);
        sb_push_str((g)->output, s1293);
        sb_push_str((g)->output, s1294);
        sb_push_str((g)->output, s1295);
        sb_push_str((g)->output, s1296);
        sb_push_str((g)->output, s1297);
        sb_push_str((g)->output, s1298);
        sb_push_str((g)->output, s1299);
        sb_push_str((g)->output, s1300);
        sb_push_str((g)->output, s1301);
        sb_push_str((g)->output, s1302);
        sb_push_str((g)->output, s1303);
        sb_push_str((g)->output, s1304);
        sb_push_str((g)->output, s1305);
        sb_push_str((g)->output, s1306);
        sb_push_str((g)->output, s1307);
        sb_push_str((g)->output, s1308);
        sb_push_str((g)->output, s1309);
        sb_push_str((g)->output, s1310);
        sb_push_str((g)->output, s1311);
        sb_push_str((g)->output, s1312);
        sb_push_str((g)->output, s1313);
        sb_push_str((g)->output, s1314);
        sb_push_str((g)->output, s1315);
        sb_push_str((g)->output, s1316);
        sb_push_str((g)->output, s1317);
        sb_push_str((g)->output, s1318);
        sb_push_str((g)->output, s1319);
        sb_push_str((g)->output, s1320);
        sb_push_str((g)->output, s1321);
        sb_push_str((g)->output, s1322);
        sb_push_str((g)->output, s1323);
        sb_push_str((g)->output, s1324);
        sb_push_str((g)->output, s1325);
        sb_push_str((g)->output, s1326);
        sb_push_str((g)->output, s1327);
        sb_push_str((g)->output, s1328);
        sb_push_str((g)->output, s1329);
        sb_push_str((g)->output, s1330);
        sb_push_str((g)->output, s1331);
        sb_push_str((g)->output, s1332);
        sb_push_str((g)->output, s1333);
        sb_push_str((g)->output, s1334);
        sb_push_str((g)->output, s1335);
        sb_push_str((g)->output, s1336);
        sb_push_str((g)->output, s1337);
        sb_push_str((g)->output, s1338);
        sb_push_str((g)->output, s1339);
        sb_push_str((g)->output, s1340);
        sb_push_str((g)->output, s1341);
        sb_push_str((g)->output, s1342);
        sb_push_str((g)->output, s1343);
        sb_push_str((g)->output, s1344);
        sb_push_str((g)->output, s1345);
        sb_push_str((g)->output, s1346);
        sb_push_str((g)->output, s1347);
    }
void walk_proc(Generator* g, Type_Proc* proc_)
    {
        Token* name = (proc_)->name;
        if (((proc_)->is_generic && ((proc_)->new_name == 0)))
        {
            return;        }
        if (((proc_)->new_name != 0))
        {
            (name = (proc_)->new_name);
        }
        bool prev_in_variadic = (g)->in_variadic_proc;
        string prev_variadic_param = (g)->variadic_param_name;
        bool prev_in_unchecked = (g)->in_unchecked;
        bool prev_has_return_type = (g)->has_return_type;
        Type prev_return_type = (g)->return_type;
        ((g)->in_unchecked = proc_has_attribute((proc_)->attributes, ATTRIBUTE_UNCHECKED));
        if (((proc_)->return_type != 0))
        {
            ((g)->has_return_type = true);
            ((g)->return_type = (proc_)->return_type[0]);
        }
        else
        {
            ((g)->has_return_type = false);
        }
        if ((proc_)->is_variadic)
        {
            Token* vp_tok = (proc_)->variadic_param;
            ((g)->in_variadic_proc = true);
            ((g)->variadic_param_name = (vp_tok)->tok);
        }
        else
        {
            ((g)->in_variadic_proc = false);
        }
        if (strcmp((name)->tok, s1348))
        {
            sb_push_str((g)->output, (g)->main_declaration);
        }
        else
        {
            string attr_string = attributes_to_string((proc_)->attributes);
            sb_push_str((g)->output, attr_string);
            if (((proc_)->return_type != 0))
            {
                string c_type_string = get_c_type((proc_)->return_type[0], false);
                sb_push_str((g)->output, c_type_string);
                sb_push((g)->output, 32);
            }
            else
            {
                sb_push_str((g)->output, s1349);
            }
            sb_push_str((g)->output, (name)->tok);
            sb_push_str((g)->output, s1350);
            for(int i = 0;
(i < array_size((proc_)->args));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 719)))
            {
                Variable_Decl_Node* arg = (&((proc_)->args[i]));
                walk_variable_decl(g, arg);
                if ((i != __lace_sub((int)(array_size((proc_)->args)), (int)(1), "codegen.lace", 722)))
                {
                    sb_push_str((g)->output, s1351);
                }
            }
            if ((proc_)->is_variadic)
            {
                if ((array_size((proc_)->args) > 0))
                {
                    sb_push_str((g)->output, s1352);
                }
                Token* v_choice = (proc_)->variadic_choice_name;
                Token* v_param = (proc_)->variadic_param;
                sb_push_str((g)->output, (v_choice)->tok);
                sb_push_str((g)->output, s1353);
                sb_push_str((g)->output, (v_param)->tok);
                sb_push_str((g)->output, s1354);
                sb_push_str((g)->output, (v_param)->tok);
            }
            if (((proc_)->block != 0))
            {
                sb_push_str((g)->output, s1355);
            }
            else
            {
                sb_push_str((g)->output, s1356);
            }
        }
        if (((proc_)->block != 0))
        {
            walk_block(g, (proc_)->block, false);
        }
        else
        {
            sb_push_str((g)->output, s1357);
        }
        ((g)->in_variadic_proc = prev_in_variadic);
        ((g)->variadic_param_name = prev_variadic_param);
        ((g)->in_unchecked = prev_in_unchecked);
        ((g)->has_return_type = prev_has_return_type);
        ((g)->return_type = prev_return_type);
    }
string itostr(long i)
    {
        unsigned char buffer[20] = {0};
        long remainder = 0;
        int index = 0;
        if ((i == 0))
        {
            return s1358;
        }
        while((i != 0))
        {
            (remainder = __lace_mod_s((long)(i), (long)(10), "codegen.lace", 768));
            (buffer[__lace_check_index(index, 20, "codegen.lace", 769)] = __lace_add((long)(remainder), (long)(48), "codegen.lace", 769));
            (index = __lace_add((int)(index), (int)(1), "codegen.lace", 770));
            (i = __lace_div_s((long)(i), (long)(10), "codegen.lace", 771));
        }
        unsigned char* ptr = calloc(index, sizeof(char));
        int j = 0;
        for(int i = __lace_sub((int)(index), (int)(1), "codegen.lace", 776);
(i >= 0);(i = __lace_sub((long)(i), (long)(1), "codegen.lace", 776)))
        {
            (ptr[j] = buffer[__lace_check_index(i, 20, "codegen.lace", 777)]);
            (j = __lace_add((int)(j), (int)(1), "codegen.lace", 778));
        }
        string ret = (string){index,ptr};
        return ret;
    }
int cast_target_kind(Type t)
    {
        switch(t._tag) {
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            unsigned char kind = (tt)->kind;
            if (((kind == TYPE_I8) || ((kind == TYPE_I16) || ((kind == TYPE_I32) || (kind == TYPE_I64)))))
            {
                return 1;
            }
            if (((kind == TYPE_U8) || ((kind == TYPE_U16) || ((kind == TYPE_U32) || (kind == TYPE_U64)))))
            {
                return 2;
            }
            if ((kind == TYPE_BOOL))
            {
                return 3;
            }
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            if ((tt)->resolved)
            {
                return cast_target_kind((tt)->type_[0]);
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)._5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 786);
            break;
        }
        }
        return 0;
    }
int cast_target_bits(Type t)
    {
        switch(t._tag) {
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            unsigned char kind = (tt)->kind;
            if (((kind == TYPE_I8) || (kind == TYPE_U8)))
            {
                return 8;
            }
            if (((kind == TYPE_I16) || (kind == TYPE_U16)))
            {
                return 16;
            }
            if (((kind == TYPE_I32) || (kind == TYPE_U32)))
            {
                return 32;
            }
            if (((kind == TYPE_I64) || (kind == TYPE_U64)))
            {
                return 64;
            }
            if ((kind == TYPE_BOOL))
            {
                return 1;
            }
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            if ((tt)->resolved)
            {
                return cast_target_bits((tt)->type_[0]);
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)._5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 816);
            break;
        }
        }
        return 0;
    }
string cast_max_literal(int kind, int bits)
    {
        if ((kind == 1))
        {
            if ((bits == 8))
            {
                return s1359;
            }
            if ((bits == 16))
            {
                return s1360;
            }
            if ((bits == 32))
            {
                return s1361;
            }
            if ((bits == 64))
            {
                return s1362;
            }
        }
        else
        {
            if ((bits == 1))
            {
                return s1363;
            }
            if ((bits == 8))
            {
                return s1364;
            }
            if ((bits == 16))
            {
                return s1365;
            }
            if ((bits == 32))
            {
                return s1366;
            }
            if ((bits == 64))
            {
                return s1367;
            }
        }
        return s1368;
    }
string cast_min_literal(int kind, int bits)
    {
        if ((bits == 8))
        {
            return s1369;
        }
        if ((bits == 16))
        {
            return s1370;
        }
        if ((bits == 32))
        {
            return s1371;
        }
        if ((bits == 64))
        {
            return s1372;
        }
        return s1373;
    }
bool const_number_value(Expression* expr, long* out)
    {
        if ((expr == 0))
        {
            return false;
        }
        switch(expr[0]._tag) {
        case 1: {
            Number_Node* n = (&((expr[0])._1));
            unsigned long nval = (n)->val;
            (out[0] = (long)(__lace_cast_us(nval, 9223372036854775807LL, "codegen.lace", 882)));
            return true;
            break;
        }
        case 0: {
            Binary_Node* n = (&((expr[0])._0));
            break;
        }
        case 2: {
            Variable_Node* n = (&((expr[0])._2));
            break;
        }
        case 3: {
            Call_Node* n = (&((expr[0])._3));
            break;
        }
        case 4: {
            String_Literal* n = (&((expr[0])._4));
            break;
        }
        case 5: {
            Unary_Node* n = (&((expr[0])._5));
            break;
        }
        case 6: {
            Struct_Init_Node* n = (&((expr[0])._6));
            break;
        }
        case 7: {
            Array_Literal* n = (&((expr[0])._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 879);
            break;
        }
        }
        return false;
    }
bool fold_const_i64_binary(int op, long a, long b, Token* tok, long* out)
    {
        long maxv = 9223372036854775807;
        if ((op == OP_ADD))
        {
            if ((a > __lace_sub((long)(maxv), (long)(b), "codegen.lace", 899)))
            {
                compile_error(tok, s1374, s1375, 900);
                return false;
            }
            (out[0] = __lace_add((long)(a), (long)(b), "codegen.lace", 903));
            return true;
        }
        else
if ((op == OP_SUB))
        {
            if ((a < b))
            {
                return false;
            }
            (out[0] = __lace_sub((long)(a), (long)(b), "codegen.lace", 909));
            return true;
        }
        else
if ((op == OP_MUL))
        {
            if (((a == 0) || (b == 0)))
            {
                (out[0] = 0);
                return true;
            }
            if ((a > __lace_div_s((long)(maxv), (long)(b), "codegen.lace", 916)))
            {
                compile_error(tok, s1376, s1377, 917);
                return false;
            }
            (out[0] = __lace_mul((long)(a), (long)(b), "codegen.lace", 920));
            return true;
        }
        else
if ((op == OP_DIV))
        {
            if ((b == 0))
            {
                compile_error(tok, s1378, s1379, 924);
                return false;
            }
            (out[0] = __lace_div_s((long)(a), (long)(b), "codegen.lace", 927));
            return true;
        }
        else
if ((op == OP_MOD))
        {
            if ((b == 0))
            {
                compile_error(tok, s1380, s1381, 931);
                return false;
            }
            (out[0] = __lace_mod_s((long)(a), (long)(b), "codegen.lace", 934));
            return true;
        }
        else
if ((op == OP_LEFT_SHIFT))
        {
            if ((b >= 64))
            {
                compile_error(tok, s1382, s1383, 938);
                return false;
            }
            if ((b == 0))
            {
                (out[0] = a);
                return true;
            }
            if ((a > __lace_shr((long)(maxv), (long)(b), 64, "codegen.lace", 945)))
            {
                compile_error(tok, s1384, s1385, 946);
                return false;
            }
            (out[0] = __lace_shl_s((long)(a), (long)(b), 64, "codegen.lace", 949));
            return true;
        }
        else
if ((op == OP_RIGHT_SHIFT))
        {
            if ((b >= 64))
            {
                compile_error(tok, s1386, s1387, 953);
                return false;
            }
            (out[0] = __lace_shr((long)(a), (long)(b), 64, "codegen.lace", 956));
            return true;
        }
        return false;
    }
bool eval_const_i64_expr(Expression* expr, Token* tok, long* out)
    {
        if ((expr == 0))
        {
            return false;
        }
        switch(expr[0]._tag) {
        case 1: {
            Number_Node* e = (&((expr[0])._1));
            unsigned long nval = (e)->val;
            (out[0] = (long)(__lace_cast_us(nval, 9223372036854775807LL, "codegen.lace", 969)));
            return true;
            break;
        }
        case 0: {
            Binary_Node* e = (&((expr[0])._0));
            if ((((e)->op != OP_ADD) && (((e)->op != OP_SUB) && (((e)->op != OP_MUL) && (((e)->op != OP_DIV) && (((e)->op != OP_MOD) && (((e)->op != OP_LEFT_SHIFT) && ((e)->op != OP_RIGHT_SHIFT))))))))
            {
                return false;
            }
            long a = 0;
            long b = 0;
            if (!eval_const_i64_expr((e)->lhs, tok, (&(a))))
            {
                return false;
            }
            if (!eval_const_i64_expr((e)->rhs, tok, (&(b))))
            {
                return false;
            }
            return fold_const_i64_binary((e)->op, a, b, tok, out);
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr[0])._5));
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr[0])._2));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr[0])._3));
            break;
        }
        case 4: {
            String_Literal* e = (&((expr[0])._4));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr[0])._6));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr[0])._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 966);
            break;
        }
        }
        return false;
    }
bool const_index_in_bounds(Expression* idx_expr, Expression* bound_expr)
    {
        if (((idx_expr == 0) || (bound_expr == 0)))
        {
            return false;
        }
        switch(idx_expr[0]._tag) {
        case 1: {
            Number_Node* idx = (&((idx_expr[0])._1));
            switch(bound_expr[0]._tag) {
            case 1: {
                Number_Node* bnd = (&((bound_expr[0])._1));
                return ((idx)->val < (bnd)->val);
                break;
            }
            case 0: {
                Binary_Node* bnd = (&((bound_expr[0])._0));
                break;
            }
            case 2: {
                Variable_Node* bnd = (&((bound_expr[0])._2));
                break;
            }
            case 3: {
                Call_Node* bnd = (&((bound_expr[0])._3));
                break;
            }
            case 4: {
                String_Literal* bnd = (&((bound_expr[0])._4));
                break;
            }
            case 5: {
                Unary_Node* bnd = (&((bound_expr[0])._5));
                break;
            }
            case 6: {
                Struct_Init_Node* bnd = (&((bound_expr[0])._6));
                break;
            }
            case 7: {
                Array_Literal* bnd = (&((bound_expr[0])._7));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "codegen.lace", 1003);
                break;
            }
            }
            break;
        }
        case 0: {
            Binary_Node* idx = (&((idx_expr[0])._0));
            break;
        }
        case 2: {
            Variable_Node* idx = (&((idx_expr[0])._2));
            break;
        }
        case 3: {
            Call_Node* idx = (&((idx_expr[0])._3));
            break;
        }
        case 4: {
            String_Literal* idx = (&((idx_expr[0])._4));
            break;
        }
        case 5: {
            Unary_Node* idx = (&((idx_expr[0])._5));
            break;
        }
        case 6: {
            Struct_Init_Node* idx = (&((idx_expr[0])._6));
            break;
        }
        case 7: {
            Array_Literal* idx = (&((idx_expr[0])._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1001);
            break;
        }
        }
        return false;
    }
bool const_int_literal_expr(Expression* expr)
    {
        if ((expr == 0))
        {
            return false;
        }
        switch(expr[0]._tag) {
        case 1: {
            Number_Node* e = (&((expr[0])._1));
            return true;
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr[0])._5));
            if ((((e)->op == OP_NEG) && ((e)->base != 0)))
            {
                switch((e)->base[0]._tag) {
                case 1: {
                    Number_Node* b = (&(((e)->base[0])._1));
                    return true;
                    break;
                }
                case 0: {
                    Binary_Node* b = (&(((e)->base[0])._0));
                    break;
                }
                case 2: {
                    Variable_Node* b = (&(((e)->base[0])._2));
                    break;
                }
                case 3: {
                    Call_Node* b = (&(((e)->base[0])._3));
                    break;
                }
                case 4: {
                    String_Literal* b = (&(((e)->base[0])._4));
                    break;
                }
                case 5: {
                    Unary_Node* b = (&(((e)->base[0])._5));
                    break;
                }
                case 6: {
                    Struct_Init_Node* b = (&(((e)->base[0])._6));
                    break;
                }
                case 7: {
                    Array_Literal* b = (&(((e)->base[0])._7));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "codegen.lace", 1035);
                    break;
                }
                }
            }
            break;
        }
        case 0: {
            Binary_Node* e = (&((expr[0])._0));
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr[0])._2));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr[0])._3));
            break;
        }
        case 4: {
            String_Literal* e = (&((expr[0])._4));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr[0])._6));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr[0])._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1031);
            break;
        }
        }
        return false;
    }
string arith_c_type_name(int kind, int bits)
    {
        if ((kind == 1))
        {
            if ((bits == 8))
            {
                return s1388;
            }
            if ((bits == 16))
            {
                return s1389;
            }
            if ((bits == 32))
            {
                return s1390;
            }
            if ((bits == 64))
            {
                return s1391;
            }
        }
        else
        {
            if ((bits == 8))
            {
                return s1392;
            }
            if ((bits == 16))
            {
                return s1393;
            }
            if ((bits == 32))
            {
                return s1394;
            }
            if ((bits == 64))
            {
                return s1395;
            }
        }
        return s1396;
    }
void walk_casted_operand(Generator* g, Expression* expr, string c_type)
    {
        sb_push((g)->output, 40);
        sb_push_str((g)->output, c_type);
        sb_push_str((g)->output, s1397);
        walk_expression(g, expr);
        sb_push((g)->output, 41);
    }
void emit_c_string(Generator* g, string str)
    {
        sb_push((g)->output, 34);
        for(int i = 0;
(i < (str).length);(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1082)))
        {
            unsigned char c = (str).ptr[i];
            if (((c == 34) || (c == 92)))
            {
                sb_push((g)->output, 92);
                sb_push((g)->output, c);
            }
            else
            {
                sb_push((g)->output, c);
            }
        }
        sb_push((g)->output, 34);
    }
void emit_check_loc(Generator* g, Token* tok)
    {
        sb_push_str((g)->output, s1398);
        if ((tok != 0))
        {
            string file = (tok)->filename;
            emit_c_string(g, file);
            sb_push_str((g)->output, s1399);
            sb_push_int((g)->output, (tok)->y);
        }
        else
        {
            sb_push_str((g)->output, s1400);
        }
    }
bool is_variadic_var_expr(Generator* g, Expression* expr)
    {
        switch(((Expression*)(expr))->_tag) {
        case 2: {
            Variable_Node* e = (&((expr)->_2));
            Token* sym_tok = (e)->symbol;
            if (((g)->in_variadic_proc && strcmp((sym_tok)->tok, (g)->variadic_param_name)))
            {
                return true;
            }
            break;
        }
        case 0: {
            Binary_Node* e = (&((expr)->_0));
            break;
        }
        case 1: {
            Number_Node* e = (&((expr)->_1));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr)->_3));
            break;
        }
        case 4: {
            String_Literal* e = (&((expr)->_4));
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr)->_5));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr)->_6));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr)->_7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1107);
            break;
        }
        }
        return false;
    }
bool is_choice_type_name(Generator* g, Token* name_tok)
    {
        string name = (name_tok)->tok;
        for(int i = 0;
(i < array_size((g)->types));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1127)))
        {
            Type* tp = (&((g)->types[i]));
            switch(((Type*)(tp))->_tag) {
            case 5: {
                Type_Choice* t = (&((tp)->_5));
                Token* cn = (t)->name;
                if (strcmp((cn)->tok, name))
                {
                    return true;
                }
                break;
            }
            case 0: {
                Type_Builtin* t = (&((tp)->_0));
                break;
            }
            case 1: {
                Type_Pointer* t = (&((tp)->_1));
                break;
            }
            case 2: {
                Type_Proc* t = (&((tp)->_2));
                break;
            }
            case 3: {
                Type_Array* t = (&((tp)->_3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((tp)->_4));
                break;
            }
            case 6: {
                Type_Custom_Decl* t = (&((tp)->_6));
                break;
            }
            case 7: {
                Type_Custom* t = (&((tp)->_7));
                break;
            }
            case 8: {
                Type_Unknown* t = (&((tp)->_8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "codegen.lace", 1129);
                break;
            }
            }
        }
        return false;
    }
void collect_access_steps(Expression* rhs, bool deref, bool checked, Token* tok, Type* pointee, bool raw, Access_Step* steps)
    {
        if ((rhs == 0))
        {
            return;        }
        switch(rhs[0]._tag) {
        case 0: {
            Binary_Node* r = (&((rhs[0])._0));
            if (((r)->op == OP_ACCESS))
            {
                Access_Step step = (Access_Step){(r)->lhs,deref,checked,tok,pointee,raw};
                array_append((steps), (step));
                collect_access_steps((r)->rhs, (r)->needs_ptr_deref, (r)->deref_checked, (r)->token, (r)->deref_pointee, (r)->deref_raw, steps);
                return;            }
            break;
        }
        case 1: {
            Number_Node* r = (&((rhs[0])._1));
            break;
        }
        case 2: {
            Variable_Node* r = (&((rhs[0])._2));
            break;
        }
        case 3: {
            Call_Node* r = (&((rhs[0])._3));
            break;
        }
        case 4: {
            String_Literal* r = (&((rhs[0])._4));
            break;
        }
        case 5: {
            Unary_Node* r = (&((rhs[0])._5));
            break;
        }
        case 6: {
            Struct_Init_Node* r = (&((rhs[0])._6));
            break;
        }
        case 7: {
            Array_Literal* r = (&((rhs[0])._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1153);
            break;
        }
        }
        Access_Step step = (Access_Step){rhs,deref,checked,tok,pointee,raw};
        array_append((steps), (step));
    }
void emit_access_prefix(Generator* g, Expression* base, Access_Step* steps, int count)
    {
        if ((count <= 0))
        {
            walk_expression(g, base);
            return;        }
        Access_Step step = (*__lace_dyn_addr(steps, __lace_sub((int)(count), (int)(1), "codegen.lace", 1179), "codegen.lace", 1179));
        if ((step).deref)
        {
            if ((step).raw)
            {
                sb_push_str((g)->output, s1401);
                emit_access_prefix(g, base, steps, __lace_sub((int)(count), (int)(1), "codegen.lace", 1183));
                sb_push_str((g)->output, s1402);
            }
            else
            {
                string pointee_c = s1403;
                if (((step).pointee != 0))
                {
                    (pointee_c = get_c_type((step).pointee[0], false));
                }
                sb_push_str((g)->output, s1404);
                sb_push_str((g)->output, pointee_c);
                sb_push_str((g)->output, s1405);
                if ((step).checked)
                {
                    sb_push_str((g)->output, s1406);
                    emit_access_prefix(g, base, steps, __lace_sub((int)(count), (int)(1), "codegen.lace", 1195));
                    emit_check_loc(g, (step).token);
                    sb_push_str((g)->output, s1407);
                }
                else
                {
                    sb_push_str((g)->output, s1408);
                    emit_access_prefix(g, base, steps, __lace_sub((int)(count), (int)(1), "codegen.lace", 1200));
                    sb_push_str((g)->output, s1409);
                }
            }
        }
        else
        {
            sb_push_str((g)->output, s1410);
            emit_access_prefix(g, base, steps, __lace_sub((int)(count), (int)(1), "codegen.lace", 1206));
            sb_push_str((g)->output, s1411);
        }
        walk_expression(g, (step).selector);
    }
bool is_target_raw_pointer_type(Type t)
    {
        switch(t._tag) {
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            return (tt)->is_raw;
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            return ((tt)->kind == TYPE_VOID_PTR);
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)._5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1213);
            break;
        }
        }
        return false;
    }
bool expr_is_zero_number(Expression* expr)
    {
        if ((expr == 0))
        {
            return false;
        }
        switch(expr[0]._tag) {
        case 1: {
            Number_Node* e = (&((expr[0])._1));
            return ((e)->val == 0);
            break;
        }
        case 0: {
            Binary_Node* e = (&((expr[0])._0));
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr[0])._2));
            break;
        }
        case 3: {
            Call_Node* e = (&((expr[0])._3));
            break;
        }
        case 4: {
            String_Literal* e = (&((expr[0])._4));
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr[0])._5));
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr[0])._6));
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr[0])._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1229);
            break;
        }
        }
        return false;
    }
bool type_is_safe_pointer_cg(Type t)
    {
        switch(t._tag) {
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            return !(tt)->is_raw;
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)._5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            if ((tt)->resolved)
            {
                return type_is_safe_pointer_cg((tt)->type_[0]);
            }
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1243);
            break;
        }
        }
        return false;
    }
void walk_expression(Generator* g, Expression* expr_)
    {
        Expression* expr = expr_;
        switch(((Expression*)(expr))->_tag) {
        case 0: {
            Binary_Node* e = (&((expr)->_0));
            if (((e)->op == OP_ACCESS))
            {
                Access_Step* steps = array_new(Access_Step);
                collect_access_steps((e)->rhs, (e)->needs_ptr_deref, (e)->deref_checked, (e)->token, (e)->deref_pointee, (e)->deref_raw, steps);
                emit_access_prefix(g, (e)->lhs, steps, array_size(steps));
                return;            }
            if ((((e)->ptr_cmp != 0) && (((e)->op == OP_EQUAL) || ((e)->op == OP_NOT_EQUAL))))
            {
                bool not_neg = ((e)->op == OP_NOT_EQUAL);
                if (not_neg)
                {
                    sb_push_str((g)->output, s1412);
                }
                if (((e)->ptr_cmp == 1))
                {
                    sb_push_str((g)->output, s1413);
                    walk_expression(g, (e)->lhs);
                    sb_push((g)->output, 41);
                }
                else
if (((e)->ptr_cmp == 2))
                {
                    sb_push_str((g)->output, s1414);
                    walk_expression(g, (e)->rhs);
                    sb_push((g)->output, 41);
                }
                else
                {
                    sb_push_str((g)->output, s1415);
                    walk_expression(g, (e)->lhs);
                    sb_push_str((g)->output, s1416);
                    walk_expression(g, (e)->rhs);
                    sb_push((g)->output, 41);
                }
                if (not_neg)
                {
                    sb_push((g)->output, 41);
                }
                return;            }
            if ((e)->ptr_nil)
            {
                sb_push_str((g)->output, s1417);
                walk_expression(g, (e)->lhs);
                sb_push_str((g)->output, s1418);
                return;            }
            if (((e)->ptr_arith != 0))
            {
                string ptr_c = s1419;
                if (((e)->deref_pointee != 0))
                {
                    (ptr_c = get_c_type((e)->deref_pointee[0], false));
                }
                if (((e)->ptr_arith == 1))
                {
                    sb_push_str((g)->output, s1420);
                    sb_push_str((g)->output, ptr_c);
                    sb_push_str((g)->output, s1421);
                    walk_expression(g, (e)->lhs);
                    sb_push_str((g)->output, s1422);
                    walk_expression(g, (e)->rhs);
                    sb_push_str((g)->output, s1423);
                }
                else
if (((e)->ptr_arith == 2))
                {
                    sb_push_str((g)->output, s1424);
                    sb_push_str((g)->output, ptr_c);
                    sb_push_str((g)->output, s1425);
                    walk_expression(g, (e)->rhs);
                    sb_push_str((g)->output, s1426);
                    walk_expression(g, (e)->lhs);
                    sb_push_str((g)->output, s1427);
                }
                else
if (((e)->ptr_arith == 3))
                {
                    sb_push_str((g)->output, s1428);
                    sb_push_str((g)->output, ptr_c);
                    sb_push_str((g)->output, s1429);
                    walk_expression(g, (e)->lhs);
                    sb_push_str((g)->output, s1430);
                    walk_expression(g, (e)->rhs);
                    sb_push_str((g)->output, s1431);
                }
                else
                {
                    sb_push_str((g)->output, s1432);
                    walk_expression(g, (e)->lhs);
                    sb_push_str((g)->output, s1433);
                    walk_expression(g, (e)->rhs);
                    sb_push_str((g)->output, s1434);
                    sb_push_str((g)->output, ptr_c);
                    sb_push_str((g)->output, s1435);
                }
                return;            }
            if (((e)->arith_kind != 0))
            {
                if ((((e)->arith_kind == 1) && (((e)->arith_bits == 64) && (((e)->op != OP_ADD_ASSIGN) && ((e)->op != OP_SUB_ASSIGN)))))
                {
                    long folded = 0;
                    if (eval_const_i64_expr(expr, (e)->token, (&(folded))))
                    {
                        sb_push_str((g)->output, itostr(folded));
                        return;                    }
                }
                string macro_name = s1436;
                if (((e)->op == OP_ADD))
                {
                    (macro_name = s1437);
                }
                else
if (((e)->op == OP_SUB))
                {
                    (macro_name = s1438);
                }
                else
if (((e)->op == OP_MUL))
                {
                    (macro_name = s1439);
                }
                else
if (((e)->op == OP_DIV))
                {
                    if (((e)->arith_kind == 1))
                    {
                        (macro_name = s1440);
                    }
                    else
                    {
                        (macro_name = s1441);
                    }
                }
                else
if (((e)->op == OP_MOD))
                {
                    if (((e)->arith_kind == 1))
                    {
                        (macro_name = s1442);
                    }
                    else
                    {
                        (macro_name = s1443);
                    }
                }
                else
if (((e)->op == OP_LEFT_SHIFT))
                {
                    if (((e)->arith_kind == 1))
                    {
                        (macro_name = s1444);
                    }
                    else
                    {
                        (macro_name = s1445);
                    }
                }
                else
if (((e)->op == OP_RIGHT_SHIFT))
                {
                    (macro_name = s1446);
                }
                else
if ((((e)->op == OP_ADD_ASSIGN) || ((e)->op == OP_SUB_ASSIGN)))
                {
                    if (((e)->op == OP_ADD_ASSIGN))
                    {
                        (macro_name = s1447);
                    }
                    else
                    {
                        (macro_name = s1448);
                    }
                    sb_push((g)->output, 40);
                    walk_expression(g, (e)->lhs);
                    sb_push_str((g)->output, s1449);
                    sb_push_str((g)->output, macro_name);
                    sb_push((g)->output, 40);
                    string cast_name = arith_c_type_name((e)->arith_kind, (e)->arith_bits);
                    walk_casted_operand(g, (e)->lhs, cast_name);
                    sb_push_str((g)->output, s1450);
                    walk_casted_operand(g, (e)->rhs, cast_name);
                    emit_check_loc(g, (e)->token);
                    sb_push_str((g)->output, s1451);
                    return;                }
                if (((macro_name).length > 0))
                {
                    sb_push_str((g)->output, macro_name);
                    sb_push((g)->output, 40);
                    string cast_name2 = arith_c_type_name((e)->arith_kind, (e)->arith_bits);
                    walk_casted_operand(g, (e)->lhs, cast_name2);
                    sb_push_str((g)->output, s1452);
                    walk_casted_operand(g, (e)->rhs, cast_name2);
                    if ((((e)->op == OP_LEFT_SHIFT) || ((e)->op == OP_RIGHT_SHIFT)))
                    {
                        sb_push_str((g)->output, s1453);
                        sb_push_int((g)->output, (e)->arith_bits);
                    }
                    emit_check_loc(g, (e)->token);
                    sb_push((g)->output, 41);
                    return;                }
            }
            sb_push_str((g)->output, s1454);
            walk_expression(g, (e)->lhs);
            if (((e)->op == OP_ADD))
            {
                sb_push_str((g)->output, s1455);
            }
            else
if (((e)->op == OP_SUB))
            {
                sb_push_str((g)->output, s1456);
            }
            else
if (((e)->op == OP_MUL))
            {
                sb_push_str((g)->output, s1457);
            }
            else
if (((e)->op == OP_DIV))
            {
                sb_push_str((g)->output, s1458);
            }
            else
if (((e)->op == OP_OR))
            {
                sb_push_str((g)->output, s1459);
            }
            else
if (((e)->op == OP_LOGICAL_OR))
            {
                sb_push_str((g)->output, s1460);
            }
            else
if (((e)->op == OP_LOGICAL_AND))
            {
                sb_push_str((g)->output, s1461);
            }
            else
if (((e)->op == OP_GT))
            {
                sb_push_str((g)->output, s1462);
            }
            else
if (((e)->op == OP_GTE))
            {
                sb_push_str((g)->output, s1463);
            }
            else
if (((e)->op == OP_LT))
            {
                sb_push_str((g)->output, s1464);
            }
            else
if (((e)->op == OP_LTE))
            {
                sb_push_str((g)->output, s1465);
            }
            else
if (((e)->op == OP_EQUAL))
            {
                sb_push_str((g)->output, s1466);
            }
            else
if (((e)->op == OP_NOT_EQUAL))
            {
                sb_push_str((g)->output, s1467);
            }
            else
if (((e)->op == OP_REFERENCE))
            {
                sb_push_str((g)->output, s1468);
            }
            else
if (((e)->op == OP_ASSIGN))
            {
                sb_push_str((g)->output, s1469);
            }
            else
if (((e)->op == OP_ACCESS))
            {
                if ((e)->needs_ptr_deref)
                {
                    sb_push_str((g)->output, s1470);
                }
                else
                {
                    sb_push_str((g)->output, s1471);
                }
            }
            else
if (((e)->op == OP_ARRAY_INDEX))
            {
                unreachable(s1472, s1473, 1451);
            }
            else
if (((e)->op == OP_NOT))
            {
                unreachable(s1474, s1475, 1453);
            }
            else
if (((e)->op == OP_AND))
            {
                unreachable(s1476, s1477, 1455);
            }
            else
if (((e)->op == OP_LEFT_SHIFT))
            {
                sb_push_str((g)->output, s1478);
            }
            else
if (((e)->op == OP_RIGHT_SHIFT))
            {
                sb_push_str((g)->output, s1479);
            }
            else
if (((e)->op == OP_BITWISE_XOR))
            {
                sb_push_str((g)->output, s1480);
            }
            else
if (((e)->op == OP_ADD_ASSIGN))
            {
                sb_push_str((g)->output, s1481);
            }
            else
if (((e)->op == OP_SUB_ASSIGN))
            {
                sb_push_str((g)->output, s1482);
            }
            else
if (((e)->op == OP_MOD))
            {
                sb_push_str((g)->output, s1483);
            }
            else
            {
                panic(s1484, s1485, 1469);
            }
            walk_expression(g, (e)->rhs);
            sb_push_str((g)->output, s1486);
            break;
        }
        case 1: {
            Number_Node* e = (&((expr)->_1));
            sb_push_str((g)->output, itostr((e)->val));
            break;
        }
        case 2: {
            Variable_Node* e = (&((expr)->_2));
            Token* token = (e)->symbol;
            string str = (token)->tok;
            sb_push_str((g)->output, str);
            break;
        }
        case 3: {
            Call_Node* e = (&((expr)->_3));
            Token* token = (e)->name;
            string str = (token)->tok;
            if (((e)->new_name != 0))
            {
                (str = (e)->new_name[0]);
            }
            if (((g)->in_variadic_proc && (strcmp(str, s1487) && (array_size((e)->args) == 1))))
            {
                Expression* first_arg = (&((e)->args[0]));
                switch(((Expression*)(first_arg))->_tag) {
                case 2: {
                    Variable_Node* fa = (&((first_arg)->_2));
                    Token* sym_tok = (fa)->symbol;
                    if (strcmp((sym_tok)->tok, (g)->variadic_param_name))
                    {
                        sb_push_str((g)->output, s1488);
                        sb_push_str((g)->output, (g)->variadic_param_name);
                        return;                    }
                    break;
                }
                case 0: {
                    Binary_Node* fa = (&((first_arg)->_0));
                    break;
                }
                case 1: {
                    Number_Node* fa = (&((first_arg)->_1));
                    break;
                }
                case 3: {
                    Call_Node* fa = (&((first_arg)->_3));
                    break;
                }
                case 4: {
                    String_Literal* fa = (&((first_arg)->_4));
                    break;
                }
                case 5: {
                    Unary_Node* fa = (&((first_arg)->_5));
                    break;
                }
                case 6: {
                    Struct_Init_Node* fa = (&((first_arg)->_6));
                    break;
                }
                case 7: {
                    Array_Literal* fa = (&((first_arg)->_7));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "codegen.lace", 1490);
                    break;
                }
                }
            }
            if ((strcmp(str, s1489) && (array_size((e)->args) == 1)))
            {
                sb_push_str((g)->output, s1490);
                walk_expression(g, (&((e)->args[0])));
                emit_check_loc(g, token);
                sb_push((g)->output, 41);
                return;            }
            bool wrap_macro_args = false;
            if ((strcmp(str, s1491) || strcmp(str, s1492)))
            {
                (wrap_macro_args = true);
            }
            sb_push_str((g)->output, str);
            sb_push_str((g)->output, s1493);
            if (((e)->variadic_choice_name != 0))
            {
                Token* choice_tok = (e)->variadic_choice_name;
                string choice_name = (choice_tok)->tok;
                int fixed_count = (e)->variadic_fixed_count;
                int total_count = array_size((e)->args);
                for(int i = 0;
(i < fixed_count);(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1526)))
                {
                    walk_expression(g, (&((e)->args[i])));
                    sb_push_str((g)->output, s1494);
                }
                if ((total_count > fixed_count))
                {
                    sb_push_str((g)->output, s1495);
                    sb_push_str((g)->output, choice_name);
                    sb_push_str((g)->output, s1496);
                    for(int i = fixed_count;
(i < total_count);(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1534)))
                    {
                        int tag_i = (e)->variadic_tags[__lace_sub((int)(i), (int)(fixed_count), "codegen.lace", 1535)];
                        sb_push_str((g)->output, s1497);
                        sb_push_str((g)->output, choice_name);
                        sb_push_str((g)->output, s1498);
                        sb_push_int((g)->output, tag_i);
                        sb_push_str((g)->output, s1499);
                        sb_push_int((g)->output, tag_i);
                        sb_push_str((g)->output, s1500);
                        walk_expression(g, (&((e)->args[i])));
                        sb_push_str((g)->output, s1501);
                        if ((i != __lace_sub((int)(total_count), (int)(1), "codegen.lace", 1545)))
                        {
                            sb_push_str((g)->output, s1502);
                        }
                    }
                    sb_push_str((g)->output, s1503);
                    sb_push_int((g)->output, __lace_sub((int)(total_count), (int)(fixed_count), "codegen.lace", 1550));
                }
                else
                {
                    sb_push_str((g)->output, s1504);
                    sb_push_str((g)->output, choice_name);
                    sb_push_str((g)->output, s1505);
                }
            }
            else
            {
                for(int i = 0;
(i < array_size((e)->args));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1557)))
                {
                    int conv = 0;
                    if ((i < array_size((e)->arg_conv)))
                    {
                        (conv = (e)->arg_conv[i]);
                    }
                    if ((conv == 1))
                    {
                        sb_push_str((g)->output, s1506);
                        walk_expression(g, (&((e)->args[i])));
                        sb_push((g)->output, 41);
                    }
                    else
if ((conv == 2))
                    {
                        sb_push_str((g)->output, s1507);
                    }
                    else
                    {
                        if (wrap_macro_args)
                        {
                            sb_push((g)->output, 40);
                        }
                        walk_expression(g, (&((e)->args[i])));
                        if (wrap_macro_args)
                        {
                            sb_push((g)->output, 41);
                        }
                    }
                    if ((i != __lace_sub((int)(array_size((e)->args)), (int)(1), "codegen.lace", 1577)))
                    {
                        sb_push_str((g)->output, s1508);
                    }
                }
            }
            sb_push_str((g)->output, s1509);
            break;
        }
        case 4: {
            String_Literal* e = (&((expr)->_4));
            string string_literal = (e)->str;
            sb_push((g)->output, 115);
            string index = itostr((e)->index);
            sb_push_str((g)->output, index);
            break;
        }
        case 5: {
            Unary_Node* e = (&((expr)->_5));
            if (((e)->op == OP_NEG))
            {
                if (((e)->arith_kind != 0))
                {
                    sb_push_str((g)->output, s1510);
                    string cast_name3 = arith_c_type_name((e)->arith_kind, (e)->arith_bits);
                    walk_casted_operand(g, (e)->base, cast_name3);
                    emit_check_loc(g, (e)->token);
                    sb_push((g)->output, 41);
                    return;                }
                sb_push((g)->output, 45);
            }
            else
if (((e)->op == OP_BITWISE_XOR))
            {
                sb_push_str((g)->output, s1511);
            }
            else
if (((e)->op == OP_AND))
            {
                sb_push_str((g)->output, s1512);
            }
            else
if (((e)->op == OP_NOT))
            {
                sb_push_str((g)->output, s1513);
            }
            else
if (((e)->op == OP_BITWISE_NOT))
            {
                sb_push_str((g)->output, s1514);
            }
            else
if (((e)->op == OP_REFERENCE))
            {
                if ((e)->ref_raw)
                {
                    sb_push_str((g)->output, s1515);
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1516);
                }
                else
                {
                    sb_push_str((g)->output, s1517);
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1518);
                    if (((e)->ref_scope_id == 0))
                    {
                        sb_push_str((g)->output, s1519);
                    }
                    else
                    {
                        sb_push_str((g)->output, s1520);
                        sb_push_int((g)->output, (e)->ref_scope_id);
                    }
                    sb_push_str((g)->output, s1521);
                }
                return;            }
            else
if (((e)->op == OP_ARRAY_INDEX))
            {
                if ((((e)->index_check_kind == 3) && !(e)->deref_raw))
                {
                    string ptr_c = s1522;
                    if (((e)->deref_pointee != 0))
                    {
                        (ptr_c = get_c_type((e)->deref_pointee[0], false));
                    }
                    sb_push_str((g)->output, s1523);
                    sb_push_str((g)->output, ptr_c);
                    sb_push_str((g)->output, s1524);
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1525);
                    walk_expression(g, (e)->expr);
                    sb_push_str((g)->output, s1526);
                    return;                }
                if ((((e)->index_check_kind == 1) && const_index_in_bounds((e)->expr, (e)->index_bound_expr)))
                {
                }
                else
if ((((e)->index_check_kind == 2) && !is_variadic_var_expr(g, (e)->base)))
                {
                    sb_push_str((g)->output, s1527);
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1528);
                    walk_expression(g, (e)->expr);
                    emit_check_loc(g, (e)->token);
                    sb_push_str((g)->output, s1529);
                    return;                }
                else
if ((((e)->index_check_kind == 1) || ((e)->index_check_kind == 2)))
                {
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1530);
                    walk_expression(g, (e)->expr);
                    sb_push_str((g)->output, s1531);
                    if (((e)->index_check_kind == 1))
                    {
                        if (((e)->index_bound_expr != 0))
                        {
                            walk_expression(g, (e)->index_bound_expr);
                        }
                        else
                        {
                            sb_push_str((g)->output, s1532);
                        }
                    }
                    else
                    {
                        if (is_variadic_var_expr(g, (e)->base))
                        {
                            sb_push_str((g)->output, s1533);
                            sb_push_str((g)->output, (g)->variadic_param_name);
                        }
                        else
                        {
                            sb_push_str((g)->output, s1534);
                            walk_expression(g, (e)->base);
                            sb_push((g)->output, 41);
                        }
                    }
                    emit_check_loc(g, (e)->token);
                    sb_push_str((g)->output, s1535);
                    return;                }
                walk_expression(g, (e)->base);
                sb_push_str((g)->output, s1536);
                walk_expression(g, (e)->expr);
                sb_push_str((g)->output, s1537);
                return;            }
            else
if (((e)->op == OP_NEW))
            {
                Type target = (e)->cast_to[0];
                string ctype = get_c_type(target, false);
                sb_push_str((g)->output, s1538);
                sb_push_str((g)->output, ctype);
                sb_push_str((g)->output, s1539);
                if (((e)->token != 0))
                {
                    emit_c_string(g, ((e)->token)->filename);
                    sb_push_str((g)->output, s1540);
                    sb_push_int((g)->output, ((e)->token)->y);
                }
                else
                {
                    sb_push_str((g)->output, s1541);
                }
                sb_push_str((g)->output, s1542);
                sb_push_str((g)->output, ctype);
                sb_push_str((g)->output, s1543);
                sb_push_str((g)->output, ctype);
                sb_push_str((g)->output, s1544);
                append_zero_init_expr(g, target);
                sb_push_str((g)->output, s1545);
                return;            }
            else
if (((e)->op == OP_DEREF))
            {
                string ptr_c = s1546;
                if (((e)->deref_pointee != 0))
                {
                    (ptr_c = get_c_type((e)->deref_pointee[0], false));
                }
                if ((e)->deref_raw)
                {
                    sb_push_str((g)->output, s1547);
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1548);
                }
                else
if ((e)->deref_checked)
                {
                    sb_push_str((g)->output, s1549);
                    sb_push_str((g)->output, ptr_c);
                    sb_push_str((g)->output, s1550);
                    walk_expression(g, (e)->base);
                    emit_check_loc(g, (e)->token);
                    sb_push_str((g)->output, s1551);
                }
                else
                {
                    sb_push_str((g)->output, s1552);
                    sb_push_str((g)->output, ptr_c);
                    sb_push_str((g)->output, s1553);
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1554);
                }
                return;            }
            else
if (((e)->op == OP_CAST))
            {
                string cast_to = get_c_type((e)->cast_to[0], false);
                if (((e)->arith_kind != 0))
                {
                    int target_kind = cast_target_kind((e)->cast_to[0]);
                    int target_bits = cast_target_bits((e)->cast_to[0]);
                    if (((target_kind == (e)->arith_kind) && (target_bits == (e)->arith_bits)))
                    {
                        sb_push((g)->output, 40);
                        sb_push_str((g)->output, cast_to);
                        sb_push_str((g)->output, s1555);
                        walk_expression(g, (e)->base);
                        sb_push((g)->output, 41);
                        return;                    }
                    if (const_int_literal_expr((e)->base))
                    {
                        sb_push((g)->output, 40);
                        sb_push_str((g)->output, cast_to);
                        sb_push_str((g)->output, s1556);
                        walk_expression(g, (e)->base);
                        sb_push((g)->output, 41);
                        return;                    }
                    string max_lit = cast_max_literal(target_kind, target_bits);
                    sb_push((g)->output, 40);
                    sb_push_str((g)->output, cast_to);
                    sb_push_str((g)->output, s1557);
                    if (((e)->arith_kind == 1))
                    {
                        if ((target_kind == 1))
                        {
                            sb_push_str((g)->output, s1558);
                            walk_expression(g, (e)->base);
                            sb_push_str((g)->output, s1559);
                            sb_push_str((g)->output, cast_min_literal(target_kind, target_bits));
                            sb_push_str((g)->output, s1560);
                            sb_push_str((g)->output, max_lit);
                        }
                        else
                        {
                            sb_push_str((g)->output, s1561);
                            walk_expression(g, (e)->base);
                            sb_push_str((g)->output, s1562);
                            sb_push_str((g)->output, max_lit);
                        }
                    }
                    else
                    {
                        sb_push_str((g)->output, s1563);
                        walk_expression(g, (e)->base);
                        sb_push_str((g)->output, s1564);
                        sb_push_str((g)->output, max_lit);
                    }
                    emit_check_loc(g, (e)->token);
                    sb_push_str((g)->output, s1565);
                    return;                }
                if (((e)->index_check_kind == 1))
                {
                    sb_push_str((g)->output, s1566);
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1567);
                    return;                }
                else
if (((e)->index_check_kind == 2))
                {
                    sb_push_str((g)->output, s1568);
                    walk_expression(g, (e)->base);
                    sb_push_str((g)->output, s1569);
                    return;                }
                else
if (((e)->index_check_kind == 3))
                {
                    if (is_target_raw_pointer_type((e)->cast_to[0]))
                    {
                        sb_push_str((g)->output, s1570);
                        sb_push_str((g)->output, cast_to);
                        sb_push_str((g)->output, s1571);
                        walk_expression(g, (e)->base);
                        sb_push((g)->output, 41);
                    }
                    else
                    {
                        sb_push((g)->output, 40);
                        sb_push_str((g)->output, cast_to);
                        sb_push_str((g)->output, s1572);
                        walk_expression(g, (e)->base);
                        sb_push((g)->output, 41);
                    }
                    return;                }
                sb_push((g)->output, 40);
                sb_push_str((g)->output, cast_to);
                sb_push_str((g)->output, s1573);
                walk_expression(g, (e)->base);
                sb_push((g)->output, 41);
                return;            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 2, ._2 = (e)->op}}, 1);
                panic(s1574, s1575, 1812);
            }
            walk_expression(g, (e)->base);
            break;
        }
        case 6: {
            Struct_Init_Node* e = (&((expr)->_6));
            Token* init_name = (e)->name;
            sb_push((g)->output, 40);
            sb_push_str((g)->output, (init_name)->tok);
            sb_push((g)->output, 41);
            if ((e)->is_choice)
            {
                sb_push((g)->output, 123);
                assert((array_size((e)->exprs) == 1), s1576, s1577, 1823);
                sb_push_str((g)->output, s1578);
                sb_push_int((g)->output, (e)->tag);
                sb_push((g)->output, 44);
                sb_push_str((g)->output, s1579);
                sb_push_int((g)->output, (e)->tag);
                sb_push((g)->output, 61);
                walk_expression(g, (&((e)->exprs[0])));
                sb_push((g)->output, 125);
            }
            else
            {
                Field* fields = array_new(Field);
                bool have_fields = false;
                Type* def = find_type_def_by_name(g, (e)->name);
                if ((def != 0))
                {
                    switch(def[0]._tag) {
                    case 6: {
                        Type_Custom_Decl* d = (&((def[0])._6));
                        (fields = (d)->fields);
                        (have_fields = true);
                        break;
                    }
                    case 0: {
                        Type_Builtin* d = (&((def[0])._0));
                        break;
                    }
                    case 1: {
                        Type_Pointer* d = (&((def[0])._1));
                        break;
                    }
                    case 2: {
                        Type_Proc* d = (&((def[0])._2));
                        break;
                    }
                    case 3: {
                        Type_Array* d = (&((def[0])._3));
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* d = (&((def[0])._4));
                        break;
                    }
                    case 5: {
                        Type_Choice* d = (&((def[0])._5));
                        break;
                    }
                    case 7: {
                        Type_Custom* d = (&((def[0])._7));
                        break;
                    }
                    case 8: {
                        Type_Unknown* d = (&((def[0])._8));
                        break;
                    }
                    default: {
                        __lace_panic("invalid choice tag", "codegen.lace", 1838);
                        break;
                    }
                    }
                }
                int given = array_size((e)->exprs);
                int total = given;
                if ((have_fields && (given < array_size(fields))))
                {
                    int last_needed = given;
                    for(int i = given;
(i < array_size(fields));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1857)))
                    {
                        Field f = (*__lace_dyn_addr(fields, i, "codegen.lace", 1858));
                        if (type_contains_choice(g, (f).type_name))
                        {
                            (last_needed = __lace_add((int)(i), (int)(1), "codegen.lace", 1860));
                        }
                    }
                    (total = last_needed);
                }
                sb_push((g)->output, 123);
                for(int i = 0;
(i < total);(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1866)))
                {
                    if ((i < given))
                    {
                        if ((have_fields && ((i < array_size(fields)) && (type_is_safe_pointer_cg(((*__lace_dyn_addr(fields, i, "codegen.lace", 1868))).type_name) && expr_is_zero_number((&((e)->exprs[i])))))))
                        {
                            sb_push_str((g)->output, s1580);
                        }
                        else
                        {
                            walk_expression(g, (&((e)->exprs[i])));
                        }
                    }
                    else
                    {
                        Field f = (*__lace_dyn_addr(fields, i, "codegen.lace", 1874));
                        append_zero_init_expr(g, (f).type_name);
                    }
                    if ((i != __lace_sub((int)(total), (int)(1), "codegen.lace", 1877)))
                    {
                        sb_push((g)->output, 44);
                    }
                }
                sb_push((g)->output, 125);
            }
            break;
        }
        case 7: {
            Array_Literal* e = (&((expr)->_7));
            sb_push((g)->output, 123);
            for(int i = 0;
(i < array_size((e)->elements));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1887)))
            {
                walk_expression(g, (&((e)->elements[i])));
                if ((i != __lace_sub((int)(array_size((e)->elements)), (int)(1), "codegen.lace", 1889)))
                {
                    sb_push((g)->output, 44);
                }
            }
            sb_push((g)->output, 125);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1263);
            break;
        }
        }
    }
Type* find_type_def_by_name(Generator* g, Token* name_tok)
    {
        string name = (name_tok)->tok;
        for(int i = 0;
(i < array_size((g)->types));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1900)))
        {
            Type* tp = (&((g)->types[i]));
            switch(tp[0]._tag) {
            case 6: {
                Type_Custom_Decl* t = (&((tp[0])._6));
                Token* cn = (t)->name;
                if (strcmp((cn)->tok, name))
                {
                    return tp;
                }
                break;
            }
            case 5: {
                Type_Choice* t = (&((tp[0])._5));
                Token* cn = (t)->name;
                if (strcmp((cn)->tok, name))
                {
                    return tp;
                }
                break;
            }
            case 0: {
                Type_Builtin* t = (&((tp[0])._0));
                break;
            }
            case 1: {
                Type_Pointer* t = (&((tp[0])._1));
                break;
            }
            case 2: {
                Type_Proc* t = (&((tp[0])._2));
                break;
            }
            case 3: {
                Type_Array* t = (&((tp[0])._3));
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = (&((tp[0])._4));
                break;
            }
            case 7: {
                Type_Custom* t = (&((tp[0])._7));
                break;
            }
            case 8: {
                Type_Unknown* t = (&((tp[0])._8));
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "codegen.lace", 1902);
                break;
            }
            }
        }
        return 0;
    }
bool type_contains_choice(Generator* g, Type t)
    {
        switch(t._tag) {
        case 5: {
            Type_Choice* tt = (&((t)._5));
            return true;
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            Type* def = find_type_def_by_name(g, (tt)->name);
            if ((def != 0))
            {
                switch(def[0]._tag) {
                case 5: {
                    Type_Choice* d = (&((def[0])._5));
                    return true;
                    break;
                }
                case 6: {
                    Type_Custom_Decl* d = (&((def[0])._6));
                    Field* fields = (d)->fields;
                    for(int i = 0;
(i < array_size(fields));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 1937)))
                    {
                        Field f = (*__lace_dyn_addr(fields, i, "codegen.lace", 1938));
                        if (type_contains_choice(g, (f).type_name))
                        {
                            return true;
                        }
                    }
                    break;
                }
                case 0: {
                    Type_Builtin* d = (&((def[0])._0));
                    break;
                }
                case 1: {
                    Type_Pointer* d = (&((def[0])._1));
                    break;
                }
                case 2: {
                    Type_Proc* d = (&((def[0])._2));
                    break;
                }
                case 3: {
                    Type_Array* d = (&((def[0])._3));
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* d = (&((def[0])._4));
                    break;
                }
                case 7: {
                    Type_Custom* d = (&((def[0])._7));
                    break;
                }
                case 8: {
                    Type_Unknown* d = (&((def[0])._8));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "codegen.lace", 1933);
                    break;
                }
                }
            }
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            return type_contains_choice(g, (tt)->array_type[0]);
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            if ((tt)->resolved)
            {
                return type_contains_choice(g, (tt)->type_[0]);
            }
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1928);
            break;
        }
        }
        return false;
    }
void append_zero_init_expr(Generator* g, Type t)
    {
        switch(t._tag) {
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            if (((tt)->kind == TYPE_STRING))
            {
                sb_push_str((g)->output, s1581);
            }
            else
            {
                sb_push((g)->output, 48);
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            if ((tt)->is_raw)
            {
                sb_push((g)->output, 48);
            }
            else
            {
                sb_push_str((g)->output, s1582);
            }
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)._5));
            sb_push_str((g)->output, s1583);
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            Type* def = find_type_def_by_name(g, (tt)->name);
            if ((def != 0))
            {
                switch(def[0]._tag) {
                case 5: {
                    Type_Choice* d = (&((def[0])._5));
                    sb_push_str((g)->output, s1584);
                    break;
                }
                case 6: {
                    Type_Custom_Decl* d = (&((def[0])._6));
                    if (type_contains_choice(g, t))
                    {
                        sb_push_str((g)->output, s1585);
                        bool first = true;
                        Field* fields = (d)->fields;
                        for(int i = 0;
(i < array_size(fields));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 2002)))
                        {
                            Field f = (*__lace_dyn_addr(fields, i, "codegen.lace", 2003));
                            if (type_contains_choice(g, (f).type_name))
                            {
                                if (!first)
                                {
                                    sb_push_str((g)->output, s1586);
                                }
                                Token* fname = (f).name;
                                sb_push_str((g)->output, s1587);
                                sb_push_str((g)->output, (fname)->tok);
                                sb_push_str((g)->output, s1588);
                                append_zero_init_expr(g, (f).type_name);
                                (first = false);
                            }
                        }
                        sb_push_str((g)->output, s1589);
                    }
                    else
                    {
                        sb_push_str((g)->output, s1590);
                    }
                    break;
                }
                case 0: {
                    Type_Builtin* d = (&((def[0])._0));
                    break;
                }
                case 1: {
                    Type_Pointer* d = (&((def[0])._1));
                    break;
                }
                case 2: {
                    Type_Proc* d = (&((def[0])._2));
                    break;
                }
                case 3: {
                    Type_Array* d = (&((def[0])._3));
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* d = (&((def[0])._4));
                    break;
                }
                case 7: {
                    Type_Custom* d = (&((def[0])._7));
                    break;
                }
                case 8: {
                    Type_Unknown* d = (&((def[0])._8));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "codegen.lace", 1993);
                    break;
                }
                }
            }
            else
            {
                sb_push_str((g)->output, s1591);
            }
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            if (type_contains_choice(g, t))
            {
                bool expanded = false;
                switch(((Expression*)((tt)->size))->_tag) {
                case 1: {
                    Number_Node* sz = (&(((tt)->size)->_1));
                    unsigned long count = (sz)->val;
                    if ((count == 0))
                    {
                        sb_push_str((g)->output, s1592);
                    }
                    else
                    {
                        sb_push_str((g)->output, s1593);
                        for(unsigned long i = 0;
(i < count);(i = __lace_add((long)(i), (long)(1), "codegen.lace", 2043)))
                        {
                            append_zero_init_expr(g, (tt)->array_type[0]);
                            if ((__lace_add((unsigned long)(i), (unsigned long)(1), "codegen.lace", 2045) < count))
                            {
                                sb_push_str((g)->output, s1594);
                            }
                        }
                        sb_push_str((g)->output, s1595);
                    }
                    (expanded = true);
                    break;
                }
                case 0: {
                    Binary_Node* sz = (&(((tt)->size)->_0));
                    break;
                }
                case 2: {
                    Variable_Node* sz = (&(((tt)->size)->_2));
                    break;
                }
                case 3: {
                    Call_Node* sz = (&(((tt)->size)->_3));
                    break;
                }
                case 4: {
                    String_Literal* sz = (&(((tt)->size)->_4));
                    break;
                }
                case 5: {
                    Unary_Node* sz = (&(((tt)->size)->_5));
                    break;
                }
                case 6: {
                    Struct_Init_Node* sz = (&(((tt)->size)->_6));
                    break;
                }
                case 7: {
                    Array_Literal* sz = (&(((tt)->size)->_7));
                    break;
                }
                default: {
                    __lace_panic("invalid choice tag", "codegen.lace", 2036);
                    break;
                }
                }
                if (!expanded)
                {
                    sb_push_str((g)->output, s1596);
                }
            }
            else
            {
                sb_push_str((g)->output, s1597);
            }
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            sb_push_str((g)->output, s1598);
            break;
        }
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            if ((tt)->resolved)
            {
                append_zero_init_expr(g, (tt)->type_[0]);
            }
            else
            {
                sb_push((g)->output, 48);
            }
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            sb_push_str((g)->output, s1599);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 1972);
            break;
        }
        }
    }
void zero_init_type(Generator* g, Type var_type)
    {
        sb_push_str((g)->output, s1600);
        append_zero_init_expr(g, var_type);
    }
void walk_variable_decl(Generator* g, Variable_Decl_Node* variable_decl)
    {
        Type var_type = (variable_decl)->var_type;
        bool is_arg = (variable_decl)->is_arg;
        bool skip = false;
        bool is_arr = false;
        bool is_type_custom = false;
        bool is_dyn_arr = false;
        Type* dyn_inner_type = 0;
        Expression* size_expr = 0;
        switch(var_type._tag) {
        case 0: {
            Type_Builtin* t = (&((var_type)._0));
            string c_type_str = get_c_type(var_type, false);
            sb_push_str((g)->output, c_type_str);
            sb_push((g)->output, 32);
            break;
        }
        case 1: {
            Type_Pointer* t = (&((var_type)._1));
            string c_type_str = get_c_type(var_type, false);
            sb_push_str((g)->output, c_type_str);
            sb_push((g)->output, 32);
            break;
        }
        case 2: {
            Type_Proc* t = (&((var_type)._2));
            walk_proc(g, t);
            (skip = true);
            break;
        }
        case 3: {
            Type_Array* t = (&((var_type)._3));
            string c_type_str = get_c_type(var_type, false);
            sb_push_str((g)->output, c_type_str);
            sb_push((g)->output, 32);
            (is_arr = true);
            (size_expr = (t)->size);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = (&((var_type)._4));
            string c_type_str = get_c_type(var_type, false);
            sb_push_str((g)->output, c_type_str);
            sb_push((g)->output, 32);
            (is_dyn_arr = true);
            (dyn_inner_type = (t)->array_type);
            break;
        }
        case 5: {
            Type_Choice* t = (&((var_type)._5));
            todo(s1601, s1602, 2133);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = (&((var_type)._6));
            unreachable(s1603, s1604, 2136);
            break;
        }
        case 7: {
            Type_Custom* t = (&((var_type)._7));
            string type_str = get_c_type(var_type, false);
            sb_push_str((g)->output, type_str);
            sb_push((g)->output, 32);
            (is_type_custom = true);
            break;
        }
        case 8: {
            Type_Unknown* t = (&((var_type)._8));
            assert((t)->resolved, s1605, s1606, 2145);
            string c_type_str = get_c_type((t)->type_[0], false);
            sb_push_str((g)->output, c_type_str);
            sb_push((g)->output, 32);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 2102);
            break;
        }
        }
        if (!skip)
        {
            Token* name = (variable_decl)->symbol;
            sb_push_str((g)->output, (name)->tok);
            if (!is_arg)
            {
                if (is_arr)
                {
                    sb_push((g)->output, 91);
                    walk_expression(g, size_expr);
                    sb_push((g)->output, 93);
                }
                if (((variable_decl)->rhs != 0))
                {
                    if ((type_is_safe_pointer_cg(var_type) && expr_is_zero_number((variable_decl)->rhs)))
                    {
                        sb_push_str((g)->output, s1607);
                    }
                    else
                    {
                        sb_push_str((g)->output, s1608);
                        walk_expression(g, (variable_decl)->rhs);
                    }
                }
                else
                {
                    if (is_dyn_arr)
                    {
                        string inner_type_str = get_c_type(dyn_inner_type[0], false);
                        sb_push_str((g)->output, s1609);
                        sb_push_str((g)->output, inner_type_str);
                        sb_push((g)->output, 41);
                    }
                    else
                    {
                        zero_init_type(g, var_type);
                    }
                }
            }
        }
    }
void walk_decl(Generator* g, Decl_Node* decl_)
    {
        Decl_Node* decl = decl_;
        switch(((Decl_Node*)(decl))->_tag) {
        case 0: {
            Variable_Decl_Node* n = (&((decl)->_0));
            walk_variable_decl(g, n);
            Type var_type = (n)->var_type;
            switch(var_type._tag) {
            case 0: {
                Type_Builtin* _n = (&((var_type)._0));
                sb_push_str((g)->output, s1610);
                break;
            }
            case 1: {
                Type_Pointer* _n = (&((var_type)._1));
                sb_push_str((g)->output, s1611);
                break;
            }
            case 2: {
                Type_Proc* _n = (&((var_type)._2));
                break;
            }
            case 3: {
                Type_Array* _n = (&((var_type)._3));
                sb_push_str((g)->output, s1612);
                break;
            }
            case 4: {
                Type_Dynamic_Array* _n = (&((var_type)._4));
                sb_push_str((g)->output, s1613);
                break;
            }
            case 5: {
                Type_Choice* _n = (&((var_type)._5));
                sb_push_str((g)->output, s1614);
                break;
            }
            case 6: {
                Type_Custom_Decl* _n = (&((var_type)._6));
                sb_push_str((g)->output, s1615);
                break;
            }
            case 7: {
                Type_Custom* _n = (&((var_type)._7));
                sb_push_str((g)->output, s1616);
                break;
            }
            case 8: {
                Type_Unknown* _n = (&((var_type)._8));
                sb_push_str((g)->output, s1617);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "codegen.lace", 2191);
                break;
            }
            }
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 2183);
            break;
        }
        }
    }
void walk_if_node(Generator* g, If_Node* if_node)
    {
        if ((if_node)->is_else)
        {
            output_indentations(g);
            sb_push_str((g)->output, s1618);
        }
        if (((if_node)->condition != 0))
        {
            sb_push_str((g)->output, s1619);
            walk_expression(g, (if_node)->condition);
            sb_push_str((g)->output, s1620);
            walk_block(g, (&((if_node)->block)), false);
        }
        else
        {
            assert((if_node)->is_else, s1621, s1622, 2233);
            walk_block(g, (&((if_node)->block)), false);
        }
        if (((if_node)->next != 0))
        {
            walk_if_node(g, (if_node)->next);
        }
    }
void walk_for_node(Generator* g, For_Node* for_node)
    {
        if ((for_node)->is_classic_for)
        {
            sb_push_str((g)->output, s1623);
            assert(((for_node)->init != 0), s1624, s1625, 2244);
            assert(((for_node)->condition != 0), s1626, s1627, 2245);
            assert(((for_node)->post != 0), s1628, s1629, 2246);
            walk_statement(g, (for_node)->init);
            walk_expression(g, (for_node)->condition);
            sb_push_str((g)->output, s1630);
            walk_expression(g, (for_node)->post);
            sb_push_str((g)->output, s1631);
            ((g)->pending_loop_block = true);
            walk_block(g, (&((for_node)->block)), false);
        }
        else
        {
            sb_push_str((g)->output, s1632);
            if (((for_node)->condition == 0))
            {
                sb_push_str((g)->output, s1633);
            }
            else
            {
                walk_expression(g, (for_node)->condition);
            }
            sb_push_str((g)->output, s1634);
            ((g)->pending_loop_block = true);
            walk_block(g, (&((for_node)->block)), false);
        }
    }
void walk_match_node(Generator* g, Match_Node* m)
    {
        Variable_Decl_Node* subject = (m)->subject;
        Token* subject_symbol = (subject)->symbol;
        sb_push_str((g)->output, s1635);
        if ((m)->needs_deref)
        {
            bool raw_match = match_subject_pointer_raw((subject)->var_type);
            Type pointee_type = resolve_match_pointee_type((subject)->var_type);
            string pointee_c = get_c_type(pointee_type, false);
            if (raw_match)
            {
                sb_push_str((g)->output, s1636);
                sb_push_str((g)->output, pointee_c);
                sb_push_str((g)->output, s1637);
                walk_expression(g, (subject)->rhs);
                sb_push_str((g)->output, s1638);
            }
            else
            {
                sb_push_str((g)->output, s1639);
                sb_push_str((g)->output, pointee_c);
                sb_push_str((g)->output, s1640);
                walk_expression(g, (subject)->rhs);
                emit_check_loc(g, (m)->token);
                sb_push_str((g)->output, s1641);
            }
        }
        else
        {
            walk_expression(g, (subject)->rhs);
            sb_push_str((g)->output, s1642);
        }
        for(int i = 0;
(i < array_size((m)->blocks));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 2297)))
        {
            Field* field = (&((m)->fields[i]));
            Token* field_name = (field)->name;
            output_indentations(g);
            sb_push_str((g)->output, s1643);
            sb_push_int((g)->output, (field)->tag);
            sb_push_str((g)->output, s1644);
            walk_block(g, (&((m)->blocks[i])), true);
            ((g)->indentation_level = __lace_add((int)((g)->indentation_level), (int)(1), "codegen.lace", 2306));
            output_indentations(g);
            sb_push_str((g)->output, s1645);
            ((g)->indentation_level = __lace_sub((int)((g)->indentation_level), (int)(1), "codegen.lace", 2309));
            output_indentations(g);
            sb_push_str((g)->output, s1646);
        }
        output_indentations(g);
        sb_push_str((g)->output, s1647);
        ((g)->indentation_level = __lace_add((int)((g)->indentation_level), (int)(1), "codegen.lace", 2315));
        output_indentations(g);
        sb_push_str((g)->output, s1648);
        emit_check_loc(g, (m)->token);
        sb_push_str((g)->output, s1649);
        output_indentations(g);
        sb_push_str((g)->output, s1650);
        ((g)->indentation_level = __lace_sub((int)((g)->indentation_level), (int)(1), "codegen.lace", 2322));
        output_indentations(g);
        sb_push_str((g)->output, s1651);
        output_indentations(g);
        sb_push_str((g)->output, s1652);
    }
void walk_expression_with_block(Generator* g, Expression_Statement_With_Block* expr_block_)
    {
        Expression_Statement_With_Block* expr_block = expr_block_;
        switch(((Expression_Statement_With_Block*)(expr_block))->_tag) {
        case 0: {
            If_Node* e_block = (&((expr_block)->_0));
            walk_if_node(g, e_block);
            break;
        }
        case 1: {
            For_Node* e_block = (&((expr_block)->_1));
            walk_for_node(g, e_block);
            break;
        }
        case 2: {
            Match_Node* e_block = (&((expr_block)->_2));
            walk_match_node(g, e_block);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 2331);
            break;
        }
        }
    }
bool has_active_arena_frame(Generator* g)
    {
        return (array_size((g)->arena_stack) > 0);
    }
void emit_arena_exits_all(Generator* g, bool inline_style)
    {
        for(int fi = __lace_sub((int)(array_size((g)->arena_stack)), (int)(1), "codegen.lace", 2349);
(fi >= 0);(fi = __lace_sub((long)(fi), (long)(1), "codegen.lace", 2349)))
        {
            Arena_Frame frame = (g)->arena_stack[fi];
            if (!inline_style)
            {
                output_indentations(g);
            }
            sb_push_str((g)->output, s1653);
            sb_push_int((g)->output, (frame).arena_id);
            sb_push_str((g)->output, s1654);
            sb_push_int((g)->output, (frame).arena_id);
            sb_push_str((g)->output, s1655);
            if (inline_style)
            {
                sb_push_str((g)->output, s1656);
            }
            else
            {
                sb_push_str((g)->output, s1657);
            }
        }
    }
void emit_arena_exits_loop_exit(Generator* g)
    {
        int loop_idx = __lace_sub((long)(0), (long)(1), "codegen.lace", 2368);
        for(int si = __lace_sub((int)(array_size((g)->scope_stack)), (int)(1), "codegen.lace", 2369);
(si >= 0);(si = __lace_sub((long)(si), (long)(1), "codegen.lace", 2369)))
        {
            Scope_Frame sf = (g)->scope_stack[si];
            if ((sf).is_loop)
            {
                (loop_idx = si);
                break;
            }
        }
        if ((loop_idx < 0))
        {
            return;        }
        for(int fi = __lace_sub((int)(array_size((g)->arena_stack)), (int)(1), "codegen.lace", 2379);
(fi >= 0);(fi = __lace_sub((long)(fi), (long)(1), "codegen.lace", 2379)))
        {
            Arena_Frame frame = (g)->arena_stack[fi];
            if (((frame).scope_depth <= loop_idx))
            {
                break;
            }
            sb_push_str((g)->output, s1658);
            sb_push_int((g)->output, (frame).arena_id);
            sb_push_str((g)->output, s1659);
            sb_push_int((g)->output, (frame).arena_id);
            sb_push_str((g)->output, s1660);
        }
    }
bool has_active_scope_frame(Generator* g)
    {
        return (array_size((g)->scope_stack) > 0);
    }
void emit_scope_exits_all(Generator* g, bool inline_style)
    {
        for(int fi = __lace_sub((int)(array_size((g)->scope_stack)), (int)(1), "codegen.lace", 2397);
(fi >= 0);(fi = __lace_sub((long)(fi), (long)(1), "codegen.lace", 2397)))
        {
            Scope_Frame frame = (g)->scope_stack[fi];
            if (!inline_style)
            {
                output_indentations(g);
            }
            sb_push_str((g)->output, s1661);
            sb_push_int((g)->output, (frame).scope_id);
            sb_push_str((g)->output, s1662);
            if (inline_style)
            {
                sb_push_str((g)->output, s1663);
            }
            else
            {
                sb_push_str((g)->output, s1664);
            }
        }
    }
void emit_scope_exits_loop_exit(Generator* g)
    {
        for(int fi = __lace_sub((int)(array_size((g)->scope_stack)), (int)(1), "codegen.lace", 2414);
(fi >= 0);(fi = __lace_sub((long)(fi), (long)(1), "codegen.lace", 2414)))
        {
            Scope_Frame frame = (g)->scope_stack[fi];
            sb_push_str((g)->output, s1665);
            sb_push_int((g)->output, (frame).scope_id);
            sb_push_str((g)->output, s1666);
            if ((frame).is_loop)
            {
                break;
            }
        }
    }
Type resolve_match_pointee_type(Type t)
    {
        switch(t._tag) {
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            if ((tt)->resolved)
            {
                return resolve_match_pointee_type((tt)->type_[0]);
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            return (tt)->inner[0];
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)._5));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 2426);
            break;
        }
        }
        return t;
    }
bool match_subject_pointer_raw(Type t)
    {
        switch(t._tag) {
        case 8: {
            Type_Unknown* tt = (&((t)._8));
            if ((tt)->resolved)
            {
                return match_subject_pointer_raw((tt)->type_[0]);
            }
            break;
        }
        case 1: {
            Type_Pointer* tt = (&((t)._1));
            return (tt)->is_raw;
            break;
        }
        case 0: {
            Type_Builtin* tt = (&((t)._0));
            return false;
            break;
        }
        case 2: {
            Type_Proc* tt = (&((t)._2));
            return false;
            break;
        }
        case 3: {
            Type_Array* tt = (&((t)._3));
            return false;
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = (&((t)._4));
            return false;
            break;
        }
        case 5: {
            Type_Choice* tt = (&((t)._5));
            return false;
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = (&((t)._6));
            return false;
            break;
        }
        case 7: {
            Type_Custom* tt = (&((t)._7));
            return false;
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 2447);
            break;
        }
        }
        return false;
    }
bool has_active_defer_frame(Generator* g)
    {
        for(int i = 0;
(i < array_size((g)->defer_stack));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 2466)))
        {
            Defer_Frame frame = (g)->defer_stack[i];
            if (((frame).block_id > 0))
            {
                return true;
            }
        }
        return false;
    }
void emit_defer_flag_sets_at(Generator* g, Block_Node* block, int pos, int block_id)
    {
        int* positions = (block)->defer_positions;
        for(int i = 0;
(i < array_size(positions));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 2477)))
        {
            int p_i = (*__lace_dyn_addr(positions, i, "codegen.lace", 2478));
            if ((p_i == pos))
            {
                output_indentations(g);
                sb_push_str((g)->output, s1667);
                sb_push_int((g)->output, block_id);
                sb_push_str((g)->output, s1668);
                sb_push_int((g)->output, i);
                sb_push_str((g)->output, s1669);
            }
        }
    }
void emit_defer_cleanup_block(Generator* g, Block_Node* block, int block_id, bool inline_style)
    {
        Expression* defers = (block)->defers;
        for(int i = __lace_sub((int)(array_size(defers)), (int)(1), "codegen.lace", 2492);
(i >= 0);(i = __lace_sub((long)(i), (long)(1), "codegen.lace", 2492)))
        {
            if (!inline_style)
            {
                output_indentations(g);
            }
            sb_push_str((g)->output, s1670);
            sb_push_int((g)->output, block_id);
            sb_push_str((g)->output, s1671);
            sb_push_int((g)->output, i);
            sb_push_str((g)->output, s1672);
            Expression* defer_expr = (&((*__lace_dyn_addr(defers, i, "codegen.lace", 2501))));
            walk_expression(g, defer_expr);
            sb_push_str((g)->output, s1673);
            if (inline_style)
            {
                sb_push_str((g)->output, s1674);
            }
            else
            {
                sb_push_str((g)->output, s1675);
            }
        }
    }
void emit_defer_cleanup_all(Generator* g, bool inline_style)
    {
        for(int fi = __lace_sub((int)(array_size((g)->defer_stack)), (int)(1), "codegen.lace", 2513);
(fi >= 0);(fi = __lace_sub((long)(fi), (long)(1), "codegen.lace", 2513)))
        {
            Defer_Frame frame = (g)->defer_stack[fi];
            if (((frame).block_id > 0))
            {
                emit_defer_cleanup_block(g, (frame).block, (frame).block_id, inline_style);
            }
        }
    }
void emit_defer_cleanup_loop_exit(Generator* g)
    {
        for(int fi = __lace_sub((int)(array_size((g)->defer_stack)), (int)(1), "codegen.lace", 2522);
(fi >= 0);(fi = __lace_sub((long)(fi), (long)(1), "codegen.lace", 2522)))
        {
            Defer_Frame frame = (g)->defer_stack[fi];
            if (((frame).block_id > 0))
            {
                emit_defer_cleanup_block(g, (frame).block, (frame).block_id, true);
            }
            if ((frame).is_loop)
            {
                break;
            }
        }
    }
void walk_statement(Generator* g, Statement* s)
    {
        Statement* statement = s;
        switch(((Statement*)(statement))->_tag) {
        case 0: {
            Expression_Statement* n = (&((statement)->_0));
            Expression_Statement* es = n;
            switch(((Expression_Statement*)(es))->_tag) {
            case 0: {
                Expression* e = (&((es)->_0));
                walk_expression(g, e);
                sb_push_str((g)->output, s1676);
                break;
            }
            case 1: {
                Expression_Statement_With_Block* e = (&((es)->_1));
                walk_expression_with_block(g, e);
                break;
            }
            default: {
                __lace_panic("invalid choice tag", "codegen.lace", 2538);
                break;
            }
            }
            break;
        }
        case 1: {
            Decl_Node* n = (&((statement)->_1));
            walk_decl(g, n);
            break;
        }
        case 2: {
            Return_Node* n = (&((statement)->_2));
            bool nil_return = false;
            if ((((n)->expr != 0) && ((g)->has_return_type && (type_is_safe_pointer_cg((g)->return_type) && expr_is_zero_number((n)->expr)))))
            {
                (nil_return = true);
            }
            if ((has_active_defer_frame(g) || (has_active_scope_frame(g) || has_active_arena_frame(g))))
            {
                if (((n)->expr == 0))
                {
                    sb_push_str((g)->output, s1677);
                    if (has_active_defer_frame(g))
                    {
                        emit_defer_cleanup_all(g, true);
                    }
                    emit_scope_exits_all(g, true);
                    emit_arena_exits_all(g, true);
                    sb_push_str((g)->output, s1678);
                }
                else
                {
                    if (nil_return)
                    {
                        sb_push_str((g)->output, s1679);
                    }
                    else
                    {
                        sb_push_str((g)->output, s1680);
                        walk_expression(g, (n)->expr);
                        sb_push_str((g)->output, s1681);
                        walk_expression(g, (n)->expr);
                        sb_push_str((g)->output, s1682);
                    }
                    if (has_active_defer_frame(g))
                    {
                        emit_defer_cleanup_all(g, true);
                    }
                    emit_scope_exits_all(g, true);
                    emit_arena_exits_all(g, true);
                    sb_push_str((g)->output, s1683);
                }
            }
            else
            {
                if (((n)->expr == 0))
                {
                    sb_push_str((g)->output, s1684);
                }
                else
if (nil_return)
                {
                    sb_push_str((g)->output, s1685);
                }
                else
                {
                    sb_push_str((g)->output, s1686);
                    walk_expression(g, (n)->expr);
                    sb_push_str((g)->output, s1687);
                }
            }
            break;
        }
        case 3: {
            Continue_Node* n = (&((statement)->_3));
            if (has_active_defer_frame(g))
            {
                emit_defer_cleanup_loop_exit(g);
            }
            if (has_active_scope_frame(g))
            {
                emit_scope_exits_loop_exit(g);
            }
            if (has_active_arena_frame(g))
            {
                emit_arena_exits_loop_exit(g);
            }
            sb_push_str((g)->output, s1688);
            break;
        }
        case 4: {
            Break_Node* n = (&((statement)->_4));
            if (has_active_defer_frame(g))
            {
                emit_defer_cleanup_loop_exit(g);
            }
            if (has_active_scope_frame(g))
            {
                emit_scope_exits_loop_exit(g);
            }
            if (has_active_arena_frame(g))
            {
                emit_arena_exits_loop_exit(g);
            }
            sb_push_str((g)->output, s1689);
            break;
        }
        case 5: {
            Reserve_Statement* n = (&((statement)->_5));
            break;
        }
        case 6: {
            Unchecked_Block_Node* n = (&((statement)->_6));
            bool prev_ub = (g)->in_unchecked;
            ((g)->in_unchecked = true);
            walk_block(g, (&((n)->block)), false);
            ((g)->in_unchecked = prev_ub);
            break;
        }
        case 7: {
            Arena_Block_Node* n = (&((statement)->_7));
            int arena_id = __lace_add((int)((g)->next_arena_id), (int)(1), "codegen.lace", 2628);
            ((g)->next_arena_id = arena_id);
            sb_push_str((g)->output, s1690);
            sb_push_int((g)->output, arena_id);
            sb_push_str((g)->output, s1691);
            output_indentations(g);
            sb_push_str((g)->output, s1692);
            sb_push_int((g)->output, arena_id);
            sb_push_str((g)->output, s1693);
            Arena_Frame frame = (Arena_Frame){arena_id,array_size((g)->scope_stack)};
            array_append(((g)->arena_stack), (frame));
            walk_block(g, (&((n)->block)), false);
            array_resize((g)->arena_stack, __lace_sub((int)(array_size((g)->arena_stack)), (int)(1), "codegen.lace", 2640));
            output_indentations(g);
            sb_push_str((g)->output, s1694);
            sb_push_int((g)->output, arena_id);
            sb_push_str((g)->output, s1695);
            sb_push_int((g)->output, arena_id);
            sb_push_str((g)->output, s1696);
            break;
        }
        default: {
            __lace_panic("invalid choice tag", "codegen.lace", 2535);
            break;
        }
        }
    }
void walk_block(Generator* g, Block_Node* block, bool skip_braces)
    {
        bool is_loop_block = (g)->pending_loop_block;
        ((g)->pending_loop_block = false);
        bool emit_scope = (!(g)->in_unchecked && ((block)->scope != 0));
        bool has_defers = (array_size((block)->defers) > 0);
        int block_id = 0;
        bool pushed_frame = false;
        if ((has_defers || is_loop_block))
        {
            if (has_defers)
            {
                ((g)->next_defer_block_id = __lace_add((int)((g)->next_defer_block_id), (int)(1), "codegen.lace", 2660));
                (block_id = (g)->next_defer_block_id);
            }
            Defer_Frame frame = (Defer_Frame){block_id,block,is_loop_block};
            array_append(((g)->defer_stack), (frame));
            (pushed_frame = true);
        }
        if ((((block)->scope != 0) && !skip_braces))
        {
            output_indentations(g);
            sb_push_str((g)->output, s1697);
        }
        unsigned int save = (g)->current_scope;
        ((g)->indentation_level = __lace_add((int)((g)->indentation_level), (int)(1), "codegen.lace", 2672));
        if (emit_scope)
        {
            Scope_Frame scope_fr = (Scope_Frame){(block)->scope,is_loop_block};
            array_append(((g)->scope_stack), (scope_fr));
            output_indentations(g);
            sb_push_str((g)->output, s1698);
            sb_push_int((g)->output, (block)->scope);
            sb_push_str((g)->output, s1699);
        }
        if (has_defers)
        {
            for(int i = 0;
(i < array_size((block)->defers));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 2683)))
            {
                output_indentations(g);
                sb_push_str((g)->output, s1700);
                sb_push_int((g)->output, block_id);
                sb_push_str((g)->output, s1701);
                sb_push_int((g)->output, i);
                sb_push_str((g)->output, s1702);
            }
        }
        for(int i = 0;
(i < array_size((block)->statements));(i = __lace_add((long)(i), (long)(1), "codegen.lace", 2693)))
        {
            Statement statement = (block)->statements[i];
            if (has_defers)
            {
                emit_defer_flag_sets_at(g, block, i, block_id);
            }
            if (((block)->scope != 0))
            {
                output_indentations(g);
            }
            walk_statement(g, (&(statement)));
        }
        if (has_defers)
        {
            emit_defer_flag_sets_at(g, block, array_size((block)->statements), block_id);
            emit_defer_cleanup_block(g, block, block_id, false);
        }
        if (emit_scope)
        {
            output_indentations(g);
            sb_push_str((g)->output, s1703);
            sb_push_int((g)->output, (block)->scope);
            sb_push_str((g)->output, s1704);
            array_resize((g)->scope_stack, __lace_sub((int)(array_size((g)->scope_stack)), (int)(1), "codegen.lace", 2717));
        }
        ((g)->indentation_level = __lace_sub((int)((g)->indentation_level), (int)(1), "codegen.lace", 2720));
        if ((((block)->scope != 0) && !skip_braces))
        {
            output_indentations(g);
            sb_push_str((g)->output, s1705);
        }
        if (pushed_frame)
        {
            array_resize((g)->defer_stack, __lace_sub((int)(array_size((g)->defer_stack)), (int)(1), "codegen.lace", 2726));
        }
    }
void codegen_start(Ast* ast, string out_name)
    {
        Generator* g = calloc(1, sizeof(Generator));
        String_Builder* sb = calloc(1, sizeof(String_Builder));
        ((g)->procs = (ast)->procs);
        ((g)->output = sb);
        ((g)->indentation_level = 0);
        ((g)->strings = (ast)->strings);
        ((g)->types = (ast)->types);
        ((g)->scopes = (ast)->scopes);
        ((g)->defer_stack = array_new(Defer_Frame));
        ((g)->scope_stack = array_new(Scope_Frame));
        ((g)->arena_stack = array_new(Arena_Frame));
        ((g)->next_arena_id = 0);
        ((g)->in_unchecked = false);
        ((g)->next_defer_block_id = 0);
        ((g)->pending_loop_block = false);
        String_Builder c_sb = {0};
        sb_push_str((&(c_sb)), out_name);
        sb_push_str((&(c_sb)), s1706);
        string c_name = sb_to_string((&(c_sb)));
        sb_free((&(c_sb)));
        ((g)->out_c_name = c_name);
        ((g)->out_bin_name = out_name);
        write_start(g);
        walk_block(g, (&((ast)->root_block)), false);
        write_string_builder_to_file(sb, (g)->out_c_name);
        compile((g)->out_c_name, (g)->out_bin_name);
        free(sb);
        free(g);
    }
extern int isatty(int fd);
extern unsigned char* getenv(unsigned char* name);
int MAX_SOURCE_FILES = 64;
string source_filenames[64] = {0};
string source_contents[64] = {0};
int source_files_count = 0;
void register_source(string filename, string src)
    {
        assert((source_files_count < MAX_SOURCE_FILES), s1707, s1708, 15);
        (source_filenames[__lace_check_index(source_files_count, 64, "error.lace", 16)] = filename);
        (source_contents[__lace_check_index(source_files_count, 64, "error.lace", 17)] = src);
        (source_files_count = __lace_add((int)(source_files_count), (int)(1), "error.lace", 18));
    }
string get_src(string filename)
    {
        for(int i = 0;
(i < source_files_count);(i = __lace_add((long)(i), (long)(1), "error.lace", 22)))
        {
            if (strcmp(source_filenames[__lace_check_index(i, 64, "error.lace", 23)], filename))
            {
                return source_contents[__lace_check_index(i, 64, "error.lace", 24)];
            }
        }
        string ret = (string){0,0};
        return ret;
    }
bool color_enabled()
    {
        int tty = isatty(1);
        if ((tty == 0))
        {
            return false;
        }
        unsigned char* env = getenv((s1709).ptr);
        if ((env != 0))
        {
            return false;
        }
        return true;
    }
void sb_push_range(String_Builder* sb, string src, int from, int to)
    {
        for(int i = from;
(i < to);(i = __lace_add((long)(i), (long)(1), "error.lace", 44)))
        {
            if ((i >= (src).length))
            {
                break;
            }
            sb_push(sb, (src).ptr[i]);
        }
    }
string get_line(string src, int line_number)
    {
        int current = 1;
        int start = 0;
        int src_len = (src).length;
        for(int i = 0;
(i < src_len);(i = __lace_add((long)(i), (long)(1), "error.lace", 58)))
        {
            unsigned char c = (src).ptr[i];
            if ((c == 10))
            {
                if ((current == line_number))
                {
                    int end = i;
                    if (((end > start) && ((src).ptr[__lace_sub((int)(end), (int)(1), "error.lace", 64)] == 13)))
                    {
                        (end = __lace_sub((int)(end), (int)(1), "error.lace", 65));
                    }
                    string ret = (string){__lace_sub((int)(end), (int)(start), "error.lace", 67),((src).ptr + start)};
                    return ret;
                }
                (current = __lace_add((int)(current), (int)(1), "error.lace", 70));
                (start = __lace_add((int)(i), (int)(1), "error.lace", 71));
            }
        }
        if (((current == line_number) && (src_len > start)))
        {
            int end = src_len;
            if (((end > start) && ((src).ptr[__lace_sub((int)(end), (int)(1), "error.lace", 77)] == 13)))
            {
                (end = __lace_sub((int)(end), (int)(1), "error.lace", 78));
            }
            string ret = (string){__lace_sub((int)(end), (int)(start), "error.lace", 80),((src).ptr + start)};
            return ret;
        }
        string ret = (string){0,0};
        return ret;
    }
int ERROR_CONTEXT = 2;
int count_digits(int n)
    {
        if ((n == 0))
        {
            return 1;
        }
        int count = 0;
        int m = n;
        while((m > 0))
        {
            (count = __lace_add((int)(count), (int)(1), "error.lace", 97));
            (m = __lace_div_s((int)(m), (int)(10), "error.lace", 98));
        }
        return count;
    }
void report_error_at(string file, int line_no, int col, int length, string msg)
    {
        bool on = color_enabled();
        string src = get_src(file);
        int start = col;
        if ((start < 0))
        {
            (start = 0);
        }
        int end = __lace_add((int)(col), (int)(length), "error.lace", 115);
        String_Builder sb = {0};
        sb_push((&(sb)), 10);
        sb_push_str((&(sb)), file);
        sb_push((&(sb)), 58);
        sb_push_int((&(sb)), line_no);
        sb_push((&(sb)), 58);
        sb_push_int((&(sb)), __lace_add((int)(col), (int)(1), "error.lace", 125));
        sb_push((&(sb)), 58);
        sb_push((&(sb)), 10);
        if (on)
        {
            sb_push((&(sb)), 27);
            sb_push_str((&(sb)), s1710);
        }
        sb_push_str((&(sb)), s1711);
        sb_push_str((&(sb)), msg);
        if (on)
        {
            sb_push((&(sb)), 27);
            sb_push_str((&(sb)), s1712);
        }
        sb_push((&(sb)), 10);
        string error_line = get_line(src, line_no);
        if (((error_line).ptr == 0))
        {
            string out = sb_to_string((&(sb)));
            print((__lace_variadic_print[]){(__lace_variadic_print){._tag = 0, ._0 = out}}, 1);
            sb_free((&(sb)));
            return;        }
        int error_line_len = (error_line).length;
        if ((end > error_line_len))
        {
            (end = error_line_len);
        }
        if ((start > error_line_len))
        {
            (start = error_line_len);
        }
        if ((start > end))
        {
            (end = start);
        }
        int first_line = __lace_sub((int)(line_no), (int)(ERROR_CONTEXT), "error.lace", 162);
        if ((first_line < 1))
        {
            (first_line = 1);
        }
        int last_line = __lace_add((int)(line_no), (int)(ERROR_CONTEXT), "error.lace", 166);
        int gutter_width = count_digits(last_line);
        int n = first_line;
        while((n <= last_line))
        {
            string ctx_line = get_line(src, n);
            if (((ctx_line).ptr == 0))
            {
                break;
            }
            int digits = count_digits(n);
            int pad = __lace_sub((int)(gutter_width), (int)(digits), "error.lace", 177);
            int j = 0;
            while((j < pad))
            {
                sb_push((&(sb)), 32);
                (j = __lace_add((int)(j), (int)(1), "error.lace", 181));
            }
            if (on)
            {
                if ((n == line_no))
                {
                    sb_push((&(sb)), 27);
                    sb_push_str((&(sb)), s1713);
                }
            }
            sb_push_int((&(sb)), n);
            if (on)
            {
                if ((n == line_no))
                {
                    sb_push((&(sb)), 27);
                    sb_push_str((&(sb)), s1714);
                }
            }
            sb_push_str((&(sb)), s1715);
            if ((n == line_no))
            {
                int ctx_len = (ctx_line).length;
                sb_push_range((&(sb)), ctx_line, 0, start);
                if (on)
                {
                    sb_push((&(sb)), 27);
                    sb_push_str((&(sb)), s1716);
                }
                sb_push_range((&(sb)), ctx_line, start, end);
                if (on)
                {
                    sb_push((&(sb)), 27);
                    sb_push_str((&(sb)), s1717);
                }
                sb_push_range((&(sb)), ctx_line, end, ctx_len);
            }
            else
            {
                int ctx_len2 = (ctx_line).length;
                sb_push_range((&(sb)), ctx_line, 0, ctx_len2);
            }
            sb_push((&(sb)), 10);
            (n = __lace_add((int)(n), (int)(1), "error.lace", 216));
        }
        string out = sb_to_string((&(sb)));
        print((__lace_variadic_print[]){(__lace_variadic_print){._tag = 0, ._0 = out}}, 1);
        sb_free((&(sb)));
    }
void report_error(Token* token, string msg)
    {
        string token_str = (token)->tok;
        report_error_at((token)->filename, (token)->y, (token)->x, (token_str).length, msg);
    }
void compile_error(Token* token, string msg, string file, int line)
    {
        if (DEBUG_MODE)
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s1718}, (__lace_variadic_println){._tag = 2, ._2 = line}, (__lace_variadic_println){._tag = 0, ._0 = s1719}, (__lace_variadic_println){._tag = 0, ._0 = msg}}, 5);
        }
        string token_str = (token)->tok;
        report_error_at((token)->filename, (token)->y, (token)->x, (token_str).length, msg);
        exit(1);
    }
void print_usage(int i)
    {
        string PROGRAM_NAME = s1720;
        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s1721}, (__lace_variadic_println){._tag = 0, ._0 = PROGRAM_NAME}, (__lace_variadic_println){._tag = 0, ._0 = s1722}}, 3);
    }
void _lace_main(int argc, char** argv)    {
        string out_name = s1723;
        string filename = s1724;
        string* search_dirs = array_new(string);
        int i = 1;
        while((i < argc))
        {
            string arg = (string){strlen(argv[i]),argv[i]};
            if (strcmp(arg, s1725))
            {
                (i = __lace_add((int)(i), (int)(1), "/var/home/yash/Documents/projects/cel-agent-lang/lace/main.lace", 24));
                if ((i >= argc))
                {
                    print_usage(0);
                    exit(1);
                }
                (out_name = (string){strlen(argv[i]),argv[i]});
            }
            else
if (strcmp(arg, s1726))
            {
                (i = __lace_add((int)(i), (int)(1), "/var/home/yash/Documents/projects/cel-agent-lang/lace/main.lace", 31));
                if ((i >= argc))
                {
                    print_usage(0);
                    exit(1);
                }
                string dir = (string){strlen(argv[i]),argv[i]};
                array_append((search_dirs), (dir));
            }
            else
if ((((arg).length > 0) && ((arg).ptr[0] == 45)))
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s1727}, (__lace_variadic_println){._tag = 0, ._0 = arg}}, 2);
                print_usage(0);
                exit(1);
            }
            else
            {
                if (((filename).length > 0))
                {
                    println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s1728}, (__lace_variadic_println){._tag = 0, ._0 = arg}}, 2);
                    print_usage(0);
                    exit(1);
                }
                (filename = arg);
            }
            (i = __lace_add((int)(i), (int)(1), "/var/home/yash/Documents/projects/cel-agent-lang/lace/main.lace", 50));
        }
        unsigned char* env_ptr = getenv((s1729).ptr);
        if ((env_ptr != 0))
        {
            int env_len = strlen(env_ptr);
            string env_str = (string){env_len,env_ptr};
            int start = 0;
            for(int pos = 0;
(pos <= env_len);(pos = __lace_add((long)(pos), (long)(1), "/var/home/yash/Documents/projects/cel-agent-lang/lace/main.lace", 57)))
            {
                if (((pos == env_len) || ((env_str).ptr[pos] == 58)))
                {
                    if ((pos > start))
                    {
                        string env_dir = (string){__lace_sub((int)(pos), (int)(start), "/var/home/yash/Documents/projects/cel-agent-lang/lace/main.lace", 60),((env_str).ptr + start)};
                        array_append((search_dirs), (env_dir));
                    }
                    (start = __lace_add((int)(pos), (int)(1), "/var/home/yash/Documents/projects/cel-agent-lang/lace/main.lace", 63));
                }
            }
        }
        if (((filename).length == 0))
        {
            print_usage(0);
            exit(1);
        }
        Token* expanded = load_program_tokens(filename, search_dirs);
        Ast ast = ast_start(expanded);
        start_analysis((&(ast)));
        codegen_start((&(ast)), out_name);
        array_free(search_dirs);
        array_free(expanded);
    }
