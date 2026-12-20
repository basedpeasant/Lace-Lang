typedef enum {
   false = 0,
   true = 1
} __Bool;
#define NULL 0
#define bool __Bool
#define false false
#define true true
extern int printf(const char* fmt, ...);
extern int sprintf(char* str, const char* format, ...);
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
typedef struct Defer_Frame Defer_Frame;
typedef struct Generator Generator;
typedef struct __lace_variadic_print __lace_variadic_print;
typedef struct __lace_variadic_println __lace_variadic_println;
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
};
struct Binary_Node {
    int op;
    Expression* lhs;
    Expression* rhs;
    bool needs_ptr_deref;
};
struct Call_Node {
    Token* name;
    Expression* args;
    string* new_name;
    Token* variadic_choice_name;
    int variadic_fixed_count;
    int* variadic_tags;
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
struct Statement {
    int _tag;
    union {
        Expression_Statement _0;
        Decl_Node _1;
        Return_Node _2;
        Continue_Node _3;
        Break_Node _4;
        Reserve_Statement _5;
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
        unsigned int _1;
        unsigned char _2;
        int _3;
        char _4;
        short _5;
        long _6;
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
void sa_add_statement_to_match_blocks(Ast* ast, Match_Node* m, Type_Choice* choice_type);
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
void walk_member_rhs(Generator* g, Expression* expr_);
void walk_expression(Generator* g, Expression* expr_);
void walk_variable_decl(Generator* g, Variable_Decl_Node* variable_decl);
void walk_decl(Generator* g, Decl_Node* decl_);
void walk_if_node(Generator* g, If_Node* if_node);
void walk_for_node(Generator* g, For_Node* for_node);
void walk_match_node(Generator* g, Match_Node* m);
void walk_expression_with_block(Generator* g, Expression_Statement_With_Block* expr_block_);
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
static string s0 = {1, (char[1]){58}};
static string s1 = {15, (char[15]){58, 32, 85, 78, 82, 69, 65, 67, 72, 65, 66, 76, 69, 58, 32}};
static string s2 = {1, (char[1]){58}};
static string s3 = {8, (char[8]){58, 32, 84, 79, 68, 79, 58, 32}};
static string s4 = {1, (char[1]){58}};
static string s5 = {9, (char[9]){58, 32, 112, 97, 110, 105, 99, 58, 32}};
static string s6 = {1, (char[1]){58}};
static string s7 = {20, (char[20]){58, 32, 97, 115, 115, 101, 114, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 58, 32}};
static string s8 = {25, (char[25]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 111, 112, 101, 110, 32, 116, 104, 101, 32, 102, 105, 108, 101, 32, 39}};
static string s9 = {1, (char[1]){39}};
static string s10 = {0, (char[0]){}};
static string s11 = {9, (char[9]){99, 111, 114, 101, 46, 108, 97, 99, 101}};
static string s12 = {18, (char[18]){65, 108, 108, 111, 99, 97, 116, 105, 111, 110, 32, 102, 97, 105, 108, 101, 100, 10}};
static string s13 = {30, (char[30]){98, 117, 102, 102, 101, 114, 32, 111, 118, 101, 114, 102, 108, 111, 119, 32, 105, 110, 32, 115, 98, 95, 112, 117, 115, 104, 95, 105, 110, 116}};
static string s14 = {9, (char[9]){99, 111, 114, 101, 46, 108, 97, 99, 101}};
static string s15 = {2, (char[2]){99, 99}};
static string s16 = {4, (char[4]){116, 114, 117, 101}};
static string s17 = {5, (char[5]){102, 97, 108, 115, 101}};
static string s18 = {3, (char[3]){102, 111, 114}};
static string s19 = {2, (char[2]){105, 102}};
static string s20 = {4, (char[4]){101, 108, 115, 101}};
static string s21 = {4, (char[4]){112, 114, 111, 99}};
static string s22 = {6, (char[6]){114, 101, 116, 117, 114, 110}};
static string s23 = {2, (char[2]){105, 110}};
static string s24 = {7, (char[7]){105, 110, 99, 108, 117, 100, 101}};
static string s25 = {5, (char[5]){100, 101, 102, 101, 114}};
static string s26 = {4, (char[4]){116, 121, 112, 101}};
static string s27 = {6, (char[6]){115, 116, 114, 117, 99, 116}};
static string s28 = {6, (char[6]){105, 109, 112, 111, 114, 116}};
static string s29 = {5, (char[5]){109, 97, 116, 99, 104}};
static string s30 = {6, (char[6]){99, 104, 111, 105, 99, 101}};
static string s31 = {8, (char[8]){99, 111, 110, 116, 105, 110, 117, 101}};
static string s32 = {4, (char[4]){99, 97, 115, 116}};
static string s33 = {5, (char[5]){98, 114, 101, 97, 107}};
static string s34 = {3, (char[3]){46, 46, 46}};
static string s35 = {31, (char[31]){117, 110, 114, 101, 97, 99, 104, 97, 98, 108, 101, 32, 40, 105, 110, 32, 100, 105, 114, 101, 99, 116, 105, 118, 101, 32, 108, 111, 111, 112, 41}};
static string s36 = {13, (char[13]){116, 111, 107, 101, 110, 105, 122, 101, 46, 108, 97, 99, 101}};
static string s37 = {4, (char[4]){70, 73, 76, 69}};
static string s38 = {4, (char[4]){76, 73, 78, 69}};
static string s39 = {36, (char[36]){78, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 100, 105, 114, 101, 99, 116, 105, 118, 101, 32, 102, 111, 114, 32, 116, 104, 105, 115, 58, 32}};
static string s40 = {13, (char[13]){116, 111, 107, 101, 110, 105, 122, 101, 46, 108, 97, 99, 101}};
static string s41 = {10, (char[10]){84, 75, 95, 85, 78, 75, 78, 79, 87, 78}};
static string s42 = {5, (char[5]){84, 75, 95, 65, 84}};
static string s43 = {7, (char[7]){84, 75, 95, 80, 76, 85, 83}};
static string s44 = {6, (char[6]){84, 75, 95, 83, 85, 66}};
static string s45 = {7, (char[7]){84, 75, 95, 83, 84, 65, 82}};
static string s46 = {8, (char[8]){84, 75, 95, 83, 76, 65, 83, 72}};
static string s47 = {10, (char[10]){84, 75, 95, 80, 69, 82, 67, 69, 78, 84}};
static string s48 = {12, (char[12]){84, 75, 95, 83, 69, 77, 73, 67, 79, 76, 79, 78}};
static string s49 = {8, (char[8]){84, 75, 95, 65, 82, 82, 79, 87}};
static string s50 = {8, (char[8]){84, 75, 95, 67, 79, 76, 79, 78}};
static string s51 = {15, (char[15]){84, 75, 95, 68, 79, 85, 66, 76, 69, 95, 67, 79, 76, 79, 78}};
static string s52 = {12, (char[12]){84, 75, 95, 65, 77, 80, 69, 82, 83, 65, 78, 68}};
static string s53 = {15, (char[15]){84, 75, 95, 68, 79, 85, 66, 76, 69, 95, 81, 85, 79, 84, 69}};
static string s54 = {15, (char[15]){84, 75, 95, 83, 73, 78, 71, 76, 69, 95, 81, 85, 79, 84, 69}};
static string s55 = {6, (char[6]){84, 75, 95, 68, 79, 84}};
static string s56 = {6, (char[6]){84, 75, 95, 72, 65, 84}};
static string s57 = {8, (char[8]){84, 75, 95, 67, 79, 77, 77, 65}};
static string s58 = {5, (char[5]){84, 75, 95, 79, 82}};
static string s59 = {13, (char[13]){84, 75, 95, 76, 79, 71, 73, 67, 65, 76, 95, 79, 82}};
static string s60 = {14, (char[14]){84, 75, 95, 76, 79, 71, 73, 67, 65, 76, 95, 65, 78, 68}};
static string s61 = {8, (char[8]){84, 75, 95, 69, 81, 85, 65, 76}};
static string s62 = {12, (char[12]){84, 75, 95, 78, 79, 84, 95, 69, 81, 85, 65, 76}};
static string s63 = {5, (char[5]){84, 75, 95, 76, 84}};
static string s64 = {6, (char[6]){84, 75, 95, 76, 84, 69}};
static string s65 = {15, (char[15]){84, 75, 95, 83, 72, 79, 82, 84, 95, 65, 83, 83, 73, 71, 78}};
static string s66 = {9, (char[9]){84, 75, 95, 65, 83, 83, 73, 71, 78}};
static string s67 = {5, (char[5]){84, 75, 95, 71, 84}};
static string s68 = {6, (char[6]){84, 75, 95, 71, 84, 69}};
static string s69 = {6, (char[6]){84, 75, 95, 78, 79, 84}};
static string s70 = {13, (char[13]){84, 75, 95, 79, 80, 69, 78, 95, 80, 65, 82, 69, 78}};
static string s71 = {14, (char[14]){84, 75, 95, 67, 76, 79, 83, 69, 95, 80, 65, 82, 69, 78}};
static string s72 = {13, (char[13]){84, 75, 95, 79, 80, 69, 78, 95, 67, 85, 82, 76, 89}};
static string s73 = {14, (char[14]){84, 75, 95, 67, 76, 79, 83, 69, 95, 67, 85, 82, 76, 89}};
static string s74 = {14, (char[14]){84, 75, 95, 79, 80, 69, 78, 95, 83, 81, 85, 65, 82, 69}};
static string s75 = {15, (char[15]){84, 75, 95, 67, 76, 79, 83, 69, 95, 83, 81, 85, 65, 82, 69}};
static string s76 = {7, (char[7]){84, 75, 95, 84, 89, 80, 69}};
static string s77 = {9, (char[9]){84, 75, 95, 83, 84, 82, 85, 67, 84}};
static string s78 = {9, (char[9]){84, 75, 95, 73, 77, 80, 79, 82, 84}};
static string s79 = {8, (char[8]){84, 75, 95, 68, 69, 70, 69, 82}};
static string s80 = {6, (char[6]){84, 75, 95, 70, 79, 82}};
static string s81 = {5, (char[5]){84, 75, 95, 73, 78}};
static string s82 = {5, (char[5]){84, 75, 95, 73, 70}};
static string s83 = {7, (char[7]){84, 75, 95, 69, 76, 83, 69}};
static string s84 = {7, (char[7]){84, 75, 95, 80, 82, 79, 67}};
static string s85 = {9, (char[9]){84, 75, 95, 82, 69, 84, 85, 82, 78}};
static string s86 = {10, (char[10]){84, 75, 95, 73, 78, 67, 76, 85, 68, 69}};
static string s87 = {7, (char[7]){84, 75, 95, 87, 79, 82, 68}};
static string s88 = {9, (char[9]){84, 75, 95, 78, 85, 77, 66, 69, 82}};
static string s89 = {8, (char[8]){84, 75, 95, 66, 82, 69, 65, 75}};
static string s90 = {9, (char[9]){84, 75, 95, 67, 72, 79, 73, 67, 69}};
static string s91 = {8, (char[8]){84, 75, 95, 77, 65, 84, 67, 72}};
static string s92 = {13, (char[13]){84, 75, 95, 76, 69, 70, 84, 95, 83, 72, 73, 70, 84}};
static string s93 = {14, (char[14]){84, 75, 95, 82, 73, 71, 72, 84, 95, 83, 72, 73, 70, 84}};
static string s94 = {8, (char[8]){84, 75, 95, 84, 73, 76, 68, 69}};
static string s95 = {13, (char[13]){84, 75, 95, 65, 68, 68, 95, 65, 83, 83, 73, 71, 78}};
static string s96 = {13, (char[13]){84, 75, 95, 83, 85, 66, 95, 65, 83, 83, 73, 71, 78}};
static string s97 = {8, (char[8]){84, 75, 95, 68, 69, 82, 69, 70}};
static string s98 = {11, (char[11]){84, 75, 95, 67, 79, 78, 84, 73, 78, 85, 69}};
static string s99 = {7, (char[7]){84, 75, 95, 67, 65, 83, 84}};
static string s100 = {11, (char[11]){84, 75, 95, 69, 76, 76, 73, 80, 83, 73, 83}};
static string s101 = {12, (char[12]){84, 75, 95, 70, 65, 84, 95, 65, 82, 82, 79, 87}};
static string s102 = {32, (char[32]){117, 110, 114, 101, 97, 99, 104, 97, 98, 108, 101, 32, 40, 103, 101, 116, 95, 116, 116, 95, 115, 116, 114, 105, 110, 103, 95, 114, 101, 112, 114, 41}};
static string s103 = {13, (char[13]){116, 111, 107, 101, 110, 105, 122, 101, 46, 108, 97, 99, 101}};
static string s104 = {19, (char[19]){91, 68, 69, 66, 85, 71, 93, 58, 58, 61, 62, 32, 84, 111, 107, 101, 110, 58, 32}};
static string s105 = {2, (char[2]){32, 91}};
static string s106 = {2, (char[2]){93, 40}};
static string s107 = {1, (char[1]){58}};
static string s108 = {2, (char[2]){41, 40}};
static string s109 = {1, (char[1]){41}};
static string s110 = {7, (char[7]){84, 111, 107, 101, 110, 58, 32}};
static string s111 = {2, (char[2]){32, 91}};
static string s112 = {2, (char[2]){93, 40}};
static string s113 = {1, (char[1]){58}};
static string s114 = {2, (char[2]){41, 40}};
static string s115 = {1, (char[1]){41}};
static string s116 = {9, (char[9]){69, 120, 112, 101, 99, 116, 101, 100, 32}};
static string s117 = {9, (char[9]){32, 98, 117, 116, 32, 103, 111, 116, 32}};
static string s118 = {3, (char[3]){32, 40, 39}};
static string s119 = {2, (char[2]){39, 41}};
static string s120 = {7, (char[7]){68, 69, 66, 85, 71, 58, 32}};
static string s121 = {1, (char[1]){58}};
static string s122 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s123 = {2, (char[2]){117, 56}};
static string s124 = {3, (char[3]){117, 49, 54}};
static string s125 = {3, (char[3]){117, 51, 50}};
static string s126 = {3, (char[3]){117, 54, 52}};
static string s127 = {2, (char[2]){105, 56}};
static string s128 = {3, (char[3]){105, 49, 54}};
static string s129 = {3, (char[3]){105, 51, 50}};
static string s130 = {3, (char[3]){105, 54, 52}};
static string s131 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s132 = {4, (char[4]){98, 111, 111, 108}};
static string s133 = {5, (char[5]){118, 111, 105, 100, 42}};
static string s134 = {42, (char[42]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s135 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s136 = {39, (char[39]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99}};
static string s137 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s138 = {40, (char[40]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s139 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s140 = {41, (char[41]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s141 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s142 = {46, (char[46]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 103, 101, 116, 95, 116, 121, 112, 101, 95, 115, 116, 114, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s143 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s144 = {7, (char[7]){85, 78, 75, 78, 79, 87, 78}};
static string s145 = {2, (char[2]){117, 56}};
static string s146 = {3, (char[3]){117, 49, 54}};
static string s147 = {3, (char[3]){117, 51, 50}};
static string s148 = {3, (char[3]){117, 54, 52}};
static string s149 = {2, (char[2]){105, 56}};
static string s150 = {3, (char[3]){105, 49, 54}};
static string s151 = {3, (char[3]){105, 51, 50}};
static string s152 = {3, (char[3]){105, 54, 52}};
static string s153 = {4, (char[4]){98, 111, 111, 108}};
static string s154 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s155 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s156 = {4, (char[4]){112, 114, 111, 99}};
static string s157 = {27, (char[27]){80, 114, 111, 99, 115, 32, 97, 114, 101, 32, 104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 119, 104, 101, 114, 101}};
static string s158 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s159 = {49, (char[49]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 107, 101, 121, 119, 111, 114, 100, 32, 97, 102, 116, 101, 114, 32, 64, 32, 98, 117, 116, 32, 103, 111, 116, 32, 115, 111, 109, 101, 116, 104, 105, 110, 103, 32, 101, 108, 115, 101}};
static string s160 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s161 = {6, (char[6]){101, 120, 116, 101, 114, 110}};
static string s162 = {6, (char[6]){115, 116, 97, 116, 105, 99}};
static string s163 = {5, (char[5]){99, 111, 110, 115, 116}};
static string s164 = {27, (char[27]){65, 116, 116, 114, 105, 98, 117, 116, 101, 32, 105, 115, 32, 110, 111, 116, 32, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100}};
static string s165 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s166 = {2, (char[2]){117, 56}};
static string s167 = {3, (char[3]){117, 49, 54}};
static string s168 = {3, (char[3]){117, 51, 50}};
static string s169 = {3, (char[3]){117, 54, 52}};
static string s170 = {2, (char[2]){105, 56}};
static string s171 = {3, (char[3]){105, 49, 54}};
static string s172 = {3, (char[3]){105, 51, 50}};
static string s173 = {3, (char[3]){105, 54, 52}};
static string s174 = {4, (char[4]){98, 111, 111, 108}};
static string s175 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s176 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s177 = {7, (char[7]){98, 117, 105, 108, 116, 105, 110}};
static string s178 = {4, (char[4]){112, 116, 114, 95}};
static string s179 = {5, (char[5]){100, 97, 114, 114, 95}};
static string s180 = {4, (char[4]){97, 114, 114, 95}};
static string s181 = {4, (char[4]){112, 114, 111, 99}};
static string s182 = {6, (char[6]){99, 104, 111, 105, 99, 101}};
static string s183 = {10, (char[10]){99, 117, 115, 116, 111, 109, 100, 101, 99, 108}};
static string s184 = {7, (char[7]){117, 110, 107, 110, 111, 119, 110}};
static string s185 = {9, (char[9]){95, 95, 108, 97, 99, 101, 95, 103, 95}};
static string s186 = {2, (char[2]){95, 95}};
static string s187 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s188 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s189 = {24, (char[24]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116}};
static string s190 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s191 = {45, (char[45]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 44, 39, 32, 111, 114, 32, 39, 93, 39, 32, 105, 110, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s192 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s193 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s194 = {25, (char[25]){104, 97, 110, 100, 108, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s195 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s196 = {54, (char[54]){104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 32, 119, 104, 101, 114, 101, 32, 115, 105, 110, 99, 101, 32, 39, 112, 114, 111, 99, 39, 32, 99, 97, 110, 32, 110, 101, 118, 101, 114, 32, 98, 101, 32, 97, 32, 84, 75, 95, 87, 79, 82, 68}};
static string s197 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s198 = {23, (char[23]){104, 97, 110, 100, 108, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s199 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s200 = {31, (char[31]){104, 97, 110, 100, 108, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s201 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s202 = {24, (char[24]){104, 97, 110, 100, 108, 105, 110, 103, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s203 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s204 = {54, (char[54]){104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 32, 119, 104, 101, 114, 101, 32, 115, 105, 110, 99, 101, 32, 39, 116, 121, 112, 101, 39, 32, 99, 97, 110, 32, 110, 101, 118, 101, 114, 32, 98, 101, 32, 97, 32, 84, 75, 95, 87, 79, 82, 68}};
static string s205 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s206 = {50, (char[50]){104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 32, 119, 104, 101, 114, 101, 44, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 101, 110, 99, 111, 117, 110, 116, 101, 114, 32, 116, 104, 105, 115, 32, 99, 97, 115, 101}};
static string s207 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s208 = {59, (char[59]){78, 111, 32, 115, 121, 109, 98, 111, 108, 115, 32, 112, 114, 101, 115, 101, 110, 116, 32, 119, 104, 101, 114, 101, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 115, 121, 109, 98, 111, 108, 115, 32, 119, 101, 114, 101, 32, 101, 120, 112, 101, 99, 116, 101, 100}};
static string s209 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s210 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s211 = {23, (char[23]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 39, 44, 39, 32, 111, 114, 32, 97, 32, 39, 93, 39}};
static string s212 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s213 = {9, (char[9]){107, 101, 108, 114, 107, 114, 59, 113, 114}};
static string s214 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s215 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s216 = {45, (char[45]){118, 97, 114, 105, 97, 100, 105, 99, 32, 112, 97, 114, 97, 109, 101, 116, 101, 114, 32, 109, 117, 115, 116, 32, 98, 101, 32, 116, 104, 101, 32, 108, 97, 115, 116, 32, 112, 97, 114, 97, 109, 101, 116, 101, 114}};
static string s217 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s218 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s219 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s220 = {42, (char[42]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 125, 39, 32, 111, 114, 32, 39, 59, 39, 32, 98, 117, 116, 32, 103, 111, 116, 32, 115, 111, 109, 101, 116, 104, 105, 110, 103, 32, 101, 108, 115, 101}};
static string s221 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s222 = {59, (char[59]){78, 111, 32, 115, 121, 109, 98, 111, 108, 115, 32, 112, 114, 101, 115, 101, 110, 116, 32, 119, 104, 101, 114, 101, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 115, 121, 109, 98, 111, 108, 115, 32, 119, 101, 114, 101, 32, 101, 120, 112, 101, 99, 116, 101, 100}};
static string s223 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s224 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s225 = {23, (char[23]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 39, 44, 39, 32, 111, 114, 32, 97, 32, 39, 93, 39}};
static string s226 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s227 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s228 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s229 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s230 = {30, (char[30]){83, 101, 101, 109, 115, 32, 121, 111, 117, 32, 104, 97, 118, 101, 32, 109, 105, 115, 115, 101, 100, 32, 97, 32, 99, 111, 109, 109, 97, 33}};
static string s231 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s232 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s233 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s234 = {30, (char[30]){83, 101, 101, 109, 115, 32, 121, 111, 117, 32, 104, 97, 118, 101, 32, 109, 105, 115, 115, 101, 100, 32, 97, 32, 99, 111, 109, 109, 97, 33}};
static string s235 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s236 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s237 = {21, (char[21]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 99, 108, 97, 115, 115}};
static string s238 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s239 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s240 = {16, (char[16]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 115, 108, 105, 99, 101, 115}};
static string s241 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s242 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s243 = {61, (char[61]){40, 67, 104, 111, 105, 99, 101, 41, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 102, 111, 114, 32, 116, 121, 112, 101, 115, 32, 111, 117, 116, 115, 105, 100, 101, 32, 111, 102, 32, 112, 114, 111, 99}};
static string s244 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s245 = {66, (char[66]){40, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 41, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 102, 111, 114, 32, 116, 121, 112, 101, 115, 32, 111, 117, 116, 115, 105, 100, 101, 32, 111, 102, 32, 112, 114, 111, 99}};
static string s246 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s247 = {62, (char[62]){40, 85, 110, 107, 110, 111, 119, 110, 41, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 102, 111, 114, 32, 116, 121, 112, 101, 115, 32, 111, 117, 116, 115, 105, 100, 101, 32, 111, 102, 32, 112, 114, 111, 99}};
static string s248 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s249 = {16, (char[16]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 111, 107, 101, 110}};
static string s250 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s251 = {49, (char[49]){76, 97, 110, 103, 117, 97, 103, 101, 32, 100, 111, 101, 115, 110, 39, 116, 32, 115, 117, 112, 112, 111, 114, 116, 32, 110, 101, 103, 97, 116, 105, 118, 101, 32, 110, 117, 109, 98, 101, 114, 115, 32, 121, 101, 116, 32, 108, 111, 108}};
static string s252 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s253 = {65, (char[65]){83, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 104, 101, 114, 101, 32, 98, 101, 99, 97, 117, 115, 101, 32, 116, 104, 105, 115, 32, 115, 104, 111, 117, 108, 100, 32, 103, 101, 116, 32, 99, 97, 117, 103, 104, 116, 32, 105, 110, 32, 116, 111, 107, 101, 110, 105, 122, 97, 116, 105, 111, 110}};
static string s254 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s255 = {27, (char[27]){105, 110, 118, 97, 108, 105, 100, 32, 100, 105, 103, 105, 116, 32, 100, 117, 114, 105, 110, 103, 32, 115, 116, 114, 116, 111, 105}};
static string s256 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s257 = {24, (char[24]){73, 110, 118, 97, 108, 105, 100, 32, 99, 104, 97, 114, 97, 99, 116, 101, 114, 32, 108, 101, 110, 103, 116, 104}};
static string s258 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s259 = {22, (char[22]){85, 110, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100, 32, 101, 115, 99, 97, 112, 101, 58, 32, 39}};
static string s260 = {28, (char[28]){85, 110, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100, 32, 101, 115, 99, 97, 112, 101, 32, 115, 101, 113, 117, 101, 110, 99, 101}};
static string s261 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s262 = {25, (char[25]){85, 110, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100, 32, 99, 104, 97, 114, 97, 99, 116, 101, 114, 58, 32, 39}};
static string s263 = {1, (char[1]){39}};
static string s264 = {28, (char[28]){85, 110, 114, 101, 99, 111, 103, 110, 105, 122, 101, 100, 32, 101, 115, 99, 97, 112, 101, 32, 115, 101, 113, 117, 101, 110, 99, 101}};
static string s265 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s266 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s267 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s268 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s269 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s270 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s271 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s272 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s273 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s274 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s275 = {32, (char[32]){40, 80, 97, 114, 115, 101, 32, 80, 114, 105, 109, 97, 114, 121, 41, 32, 85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 111, 107, 101, 110}};
static string s276 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s277 = {1, (char[1]){43}};
static string s278 = {1, (char[1]){45}};
static string s279 = {1, (char[1]){42}};
static string s280 = {1, (char[1]){47}};
static string s281 = {1, (char[1]){124}};
static string s282 = {2, (char[2]){124, 124}};
static string s283 = {2, (char[2]){38, 38}};
static string s284 = {1, (char[1]){62}};
static string s285 = {2, (char[2]){62, 61}};
static string s286 = {1, (char[1]){60}};
static string s287 = {2, (char[2]){60, 61}};
static string s288 = {2, (char[2]){61, 61}};
static string s289 = {2, (char[2]){33, 61}};
static string s290 = {1, (char[1]){38}};
static string s291 = {1, (char[1]){61}};
static string s292 = {2, (char[2]){91, 93}};
static string s293 = {1, (char[1]){46}};
static string s294 = {1, (char[1]){33}};
static string s295 = {1, (char[1]){38}};
static string s296 = {2, (char[2]){60, 60}};
static string s297 = {2, (char[2]){62, 62}};
static string s298 = {1, (char[1]){94}};
static string s299 = {1, (char[1]){126}};
static string s300 = {2, (char[2]){43, 61}};
static string s301 = {2, (char[2]){45, 61}};
static string s302 = {2, (char[2]){46, 42}};
static string s303 = {1, (char[1]){37}};
static string s304 = {23, (char[23]){112, 114, 105, 110, 116, 32, 102, 111, 114, 32, 103, 101, 116, 95, 111, 112, 95, 115, 116, 114, 105, 110, 103}};
static string s305 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s306 = {16, (char[16]){85, 110, 107, 110, 111, 119, 110, 32, 79, 112, 101, 114, 97, 116, 111, 114}};
static string s307 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s308 = {18, (char[18]){85, 110, 107, 110, 111, 119, 110, 32, 79, 112, 101, 114, 97, 116, 111, 114, 32, 39}};
static string s309 = {1, (char[1]){39}};
static string s310 = {0, (char[0]){}};
static string s311 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s312 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s313 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s314 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s315 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s316 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s317 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s318 = {16, (char[16]){95, 95, 108, 97, 99, 101, 95, 118, 97, 114, 105, 97, 100, 105, 99, 95}};
static string s319 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s320 = {36, (char[36]){118, 97, 114, 105, 97, 100, 105, 99, 32, 112, 114, 111, 99, 101, 100, 117, 114, 101, 115, 32, 109, 117, 115, 116, 32, 104, 97, 118, 101, 32, 97, 32, 98, 111, 100, 121}};
static string s321 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s322 = {35, (char[35]){87, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 101, 118, 101, 114, 32, 101, 110, 99, 111, 117, 110, 116, 101, 114, 32, 116, 104, 105, 115, 32, 104, 101, 114, 101}};
static string s323 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s324 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s325 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s326 = {50, (char[50]){69, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108, 32, 115, 99, 111, 112, 101}};
static string s327 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s328 = {50, (char[50]){69, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108, 32, 115, 99, 111, 112, 101}};
static string s329 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s330 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s331 = {19, (char[19]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 111, 107, 101, 110, 58, 32, 39}};
static string s332 = {1, (char[1]){39}};
static string s333 = {0, (char[0]){}};
static string s334 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s335 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s336 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s337 = {50, (char[50]){69, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108, 32, 115, 99, 111, 112, 101}};
static string s338 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s339 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s340 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s341 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s342 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s343 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s344 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s345 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s346 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s347 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s348 = {21, (char[21]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 99, 111, 109, 109, 97, 32, 104, 101, 114, 101}};
static string s349 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s350 = {41, (char[41]){104, 97, 110, 100, 108, 101, 32, 116, 104, 101, 32, 111, 116, 104, 101, 114, 32, 107, 105, 110, 100, 115, 32, 111, 102, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s351 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s352 = {19, (char[19]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 111, 107, 101, 110, 58, 32, 39}};
static string s353 = {1, (char[1]){39}};
static string s354 = {0, (char[0]){}};
static string s355 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s356 = {64, (char[64]){91, 69, 82, 82, 79, 82, 93, 58, 32, 85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 67, 108, 111, 115, 101, 32, 67, 117, 114, 108, 121, 32, 66, 114, 97, 99, 107, 101, 116, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108, 32, 115, 99, 111, 112, 101}};
static string s357 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s358 = {45, (char[45]){100, 101, 102, 101, 114, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 97, 108, 108, 111, 119, 101, 100, 32, 97, 116, 32, 116, 111, 112, 32, 108, 101, 118, 101, 108}};
static string s359 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s360 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s361 = {27, (char[27]){109, 97, 108, 102, 111, 114, 109, 101, 100, 32, 105, 110, 99, 108, 117, 100, 101, 32, 100, 105, 114, 101, 99, 116, 105, 118, 101}};
static string s362 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s363 = {26, (char[26]){101, 120, 112, 101, 99, 116, 101, 100, 32, 39, 59, 39, 32, 97, 102, 116, 101, 114, 32, 105, 110, 99, 108, 117, 100, 101}};
static string s364 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s365 = {13, (char[13]){117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114}};
static string s366 = {14, (char[14]){117, 110, 115, 105, 103, 110, 101, 100, 32, 115, 104, 111, 114, 116}};
static string s367 = {12, (char[12]){117, 110, 115, 105, 103, 110, 101, 100, 32, 105, 110, 116}};
static string s368 = {13, (char[13]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103}};
static string s369 = {4, (char[4]){99, 104, 97, 114}};
static string s370 = {5, (char[5]){115, 104, 111, 114, 116}};
static string s371 = {3, (char[3]){105, 110, 116}};
static string s372 = {4, (char[4]){108, 111, 110, 103}};
static string s373 = {4, (char[4]){98, 111, 111, 108}};
static string s374 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s375 = {9, (char[9]){118, 111, 105, 100, 95, 112, 116, 114, 95}};
static string s376 = {5, (char[5]){118, 111, 105, 100, 42}};
static string s377 = {13, (char[13]){85, 78, 75, 78, 79, 87, 78, 32, 84, 89, 80, 69, 32}};
static string s378 = {14, (char[14]){85, 110, 104, 97, 110, 100, 108, 101, 100, 32, 84, 89, 80, 69}};
static string s379 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s380 = {5, (char[5]){95, 112, 116, 114, 95}};
static string s381 = {1, (char[1]){42}};
static string s382 = {4, (char[4]){118, 111, 105, 100}};
static string s383 = {6, (char[6]){95, 100, 97, 114, 114, 95}};
static string s384 = {24, (char[24]){103, 101, 116, 95, 99, 95, 116, 121, 112, 101, 32, 40, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 41}};
static string s385 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s386 = {29, (char[29]){103, 101, 116, 95, 99, 95, 116, 121, 112, 101, 32, 40, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 41}};
static string s387 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s388 = {45, (char[45]){97, 110, 32, 117, 110, 114, 101, 115, 111, 108, 118, 101, 100, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 114, 101, 97, 99, 104, 101, 100, 32, 103, 101, 116, 95, 99, 95, 116, 121, 112, 101}};
static string s389 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s390 = {9, (char[9]){95, 95, 108, 97, 99, 101, 95, 109, 95}};
static string s391 = {2, (char[2]){95, 95}};
static string s392 = {0, (char[0]){}};
static string s393 = {1, (char[1]){47}};
static string s394 = {1, (char[1]){46}};
static string s395 = {2, (char[2]){46, 46}};
static string s396 = {5, (char[5]){46, 108, 97, 99, 101}};
static string s397 = {1, (char[1]){46}};
static string s398 = {4, (char[4]){108, 97, 99, 101}};
static string s399 = {3, (char[3]){115, 116, 100}};
static string s400 = {6, (char[6]){115, 116, 100, 108, 105, 98}};
static string s401 = {3, (char[3]){108, 105, 98}};
static string s402 = {0, (char[0]){}};
static string s403 = {32, (char[32]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 101, 110, 100, 32, 111, 102, 32, 102, 105, 108, 101, 32, 105, 110, 32, 105, 109, 112, 111, 114, 116}};
static string s404 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s405 = {0, (char[0]){}};
static string s406 = {0, (char[0]){}};
static string s407 = {41, (char[41]){69, 120, 112, 101, 99, 116, 101, 100, 32, 109, 111, 100, 117, 108, 101, 32, 110, 97, 109, 101, 32, 111, 114, 32, 112, 97, 116, 104, 32, 97, 102, 116, 101, 114, 32, 105, 109, 112, 111, 114, 116}};
static string s408 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s409 = {2, (char[2]){97, 115}};
static string s410 = {25, (char[25]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 108, 105, 97, 115, 32, 97, 102, 116, 101, 114, 32, 39, 97, 115, 39}};
static string s411 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s412 = {30, (char[30]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 108, 105, 97, 115, 32, 110, 97, 109, 101, 32, 97, 102, 116, 101, 114, 32, 39, 97, 115, 39}};
static string s413 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s414 = {32, (char[32]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 101, 110, 100, 32, 111, 102, 32, 102, 105, 108, 101, 32, 105, 110, 32, 105, 109, 112, 111, 114, 116}};
static string s415 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s416 = {47, (char[47]){67, 97, 110, 110, 111, 116, 32, 99, 111, 109, 98, 105, 110, 101, 32, 39, 97, 115, 39, 32, 97, 108, 105, 97, 115, 32, 119, 105, 116, 104, 32, 115, 101, 108, 101, 99, 116, 105, 118, 101, 32, 105, 109, 112, 111, 114, 116}};
static string s417 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s418 = {0, (char[0]){}};
static string s419 = {32, (char[32]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 101, 110, 100, 32, 111, 102, 32, 102, 105, 108, 101, 32, 105, 110, 32, 105, 109, 112, 111, 114, 116}};
static string s420 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s421 = {42, (char[42]){69, 120, 112, 101, 99, 116, 101, 100, 32, 97, 32, 115, 121, 109, 98, 111, 108, 32, 110, 97, 109, 101, 32, 105, 110, 32, 115, 101, 108, 101, 99, 116, 105, 118, 101, 32, 105, 109, 112, 111, 114, 116}};
static string s422 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s423 = {25, (char[25]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 59, 39, 32, 97, 102, 116, 101, 114, 32, 105, 109, 112, 111, 114, 116}};
static string s424 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s425 = {39, (char[39]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 44, 39, 32, 111, 114, 32, 39, 59, 39, 32, 105, 110, 32, 115, 101, 108, 101, 99, 116, 105, 118, 101, 32, 105, 109, 112, 111, 114, 116}};
static string s426 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s427 = {44, (char[44]){69, 120, 112, 101, 99, 116, 101, 100, 32, 39, 59, 39, 32, 111, 114, 32, 39, 58, 39, 32, 97, 102, 116, 101, 114, 32, 105, 109, 112, 111, 114, 116, 32, 109, 111, 100, 117, 108, 101, 32, 110, 97, 109, 101}};
static string s428 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s429 = {21, (char[21]){73, 109, 112, 111, 114, 116, 32, 99, 121, 99, 108, 101, 32, 100, 101, 116, 101, 99, 116, 101, 100}};
static string s430 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s431 = {26, (char[26]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 109, 111, 100, 117, 108, 101, 32, 102, 105, 108, 101}};
static string s432 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s433 = {6, (char[6]){99, 111, 114, 101, 95, 95}};
static string s434 = {0, (char[0]){}};
static string s435 = {21, (char[21]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 109, 111, 100, 117, 108, 101}};
static string s436 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s437 = {4, (char[4]){99, 111, 114, 101}};
static string s438 = {0, (char[0]){}};
static string s439 = {36, (char[36]){83, 121, 109, 98, 111, 108, 32, 110, 111, 116, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 109, 111, 100, 117, 108, 101, 32, 110, 97, 109, 101, 115, 112, 97, 99, 101}};
static string s440 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s441 = {35, (char[35]){83, 121, 109, 98, 111, 108, 32, 110, 111, 116, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 105, 109, 112, 111, 114, 116, 101, 100, 32, 109, 111, 100, 117, 108, 101}};
static string s442 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s443 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s444 = {6, (char[6]){99, 111, 114, 101, 95, 95}};
static string s445 = {4, (char[4]){109, 97, 105, 110}};
static string s446 = {4, (char[4]){116, 114, 117, 101}};
static string s447 = {5, (char[5]){102, 97, 108, 115, 101}};
static string s448 = {6, (char[6]){99, 111, 114, 101, 95, 95}};
static string s449 = {4, (char[4]){109, 97, 105, 110}};
static string s450 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s451 = {4, (char[4]){99, 111, 114, 101}};
static string s452 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s453 = {4, (char[4]){99, 111, 114, 101}};
static string s454 = {24, (char[24]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 99, 111, 114, 101, 46, 108, 97, 99, 101}};
static string s455 = {12, (char[12]){109, 111, 100, 117, 108, 101, 115, 46, 108, 97, 99, 101}};
static string s456 = {19, (char[19]){85, 110, 107, 110, 111, 119, 110, 32, 116, 121, 112, 101, 32, 110, 97, 109, 101, 32, 39}};
static string s457 = {1, (char[1]){39}};
static string s458 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s459 = {6, (char[6]){112, 114, 105, 110, 116, 102}};
static string s460 = {6, (char[6]){99, 97, 108, 108, 111, 99}};
static string s461 = {6, (char[6]){109, 97, 108, 108, 111, 99}};
static string s462 = {6, (char[6]){115, 105, 122, 101, 111, 102}};
static string s463 = {7, (char[7]){115, 112, 114, 105, 110, 116, 102}};
static string s464 = {12, (char[12]){97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100}};
static string s465 = {10, (char[10]){97, 114, 114, 97, 121, 95, 102, 114, 101, 101}};
static string s466 = {12, (char[12]){97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101}};
static string s467 = {12, (char[12]){97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116}};
static string s468 = {9, (char[9]){97, 114, 114, 97, 121, 95, 110, 101, 119}};
static string s469 = {10, (char[10]){97, 114, 114, 97, 121, 95, 115, 105, 122, 101}};
static string s470 = {15, (char[15]){97, 114, 114, 97, 121, 95, 116, 121, 112, 101, 95, 115, 105, 122, 101}};
static string s471 = {56, (char[56]){72, 97, 110, 100, 108, 101, 32, 111, 116, 104, 101, 114, 32, 116, 121, 112, 101, 115, 32, 40, 109, 97, 121, 98, 101, 63, 41, 40, 116, 104, 105, 115, 32, 99, 111, 117, 108, 100, 32, 97, 108, 115, 111, 32, 98, 101, 32, 97, 110, 32, 101, 114, 114, 111, 114, 41}};
static string s472 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s473 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s474 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s475 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s476 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s477 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s478 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s479 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s480 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s481 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s482 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s483 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s484 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s485 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s486 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s487 = {68, (char[68]){84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 97, 115, 32, 97, 112, 112, 101, 97, 114, 101, 100, 32, 119, 105, 116, 104, 111, 117, 116, 32, 98, 101, 105, 110, 103, 32, 114, 101, 115, 111, 108, 118, 101, 100, 44, 32, 115, 111, 109, 101, 116, 104, 105, 110, 103, 32, 105, 115, 32, 119, 114, 111, 110, 103}};
static string s488 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s489 = {80, (char[80]){84, 104, 101, 32, 115, 116, 114, 117, 99, 116, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 98, 101, 32, 109, 97, 114, 107, 101, 100, 32, 97, 115, 32, 97, 32, 99, 104, 111, 105, 99, 101, 32, 98, 101, 102, 111, 114, 101, 32, 101, 110, 116, 101, 114, 105, 110, 103, 32, 116, 104, 105, 115, 32, 112, 114, 111, 99, 101, 100, 117, 114, 101}};
static string s490 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s491 = {48, (char[48]){67, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 104, 97, 118, 101, 32, 111, 110, 108, 121, 32, 111, 110, 101, 32, 118, 97, 108, 117, 101}};
static string s492 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s493 = {73, (char[73]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 116, 121, 112, 101, 32, 115, 112, 101, 99, 105, 102, 105, 101, 100, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110}};
static string s494 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s495 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s496 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s497 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s498 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s499 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s500 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s501 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s502 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s503 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s504 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s505 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s506 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s507 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s508 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s509 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s510 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s511 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s512 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s513 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s514 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s515 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s516 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s517 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s518 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s519 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s520 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s521 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s522 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s523 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s524 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s525 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s526 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s527 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s528 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s529 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s530 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s531 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s532 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s533 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s534 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s535 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s536 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s537 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s538 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s539 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s540 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s541 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s542 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s543 = {41, (char[41]){84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 105, 110, 32, 99, 104, 101, 99, 107, 95, 116, 121, 112, 101, 115}};
static string s544 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s545 = {29, (char[29]){117, 110, 104, 97, 110, 100, 108, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 104, 101, 99, 107, 95, 116, 121, 112, 101, 115}};
static string s546 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s547 = {40, (char[40]){67, 97, 110, 110, 111, 116, 32, 112, 114, 111, 118, 105, 100, 101, 32, 97, 32, 110, 117, 108, 108, 32, 97, 114, 114, 97, 121, 32, 116, 111, 32, 97, 114, 114, 97, 121, 95, 103, 101, 116}};
static string s548 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s549 = {27, (char[27]){105, 110, 118, 97, 108, 105, 100, 32, 105, 110, 100, 101, 120, 32, 102, 111, 114, 32, 97, 114, 114, 97, 121, 95, 103, 101, 116}};
static string s550 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s551 = {0, (char[0]){}};
static string s552 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s553 = {0, (char[0]){}};
static string s554 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s555 = {0, (char[0]){}};
static string s556 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s557 = {0, (char[0]){}};
static string s558 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s559 = {0, (char[0]){}};
static string s560 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s561 = {0, (char[0]){}};
static string s562 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s563 = {0, (char[0]){}};
static string s564 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s565 = {0, (char[0]){}};
static string s566 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s567 = {0, (char[0]){}};
static string s568 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s569 = {0, (char[0]){}};
static string s570 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s571 = {0, (char[0]){}};
static string s572 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s573 = {0, (char[0]){}};
static string s574 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s575 = {0, (char[0]){}};
static string s576 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s577 = {38, (char[38]){67, 97, 110, 32, 111, 110, 108, 121, 32, 115, 117, 112, 112, 108, 121, 32, 103, 101, 110, 101, 114, 105, 99, 32, 102, 117, 110, 99, 116, 105, 111, 110, 115, 32, 104, 101, 114, 101}};
static string s578 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s579 = {0, (char[0]){}};
static string s580 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s581 = {0, (char[0]){}};
static string s582 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s583 = {0, (char[0]){}};
static string s584 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s585 = {0, (char[0]){}};
static string s586 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s587 = {0, (char[0]){}};
static string s588 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s589 = {0, (char[0]){}};
static string s590 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s591 = {0, (char[0]){}};
static string s592 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s593 = {0, (char[0]){}};
static string s594 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s595 = {0, (char[0]){}};
static string s596 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s597 = {0, (char[0]){}};
static string s598 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s599 = {0, (char[0]){}};
static string s600 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s601 = {0, (char[0]){}};
static string s602 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s603 = {0, (char[0]){}};
static string s604 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s605 = {0, (char[0]){}};
static string s606 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s607 = {0, (char[0]){}};
static string s608 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s609 = {0, (char[0]){}};
static string s610 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s611 = {69, (char[69]){84, 79, 68, 79, 58, 32, 78, 101, 101, 100, 32, 116, 111, 32, 115, 111, 114, 116, 32, 111, 117, 116, 32, 103, 101, 110, 101, 114, 105, 99, 115, 32, 119, 104, 101, 110, 32, 116, 104, 101, 32, 112, 114, 111, 99, 32, 100, 101, 99, 108, 32, 104, 97, 115, 32, 100, 101, 102, 97, 117, 108, 116, 32, 118, 97, 108, 117, 101, 115}};
static string s612 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s613 = {0, (char[0]){}};
static string s614 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s615 = {37, (char[37]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 105, 110, 102, 101, 114, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116}};
static string s616 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s617 = {1, (char[1]){95}};
static string s618 = {1, (char[1]){95}};
static string s619 = {0, (char[0]){}};
static string s620 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s621 = {0, (char[0]){}};
static string s622 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s623 = {0, (char[0]){}};
static string s624 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s625 = {0, (char[0]){}};
static string s626 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s627 = {0, (char[0]){}};
static string s628 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s629 = {51, (char[51]){116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 32, 109, 117, 115, 116, 32, 97, 108, 114, 101, 97, 100, 121, 32, 98, 101, 32, 114, 101, 115, 111, 108, 118, 101, 100, 32, 98, 121, 32, 116, 104, 105, 115, 32, 112, 111, 105, 110, 116}};
static string s630 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s631 = {0, (char[0]){}};
static string s632 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s633 = {0, (char[0]){}};
static string s634 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s635 = {0, (char[0]){}};
static string s636 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s637 = {0, (char[0]){}};
static string s638 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s639 = {0, (char[0]){}};
static string s640 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s641 = {0, (char[0]){}};
static string s642 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s643 = {0, (char[0]){}};
static string s644 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s645 = {0, (char[0]){}};
static string s646 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s647 = {0, (char[0]){}};
static string s648 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s649 = {0, (char[0]){}};
static string s650 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s651 = {0, (char[0]){}};
static string s652 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s653 = {40, (char[40]){83, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 99, 97, 108, 108, 101, 100, 32, 119, 105, 116, 104, 32, 110, 111, 110, 32, 80, 114, 111, 99, 32, 116, 121, 112, 101, 115}};
static string s654 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s655 = {6, (char[6]){108, 101, 110, 103, 116, 104}};
static string s656 = {3, (char[3]){112, 116, 114}};
static string s657 = {4, (char[4]){116, 114, 117, 101}};
static string s658 = {5, (char[5]){102, 97, 108, 115, 101}};
static string s659 = {34, (char[34]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 112, 114, 111, 99, 32, 40, 108, 111, 111, 107, 117, 112, 95, 110, 97, 109, 101, 41, 10}};
static string s660 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s661 = {48, (char[48]){84, 111, 111, 32, 102, 101, 119, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s662 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s663 = {49, (char[49]){84, 111, 111, 32, 109, 97, 110, 121, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s664 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s665 = {36, (char[36]){71, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s666 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s667 = {42, (char[42]){116, 111, 111, 32, 109, 97, 110, 121, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 115, 116, 114, 117, 99, 116, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114}};
static string s668 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s669 = {22, (char[22]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 112, 111, 105, 110, 116, 101, 114, 115}};
static string s670 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s671 = {18, (char[18]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 112, 114, 111, 99}};
static string s672 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s673 = {19, (char[19]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 97, 114, 114, 97, 121}};
static string s674 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s675 = {28, (char[28]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 100, 121, 110, 97, 109, 105, 99, 32, 97, 114, 114, 97, 121, 115}};
static string s676 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s677 = {20, (char[20]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 99, 104, 111, 105, 99, 101}};
static string s678 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s679 = {27, (char[27]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s680 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s681 = {20, (char[20]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 99, 117, 115, 116, 111, 109}};
static string s682 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s683 = {23, (char[23]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110}};
static string s684 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s685 = {69, (char[69]){67, 117, 115, 116, 111, 109, 32, 84, 121, 112, 101, 32, 68, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 115, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 118, 97, 114, 105, 97, 98, 108, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 115}};
static string s686 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s687 = {36, (char[36]){71, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s688 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s689 = {21, (char[21]){84, 121, 112, 101, 32, 105, 110, 102, 101, 114, 101, 110, 99, 101, 32, 102, 97, 105, 108, 101, 100}};
static string s690 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s691 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s692 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s693 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s694 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s695 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s696 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s697 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s698 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s699 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s700 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s701 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s702 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s703 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s704 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s705 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s706 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s707 = {73, (char[73]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32}};
static string s708 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s709 = {73, (char[73]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32}};
static string s710 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s711 = {70, (char[70]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32}};
static string s712 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s713 = {71, (char[71]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32}};
static string s714 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s715 = {79, (char[79]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32}};
static string s716 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s717 = {72, (char[72]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 32}};
static string s718 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s719 = {77, (char[77]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 32}};
static string s720 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s721 = {72, (char[72]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 32}};
static string s722 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s723 = {56, (char[56]){116, 121, 112, 101, 32, 105, 110, 32, 109, 97, 116, 99, 104, 32, 115, 117, 98, 106, 101, 99, 116, 32, 104, 97, 115, 32, 110, 111, 116, 32, 98, 101, 101, 110, 32, 114, 101, 115, 111, 108, 118, 101, 100, 32, 115, 117, 99, 99, 101, 115, 115, 102, 117, 108, 108, 121}};
static string s724 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s725 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s726 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s727 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s728 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s729 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s730 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s731 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s732 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s733 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s734 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s735 = {21, (char[21]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 104, 111, 105, 99, 101}};
static string s736 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s737 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s738 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s739 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s740 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s741 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s742 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s743 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s744 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s745 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s746 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s747 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s748 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s749 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s750 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s751 = {51, (char[51]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 32, 40, 110, 111, 116, 32, 97, 32, 116, 121, 112, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 41}};
static string s752 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s753 = {51, (char[51]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 32, 40, 110, 111, 116, 32, 97, 32, 116, 121, 112, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 41}};
static string s754 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s755 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s756 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s757 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s758 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s759 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s760 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s761 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s762 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s763 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s764 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s765 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s766 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s767 = {21, (char[21]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 104, 111, 105, 99, 101}};
static string s768 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s769 = {27, (char[27]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 32, 104, 101, 114, 101}};
static string s770 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s771 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s772 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s773 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s774 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s775 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s776 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s777 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s778 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s779 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s780 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s781 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s782 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s783 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s784 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s785 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s786 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s787 = {11, (char[11]){95, 95, 66, 85, 73, 76, 84, 73, 78, 95, 95}};
static string s788 = {27, (char[27]){85, 110, 100, 101, 102, 105, 110, 101, 100, 32, 84, 121, 112, 101, 32, 105, 110, 32, 77, 97, 116, 99, 104, 32, 97, 114, 109}};
static string s789 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s790 = {27, (char[27]){85, 110, 100, 101, 102, 105, 110, 101, 100, 32, 84, 121, 112, 101, 32, 105, 110, 32, 77, 97, 116, 99, 104, 32, 97, 114, 109}};
static string s791 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s792 = {53, (char[53]){82, 101, 115, 101, 114, 118, 101, 95, 83, 116, 97, 116, 101, 109, 101, 110, 116, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 112, 114, 101, 115, 101, 110, 116, 32, 105, 110, 32, 97, 32, 102, 111, 114, 32, 105, 110, 105, 116}};
static string s793 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s794 = {44, (char[44]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s795 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s796 = {41, (char[41]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s797 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s798 = {42, (char[42]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s799 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s800 = {50, (char[50]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s801 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s802 = {43, (char[43]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s803 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s804 = {48, (char[48]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s805 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s806 = {0, (char[0]){}};
static string s807 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s808 = {0, (char[0]){}};
static string s809 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s810 = {58, (char[58]){77, 97, 116, 99, 104, 32, 97, 114, 109, 32, 100, 111, 101, 115, 32, 110, 111, 116, 32, 110, 97, 109, 101, 32, 97, 32, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s811 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s812 = {52, (char[52]){77, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 101, 120, 104, 97, 117, 115, 116, 105, 118, 101, 32, 102, 111, 114, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s813 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s814 = {42, (char[42]){109, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 100, 111, 32, 110, 111, 116, 32, 109, 97, 116, 99, 104, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 102, 105, 101, 108, 100, 115}};
static string s815 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s816 = {84, (char[84]){77, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 101, 120, 104, 97, 117, 115, 116, 105, 118, 101, 44, 32, 110, 101, 101, 100, 115, 32, 116, 111, 32, 99, 111, 118, 101, 114, 32, 97, 108, 108, 32, 97, 114, 109, 115, 32, 111, 102, 32, 116, 104, 101, 32, 117, 110, 100, 101, 114, 108, 121, 105, 110, 103, 32, 67, 104, 111, 105, 99, 101, 32, 84, 121, 112, 101}};
static string s817 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s818 = {39, (char[39]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 97, 114, 109, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 100, 101, 102, 105, 110, 105, 116, 105, 111, 110}};
static string s819 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s820 = {34, (char[34]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 112, 114, 111, 99, 32, 40, 108, 111, 111, 107, 117, 112, 95, 110, 97, 109, 101, 41, 10}};
static string s821 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s822 = {2, (char[2]){46, 47}};
static string s823 = {1, (char[1]){58}};
static string s824 = {1, (char[1]){58}};
static string s825 = {28, (char[28]){58, 32, 87, 65, 82, 78, 73, 78, 71, 58, 32, 114, 101, 115, 117, 108, 116, 32, 102, 111, 114, 32, 99, 97, 108, 108, 32, 39}};
static string s826 = {13, (char[13]){39, 32, 105, 115, 32, 110, 111, 116, 32, 117, 115, 101, 100}};
static string s827 = {79, (char[79]){82, 101, 115, 101, 114, 118, 101, 95, 83, 116, 97, 116, 101, 109, 101, 110, 116, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 112, 114, 101, 115, 101, 110, 116, 32, 105, 110, 32, 116, 104, 101, 32, 98, 108, 111, 99, 107, 110, 111, 100, 101, 32, 100, 117, 114, 105, 110, 103, 32, 115, 116, 97, 116, 105, 99, 32, 97, 110, 97, 108, 121, 115, 105, 115}};
static string s828 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s829 = {0, (char[0]){}};
static string s830 = {0, (char[0]){}};
static string s831 = {2, (char[2]){117, 56}};
static string s832 = {3, (char[3]){117, 49, 54}};
static string s833 = {3, (char[3]){117, 51, 50}};
static string s834 = {3, (char[3]){117, 54, 52}};
static string s835 = {2, (char[2]){105, 56}};
static string s836 = {3, (char[3]){105, 49, 54}};
static string s837 = {3, (char[3]){105, 51, 50}};
static string s838 = {3, (char[3]){105, 54, 52}};
static string s839 = {4, (char[4]){98, 111, 111, 108}};
static string s840 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s841 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s842 = {2, (char[2]){117, 56}};
static string s843 = {3, (char[3]){117, 49, 54}};
static string s844 = {3, (char[3]){117, 51, 50}};
static string s845 = {3, (char[3]){117, 54, 52}};
static string s846 = {2, (char[2]){105, 56}};
static string s847 = {3, (char[3]){105, 49, 54}};
static string s848 = {3, (char[3]){105, 51, 50}};
static string s849 = {3, (char[3]){105, 54, 52}};
static string s850 = {4, (char[4]){98, 111, 111, 108}};
static string s851 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s852 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s853 = {34, (char[34]){85, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s854 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s855 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s856 = {26, (char[26]){118, 97, 114, 105, 97, 100, 105, 99, 32, 112, 114, 111, 99, 32, 116, 121, 112, 101, 32, 109, 105, 115, 115, 105, 110, 103}};
static string s857 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s858 = {57, (char[57]){84, 111, 111, 32, 102, 101, 119, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s859 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s860 = {38, (char[38]){118, 97, 114, 105, 97, 100, 105, 99, 32, 103, 101, 110, 101, 114, 97, 116, 101, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 109, 105, 115, 115, 105, 110, 103}};
static string s861 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s862 = {38, (char[38]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 105, 110, 102, 101, 114, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s863 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s864 = {20, (char[20]){85, 110, 107, 110, 111, 119, 110, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101}};
static string s865 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s866 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s867 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s868 = {47, (char[47]){87, 114, 111, 110, 103, 32, 110, 117, 109, 98, 101, 114, 32, 111, 102, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 102, 111, 114, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101}};
static string s869 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s870 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s871 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s872 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s873 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s874 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s875 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s876 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s877 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s878 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s879 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s880 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s881 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s882 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s883 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s884 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s885 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s886 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s887 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s888 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s889 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s890 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s891 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s892 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s893 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s894 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s895 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s896 = {61, (char[61]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115}};
static string s897 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s898 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32}};
static string s899 = {2, (char[2]){59, 10}};
static string s900 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s901 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s902 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32}};
static string s903 = {2, (char[2]){59, 10}};
static string s904 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s905 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s906 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s907 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s908 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s909 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s910 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s911 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s912 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s913 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s914 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s915 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s916 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s917 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s918 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s919 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s920 = {7, (char[7]){115, 116, 114, 117, 99, 116, 32}};
static string s921 = {3, (char[3]){32, 123, 10}};
static string s922 = {10, (char[10]){105, 110, 116, 32, 95, 116, 97, 103, 59, 10}};
static string s923 = {8, (char[8]){117, 110, 105, 111, 110, 32, 123, 10}};
static string s924 = {2, (char[2]){32, 95}};
static string s925 = {2, (char[2]){59, 10}};
static string s926 = {3, (char[3]){125, 59, 10}};
static string s927 = {3, (char[3]){125, 59, 10}};
static string s928 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s929 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s930 = {7, (char[7]){115, 116, 114, 117, 99, 116, 32}};
static string s931 = {3, (char[3]){32, 123, 10}};
static string s932 = {2, (char[2]){59, 10}};
static string s933 = {3, (char[3]){125, 59, 10}};
static string s934 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s935 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s936 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s937 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s938 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 101, 110, 117, 109, 32, 123, 10}};
static string s939 = {14, (char[14]){32, 32, 32, 102, 97, 108, 115, 101, 32, 61, 32, 48, 44, 10}};
static string s940 = {12, (char[12]){32, 32, 32, 116, 114, 117, 101, 32, 61, 32, 49, 10}};
static string s941 = {10, (char[10]){125, 32, 95, 95, 66, 111, 111, 108, 59, 10}};
static string s942 = {15, (char[15]){35, 100, 101, 102, 105, 110, 101, 32, 78, 85, 76, 76, 32, 48, 10}};
static string s943 = {20, (char[20]){35, 100, 101, 102, 105, 110, 101, 32, 98, 111, 111, 108, 32, 95, 95, 66, 111, 111, 108, 10}};
static string s944 = {20, (char[20]){35, 100, 101, 102, 105, 110, 101, 32, 102, 97, 108, 115, 101, 32, 102, 97, 108, 115, 101, 10}};
static string s945 = {18, (char[18]){35, 100, 101, 102, 105, 110, 101, 32, 116, 114, 117, 101, 32, 116, 114, 117, 101, 10}};
static string s946 = {41, (char[41]){101, 120, 116, 101, 114, 110, 32, 105, 110, 116, 32, 112, 114, 105, 110, 116, 102, 40, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 109, 116, 44, 32, 46, 46, 46, 41, 59, 10}};
static string s947 = {56, (char[56]){101, 120, 116, 101, 114, 110, 32, 105, 110, 116, 32, 115, 112, 114, 105, 110, 116, 102, 40, 99, 104, 97, 114, 42, 32, 115, 116, 114, 44, 32, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 111, 114, 109, 97, 116, 44, 32, 46, 46, 46, 41, 59, 10}};
static string s948 = {15, (char[15]){118, 111, 105, 100, 32, 95, 115, 116, 97, 114, 116, 40, 41, 59, 10}};
static string s949 = {4, (char[4]){109, 97, 105, 110}};
static string s950 = {16, (char[16]){118, 111, 105, 100, 32, 95, 108, 97, 99, 101, 95, 109, 97, 105, 110, 40}};
static string s951 = {12, (char[12]){9, 95, 108, 97, 99, 101, 95, 109, 97, 105, 110, 40}};
static string s952 = {4, (char[4]){97, 114, 103, 118}};
static string s953 = {6, (char[6]){99, 104, 97, 114, 42, 42}};
static string s954 = {2, (char[2]){44, 32}};
static string s955 = {2, (char[2]){44, 32}};
static string s956 = {3, (char[3]){41, 59, 10}};
static string s957 = {2, (char[2]){59, 10}};
static string s958 = {5, (char[5]){118, 111, 105, 100, 32}};
static string s959 = {2, (char[2]){44, 32}};
static string s960 = {2, (char[2]){44, 32}};
static string s961 = {2, (char[2]){42, 32}};
static string s962 = {19, (char[19]){44, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s963 = {3, (char[3]){41, 59, 10}};
static string s964 = {14, (char[14]){115, 116, 97, 116, 105, 99, 32, 115, 116, 114, 105, 110, 103, 32}};
static string s965 = {4, (char[4]){32, 61, 32, 123}};
static string s966 = {8, (char[8]){44, 32, 40, 99, 104, 97, 114, 91}};
static string s967 = {3, (char[3]){93, 41, 123}};
static string s968 = {2, (char[2]){44, 32}};
static string s969 = {4, (char[4]){125, 125, 59, 10}};
static string s970 = {34, (char[34]){105, 110, 116, 32, 109, 97, 105, 110, 40, 105, 110, 116, 32, 97, 114, 103, 99, 44, 32, 99, 104, 97, 114, 42, 42, 32, 97, 114, 103, 118, 41, 32, 123, 10}};
static string s971 = {3, (char[3]){125, 10, 10}};
static string s972 = {2, (char[2]){99, 99}};
static string s973 = {8, (char[8]){45, 115, 116, 100, 61, 99, 57, 57}};
static string s974 = {12, (char[12]){45, 102, 110, 111, 45, 98, 117, 105, 108, 116, 105, 110}};
static string s975 = {5, (char[5]){45, 103, 103, 100, 98}};
static string s976 = {2, (char[2]){45, 111}};
static string s977 = {2, (char[2]){99, 99}};
static string s978 = {4, (char[4]){32, 32, 32, 32}};
static string s979 = {6, (char[6]){101, 120, 116, 101, 114, 110}};
static string s980 = {6, (char[6]){115, 116, 97, 116, 105, 99}};
static string s981 = {5, (char[5]){99, 111, 110, 115, 116}};
static string s982 = {65, (char[65]){85, 110, 107, 110, 111, 119, 110, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 32, 115, 117, 112, 112, 108, 105, 101, 100, 32, 104, 101, 114, 101, 32, 40, 116, 104, 105, 115, 32, 115, 104, 111, 117, 108, 100, 32, 104, 97, 118, 101, 32, 102, 97, 105, 108, 101, 100, 32, 101, 97, 114, 108, 105, 101, 114, 41}};
static string s983 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s984 = {34, (char[34]){35, 100, 101, 102, 105, 110, 101, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 49, 48, 10}};
static string s985 = {17, (char[17]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32, 123, 10}};
static string s986 = {29, (char[29]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 10}};
static string s987 = {24, (char[24]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 115, 105, 122, 101, 59, 10}};
static string s988 = {28, (char[28]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 99, 97, 112, 97, 99, 105, 116, 121, 59, 10}};
static string s989 = {17, (char[17]){32, 32, 32, 32, 99, 104, 97, 114, 32, 100, 97, 116, 97, 91, 93, 59, 10}};
static string s990 = {18, (char[18]){125, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 59, 10}};
static string s991 = {612, (char[612]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100, 40, 68, 65, 44, 32, 73, 84, 69, 77, 41, 32, 100, 111, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 73, 84, 69, 77, 41, 32, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 32, 61, 32, 40, 73, 84, 69, 77, 41, 59, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 59, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 62, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 41, 32, 123, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 61, 32, 48, 41, 32, 63, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 58, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 50, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 114, 101, 97, 108, 108, 111, 99, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 59, 32, 118, 111, 105, 100, 42, 42, 32, 116, 109, 112, 32, 61, 32, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 59, 32, 42, 116, 109, 112, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 32, 125, 32, 109, 101, 109, 99, 112, 121, 40, 40, 99, 104, 97, 114, 42, 41, 68, 65, 32, 43, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 44, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 43, 43, 59, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s992 = {812, (char[812]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116, 40, 68, 65, 44, 32, 73, 84, 69, 77, 44, 32, 73, 78, 68, 69, 88, 41, 32, 100, 111, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 73, 84, 69, 77, 41, 32, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 32, 61, 32, 40, 73, 84, 69, 77, 41, 59, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 59, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 62, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 41, 32, 123, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 61, 32, 48, 41, 32, 63, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 58, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 50, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 114, 101, 97, 108, 108, 111, 99, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 59, 32, 118, 111, 105, 100, 42, 42, 32, 116, 109, 112, 32, 61, 32, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 59, 32, 42, 116, 109, 112, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 32, 125, 32, 99, 104, 97, 114, 42, 32, 100, 97, 116, 97, 32, 61, 32, 40, 99, 104, 97, 114, 42, 41, 68, 65, 59, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 32, 102, 111, 114, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 105, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 59, 32, 105, 32, 62, 32, 73, 78, 68, 69, 88, 59, 32, 105, 45, 45, 41, 32, 123, 32, 109, 101, 109, 109, 111, 118, 101, 40, 100, 97, 116, 97, 32, 43, 32, 105, 32, 42, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 44, 32, 100, 97, 116, 97, 32, 43, 32, 40, 105, 32, 45, 32, 49, 41, 32, 42, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 44, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 41, 59, 32, 125, 32, 109, 101, 109, 99, 112, 121, 40, 40, 99, 104, 97, 114, 42, 41, 68, 65, 32, 43, 32, 73, 78, 68, 69, 88, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 44, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 43, 43, 59, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s993 = {52, (char[52]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 116, 121, 112, 101, 95, 115, 105, 122, 101, 40, 68, 65, 41, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 10}};
static string s994 = {189, (char[189]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 102, 111, 114, 101, 97, 99, 104, 40, 84, 89, 80, 69, 44, 32, 73, 84, 69, 77, 44, 32, 68, 65, 41, 32, 102, 111, 114, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 97, 114, 114, 97, 121, 95, 105, 32, 61, 32, 48, 44, 32, 110, 101, 120, 116, 32, 61, 32, 49, 59, 32, 97, 114, 114, 97, 121, 95, 105, 32, 60, 32, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 41, 59, 32, 110, 101, 120, 116, 32, 61, 32, 33, 110, 101, 120, 116, 44, 32, 97, 114, 114, 97, 121, 95, 105, 43, 43, 41, 32, 102, 111, 114, 40, 84, 89, 80, 69, 32, 73, 84, 69, 77, 32, 61, 32, 68, 65, 91, 97, 114, 114, 97, 121, 95, 105, 93, 59, 32, 110, 101, 120, 116, 59, 32, 110, 101, 120, 116, 32, 61, 32, 33, 110, 101, 120, 116, 41, 10}};
static string s995 = {58, (char[58]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 84, 89, 80, 69, 41, 32, 40, 84, 89, 80, 69, 42, 41, 40, 95, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 115, 105, 122, 101, 111, 102, 40, 84, 89, 80, 69, 41, 41, 41, 10}};
static string s996 = {48, (char[48]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 68, 65, 41, 32, 95, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 41, 10}};
static string s997 = {64, (char[64]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 68, 65, 44, 32, 83, 73, 90, 69, 41, 32, 95, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 44, 32, 83, 73, 90, 69, 41, 10}};
static string s998 = {101, (char[101]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 102, 114, 101, 101, 40, 68, 65, 41, 32, 100, 111, 32, 123, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 59, 32, 102, 114, 101, 101, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 41, 59, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s999 = {42, (char[42]){118, 111, 105, 100, 42, 32, 95, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 10}};
static string s1000 = {2, (char[2]){123, 10}};
static string s1001 = {117, (char[117]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 99, 97, 108, 108, 111, 99, 40, 49, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 42, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 10}};
static string s1002 = {33, (char[33]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 32, 61, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 10}};
static string s1003 = {20, (char[20]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 61, 32, 48, 59, 10}};
static string s1004 = {24, (char[24]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 48, 59, 10}};
static string s1005 = {23, (char[23]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 10}};
static string s1006 = {2, (char[2]){125, 10}};
static string s1007 = {35, (char[35]){65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 118, 111, 105, 100, 42, 32, 100, 97, 41, 10}};
static string s1008 = {2, (char[2]){123, 10}};
static string s1009 = {66, (char[66]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 40, 40, 99, 104, 97, 114, 42, 41, 100, 97, 32, 45, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 41, 59, 10}};
static string s1010 = {2, (char[2]){125, 10}};
static string s1011 = {37, (char[37]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 95, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 118, 111, 105, 100, 42, 42, 32, 100, 97, 41, 10}};
static string s1012 = {2, (char[2]){123, 10}};
static string s1013 = {48, (char[48]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 42, 100, 97, 41, 59, 10}};
static string s1014 = {29, (char[29]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 59, 10}};
static string s1015 = {2, (char[2]){125, 10}};
static string s1016 = {51, (char[51]){118, 111, 105, 100, 32, 95, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 118, 111, 105, 100, 42, 42, 32, 100, 97, 44, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 105, 110, 116, 32, 108, 101, 110, 103, 116, 104, 41, 10}};
static string s1017 = {2, (char[2]){123, 10}};
static string s1018 = {48, (char[48]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 42, 100, 97, 41, 59, 10}};
static string s1019 = {31, (char[31]){32, 32, 32, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 61, 32, 108, 101, 110, 103, 116, 104, 59, 10}};
static string s1020 = {2, (char[2]){125, 10}};
static string s1021 = {4, (char[4]){109, 97, 105, 110}};
static string s1022 = {5, (char[5]){118, 111, 105, 100, 32}};
static string s1023 = {1, (char[1]){40}};
static string s1024 = {2, (char[2]){44, 32}};
static string s1025 = {2, (char[2]){44, 32}};
static string s1026 = {2, (char[2]){42, 32}};
static string s1027 = {19, (char[19]){44, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s1028 = {2, (char[2]){41, 10}};
static string s1029 = {1, (char[1]){41}};
static string s1030 = {2, (char[2]){59, 10}};
static string s1031 = {1, (char[1]){48}};
static string s1032 = {2, (char[2]){45, 62}};
static string s1033 = {1, (char[1]){46}};
static string s1034 = {2, (char[2]){45, 62}};
static string s1035 = {1, (char[1]){46}};
static string s1036 = {1, (char[1]){40}};
static string s1037 = {3, (char[3]){32, 43, 32}};
static string s1038 = {3, (char[3]){32, 45, 32}};
static string s1039 = {3, (char[3]){32, 42, 32}};
static string s1040 = {3, (char[3]){32, 47, 32}};
static string s1041 = {3, (char[3]){32, 124, 32}};
static string s1042 = {4, (char[4]){32, 124, 124, 32}};
static string s1043 = {4, (char[4]){32, 38, 38, 32}};
static string s1044 = {3, (char[3]){32, 62, 32}};
static string s1045 = {4, (char[4]){32, 62, 61, 32}};
static string s1046 = {3, (char[3]){32, 60, 32}};
static string s1047 = {4, (char[4]){32, 60, 61, 32}};
static string s1048 = {4, (char[4]){32, 61, 61, 32}};
static string s1049 = {4, (char[4]){32, 33, 61, 32}};
static string s1050 = {3, (char[3]){32, 38, 32}};
static string s1051 = {3, (char[3]){32, 61, 32}};
static string s1052 = {2, (char[2]){45, 62}};
static string s1053 = {1, (char[1]){46}};
static string s1054 = {42, (char[42]){65, 114, 114, 97, 121, 32, 105, 110, 100, 101, 120, 105, 110, 103, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 119, 104, 101, 114, 101}};
static string s1055 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1056 = {41, (char[41]){85, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 111, 114, 32, 39, 33, 39, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 97, 112, 112, 101, 97, 114, 32, 104, 101, 114, 101}};
static string s1057 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1058 = {41, (char[41]){85, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 111, 114, 32, 39, 38, 39, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 97, 112, 112, 101, 97, 114, 32, 104, 101, 114, 101}};
static string s1059 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1060 = {4, (char[4]){32, 60, 60, 32}};
static string s1061 = {4, (char[4]){32, 62, 62, 32}};
static string s1062 = {3, (char[3]){32, 94, 32}};
static string s1063 = {4, (char[4]){32, 43, 61, 32}};
static string s1064 = {4, (char[4]){32, 45, 61, 32}};
static string s1065 = {3, (char[3]){32, 37, 32}};
static string s1066 = {36, (char[36]){79, 112, 101, 114, 97, 116, 111, 114, 32, 99, 111, 100, 101, 103, 101, 110, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 121, 101, 116}};
static string s1067 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1068 = {1, (char[1]){41}};
static string s1069 = {10, (char[10]){97, 114, 114, 97, 121, 95, 115, 105, 122, 101}};
static string s1070 = {13, (char[13]){95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s1071 = {12, (char[12]){97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100}};
static string s1072 = {12, (char[12]){97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116}};
static string s1073 = {1, (char[1]){40}};
static string s1074 = {2, (char[2]){44, 32}};
static string s1075 = {1, (char[1]){40}};
static string s1076 = {4, (char[4]){91, 93, 41, 123}};
static string s1077 = {1, (char[1]){40}};
static string s1078 = {10, (char[10]){41, 123, 46, 95, 116, 97, 103, 32, 61, 32}};
static string s1079 = {4, (char[4]){44, 32, 46, 95}};
static string s1080 = {3, (char[3]){32, 61, 32}};
static string s1081 = {1, (char[1]){125}};
static string s1082 = {2, (char[2]){44, 32}};
static string s1083 = {3, (char[3]){125, 44, 32}};
static string s1084 = {1, (char[1]){40}};
static string s1085 = {6, (char[6]){42, 41, 48, 44, 32, 48}};
static string s1086 = {2, (char[2]){44, 32}};
static string s1087 = {1, (char[1]){41}};
static string s1088 = {1, (char[1]){94}};
static string s1089 = {1, (char[1]){38}};
static string s1090 = {1, (char[1]){33}};
static string s1091 = {1, (char[1]){126}};
static string s1092 = {1, (char[1]){38}};
static string s1093 = {1, (char[1]){91}};
static string s1094 = {1, (char[1]){93}};
static string s1095 = {1, (char[1]){42}};
static string s1096 = {1, (char[1]){40}};
static string s1097 = {1, (char[1]){41}};
static string s1098 = {62, (char[62]){110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 117, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 105, 111, 110, 32, 121, 101, 116, 32, 111, 114, 32, 105, 110, 118, 97, 108, 105, 100, 32, 117, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 105, 111, 110}};
static string s1099 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1100 = {48, (char[48]){67, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 104, 97, 118, 101, 32, 111, 110, 108, 121, 32, 111, 110, 101, 32, 118, 97, 108, 117, 101}};
static string s1101 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1102 = {8, (char[8]){46, 95, 116, 97, 103, 32, 61, 32}};
static string s1103 = {2, (char[2]){46, 95}};
static string s1104 = {30, (char[30]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 119, 97, 108, 107, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s1105 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1106 = {59, (char[59]){116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 105, 110, 32, 116, 104, 101, 32, 108, 105, 115, 116, 32, 111, 102, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116, 115, 32, 105, 110, 32, 97, 110, 121, 32, 98, 108, 111, 99, 107, 115}};
static string s1107 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1108 = {60, (char[60]){97, 110, 32, 117, 110, 114, 101, 115, 111, 108, 118, 101, 100, 32, 116, 121, 112, 101, 32, 111, 102, 32, 96, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 96, 32, 104, 97, 115, 32, 97, 112, 112, 101, 97, 114, 101, 100, 32, 105, 110, 32, 99, 111, 100, 101, 103, 101, 110}};
static string s1109 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1110 = {3, (char[3]){32, 61, 32}};
static string s1111 = {6, (char[6]){32, 61, 32, 123, 48, 125}};
static string s1112 = {13, (char[13]){32, 61, 32, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40}};
static string s1113 = {6, (char[6]){32, 61, 32, 123, 48, 125}};
static string s1114 = {2, (char[2]){59, 10}};
static string s1115 = {2, (char[2]){59, 10}};
static string s1116 = {2, (char[2]){59, 10}};
static string s1117 = {2, (char[2]){59, 10}};
static string s1118 = {2, (char[2]){59, 10}};
static string s1119 = {2, (char[2]){59, 10}};
static string s1120 = {2, (char[2]){59, 10}};
static string s1121 = {2, (char[2]){59, 10}};
static string s1122 = {5, (char[5]){101, 108, 115, 101, 10}};
static string s1123 = {4, (char[4]){105, 102, 32, 40}};
static string s1124 = {2, (char[2]){41, 10}};
static string s1125 = {57, (char[57]){110, 111, 110, 32, 101, 108, 115, 101, 32, 112, 97, 114, 116, 32, 111, 102, 32, 116, 104, 101, 32, 73, 102, 32, 78, 111, 100, 101, 32, 99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 97, 32, 110, 117, 108, 108, 32, 99, 111, 110, 100, 105, 116, 105, 111, 110}};
static string s1126 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1127 = {4, (char[4]){102, 111, 114, 40}};
static string s1128 = {41, (char[41]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1129 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1130 = {41, (char[41]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 99, 111, 110, 100, 105, 116, 105, 111, 110, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1131 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1132 = {47, (char[47]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 112, 111, 115, 116, 45, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1133 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1134 = {1, (char[1]){59}};
static string s1135 = {2, (char[2]){41, 10}};
static string s1136 = {6, (char[6]){119, 104, 105, 108, 101, 40}};
static string s1137 = {4, (char[4]){116, 114, 117, 101}};
static string s1138 = {2, (char[2]){41, 10}};
static string s1139 = {7, (char[7]){115, 119, 105, 116, 99, 104, 40}};
static string s1140 = {10, (char[10]){45, 62, 95, 116, 97, 103, 41, 32, 123, 10}};
static string s1141 = {9, (char[9]){46, 95, 116, 97, 103, 41, 32, 123, 10}};
static string s1142 = {5, (char[5]){99, 97, 115, 101, 32}};
static string s1143 = {4, (char[4]){58, 32, 123, 10}};
static string s1144 = {7, (char[7]){98, 114, 101, 97, 107, 59, 10}};
static string s1145 = {2, (char[2]){125, 10}};
static string s1146 = {2, (char[2]){125, 10}};
static string s1147 = {9, (char[9]){95, 95, 108, 97, 99, 101, 95, 100, 95}};
static string s1148 = {1, (char[1]){95}};
static string s1149 = {9, (char[9]){32, 61, 32, 116, 114, 117, 101, 59, 10}};
static string s1150 = {13, (char[13]){105, 102, 32, 40, 95, 95, 108, 97, 99, 101, 95, 100, 95}};
static string s1151 = {1, (char[1]){95}};
static string s1152 = {4, (char[4]){41, 32, 123, 32}};
static string s1153 = {3, (char[3]){59, 32, 125}};
static string s1154 = {1, (char[1]){32}};
static string s1155 = {1, (char[1]){10}};
static string s1156 = {2, (char[2]){59, 10}};
static string s1157 = {2, (char[2]){123, 32}};
static string s1158 = {10, (char[10]){114, 101, 116, 117, 114, 110, 59, 32, 125, 10}};
static string s1159 = {13, (char[13]){123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40}};
static string s1160 = {15, (char[15]){41, 32, 95, 95, 108, 97, 99, 101, 95, 114, 101, 116, 32, 61, 32}};
static string s1161 = {2, (char[2]){59, 32}};
static string s1162 = {21, (char[21]){114, 101, 116, 117, 114, 110, 32, 95, 95, 108, 97, 99, 101, 95, 114, 101, 116, 59, 32, 125, 10}};
static string s1163 = {7, (char[7]){114, 101, 116, 117, 114, 110, 59}};
static string s1164 = {7, (char[7]){114, 101, 116, 117, 114, 110, 32}};
static string s1165 = {2, (char[2]){59, 10}};
static string s1166 = {10, (char[10]){99, 111, 110, 116, 105, 110, 117, 101, 59, 10}};
static string s1167 = {7, (char[7]){98, 114, 101, 97, 107, 59, 10}};
static string s1168 = {2, (char[2]){123, 10}};
static string s1169 = {14, (char[14]){98, 111, 111, 108, 32, 95, 95, 108, 97, 99, 101, 95, 100, 95}};
static string s1170 = {1, (char[1]){95}};
static string s1171 = {10, (char[10]){32, 61, 32, 102, 97, 108, 115, 101, 59, 10}};
static string s1172 = {2, (char[2]){125, 10}};
static string s1173 = {2, (char[2]){46, 99}};
static string s1174 = {21, (char[21]){116, 111, 111, 32, 109, 97, 110, 121, 32, 115, 111, 117, 114, 99, 101, 32, 102, 105, 108, 101, 115}};
static string s1175 = {10, (char[10]){101, 114, 114, 111, 114, 46, 108, 97, 99, 101}};
static string s1176 = {8, (char[8]){78, 79, 95, 67, 79, 76, 79, 82}};
static string s1177 = {7, (char[7]){91, 48, 49, 59, 51, 49, 109}};
static string s1178 = {7, (char[7]){69, 114, 114, 111, 114, 58, 32}};
static string s1179 = {3, (char[3]){91, 48, 109}};
static string s1180 = {7, (char[7]){91, 48, 49, 59, 51, 49, 109}};
static string s1181 = {3, (char[3]){91, 48, 109}};
static string s1182 = {3, (char[3]){32, 124, 32}};
static string s1183 = {4, (char[4]){91, 51, 49, 109}};
static string s1184 = {3, (char[3]){91, 48, 109}};
static string s1185 = {1, (char[1]){58}};
static string s1186 = {18, (char[18]){58, 32, 99, 111, 109, 112, 105, 108, 101, 114, 95, 101, 114, 114, 111, 114, 58, 32}};
static string s1187 = {4, (char[4]){108, 97, 99, 101}};
static string s1188 = {7, (char[7]){85, 115, 97, 103, 101, 58, 32}};
static string s1189 = {33, (char[33]){32, 91, 45, 111, 32, 79, 85, 84, 80, 85, 84, 93, 32, 91, 45, 73, 32, 68, 73, 82, 93, 46, 46, 46, 32, 70, 73, 76, 69, 78, 65, 77, 69}};
static string s1190 = {3, (char[3]){111, 117, 116}};
static string s1191 = {0, (char[0]){}};
static string s1192 = {2, (char[2]){45, 111}};
static string s1193 = {2, (char[2]){45, 73}};
static string s1194 = {16, (char[16]){85, 110, 107, 110, 111, 119, 110, 32, 111, 112, 116, 105, 111, 110, 58, 32}};
static string s1195 = {27, (char[27]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 101, 120, 116, 114, 97, 32, 97, 114, 103, 117, 109, 101, 110, 116, 58, 32}};
static string s1196 = {9, (char[9]){76, 65, 67, 69, 95, 80, 65, 84, 72}};
int main(int argc, char** argv) {
	_lace_main(argc, argv);
}

#define ARRAY_INITIAL_CAPACITY 10
typedef struct {
    unsigned long type_size;
    unsigned long size;
    unsigned long capacity;
    char data[];
} Array_Metadata;
#define array_append(DA, ITEM) do { __typeof__(ITEM) __lace_item = (ITEM); Array_Metadata* array_meta = get_meta(DA); if (array_meta->size >= array_meta->capacity) { unsigned long new_capacity = (array_meta->capacity == 0) ? ARRAY_INITIAL_CAPACITY : array_meta->capacity * 2; array_meta = (Array_Metadata*) realloc(array_meta, sizeof(Array_Metadata) + new_capacity * array_meta->type_size); array_meta->capacity = new_capacity; void** tmp = (void**)&DA; *tmp = array_meta->data; } memcpy((char*)DA + array_meta->size * array_meta->type_size, &__lace_item, array_meta->type_size); array_meta->size++; } while(0);
#define array_insert(DA, ITEM, INDEX) do { __typeof__(ITEM) __lace_item = (ITEM); Array_Metadata* array_meta = get_meta(DA); if (array_meta->size >= array_meta->capacity) { unsigned long new_capacity = (array_meta->capacity == 0) ? ARRAY_INITIAL_CAPACITY : array_meta->capacity * 2; array_meta = (Array_Metadata*) realloc(array_meta, sizeof(Array_Metadata) + new_capacity * array_meta->type_size); array_meta->capacity = new_capacity; void** tmp = (void**)&DA; *tmp = array_meta->data; } char* data = (char*)DA; unsigned long item_size = array_meta->type_size; for (unsigned long i = array_meta->size; i > INDEX; i--) { memmove(data + i * item_size, data + (i - 1) * item_size, item_size); } memcpy((char*)DA + INDEX * array_meta->type_size, &__lace_item, array_meta->type_size); array_meta->size++; } while(0);
#define array_type_size(DA) get_meta(DA)->type_size
#define array_foreach(TYPE, ITEM, DA) for (unsigned long array_i = 0, next = 1; array_i < array_size((void**)&DA); next = !next, array_i++) for(TYPE ITEM = DA[array_i]; next; next = !next)
#define array_new(TYPE) (TYPE*)(_array_new(sizeof(TYPE)))
#define array_size(DA) _array_size((void**)&DA)
#define array_resize(DA, SIZE) _array_resize((void**)&DA, SIZE)
#define array_free(DA) do { Array_Metadata* array_meta = get_meta(DA); free(array_meta); } while(0);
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
        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s0}, (__lace_variadic_println){._tag = 1, ._1 = line}, (__lace_variadic_println){._tag = 0, ._0 = s1}, (__lace_variadic_println){._tag = 0, ._0 = msg}}, 5);
        exit(101);
    }
void todo(string msg, string file, unsigned int line)
    {
        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s2}, (__lace_variadic_println){._tag = 1, ._1 = line}, (__lace_variadic_println){._tag = 0, ._0 = s3}, (__lace_variadic_println){._tag = 0, ._0 = msg}}, 5);
        exit(101);
    }
void panic(string msg, string file, unsigned int line)
    {
        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s4}, (__lace_variadic_println){._tag = 1, ._1 = line}, (__lace_variadic_println){._tag = 0, ._0 = s5}, (__lace_variadic_println){._tag = 0, ._0 = msg}}, 5);
        exit(101);
    }
void assert(bool condition, string msg, string file, unsigned int line)
    {
        if (!condition)
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s6}, (__lace_variadic_println){._tag = 1, ._1 = line}, (__lace_variadic_println){._tag = 0, ._0 = s7}, (__lace_variadic_println){._tag = 0, ._0 = msg}}, 5);
            exit(101);
        }
    }
bool is_valid_utf8(string s)
    {
        int len = s.length;
        for(int i = 0;
(i < len);i)
        {
            unsigned char c = s.ptr[i];
            if ((c < 128))
            {
                (i = (i + 1));
                continue;
            }
            if ((c >= 192))
            {
                if ((c <= 223))
                {
                    int tmp_next = (i + 1);
                    if ((tmp_next >= len))
                    {
                        return false;
                    }
                    unsigned char cont = (s.ptr[tmp_next] & 192);
                    if ((cont != 128))
                    {
                        return false;
                    }
                    unsigned char over = (c & 254);
                    if ((over == 192))
                    {
                        return false;
                    }
                    (i = (tmp_next + 1));
                    continue;
                }
            }
            if ((c >= 224))
            {
                if ((c <= 239))
                {
                    int tmp_next = (i + 2);
                    if ((tmp_next >= len))
                    {
                        return false;
                    }
                    unsigned char cont1 = (s.ptr[(i + 1)] & 192);
                    if ((cont1 != 128))
                    {
                        return false;
                    }
                    unsigned char cont2 = (s.ptr[(i + 2)] & 192);
                    if ((cont2 != 128))
                    {
                        return false;
                    }
                    (i = (tmp_next + 1));
                    continue;
                }
            }
            if ((c >= 240))
            {
                if ((c <= 247))
                {
                    int tmp_next = (i + 3);
                    if ((tmp_next >= len))
                    {
                        return false;
                    }
                    unsigned char cont1 = (s.ptr[(i + 1)] & 192);
                    if ((cont1 != 128))
                    {
                        return false;
                    }
                    unsigned char cont2 = (s.ptr[(i + 2)] & 192);
                    if ((cont2 != 128))
                    {
                        return false;
                    }
                    unsigned char cont3 = (s.ptr[(i + 3)] & 192);
                    if ((cont3 != 128))
                    {
                        return false;
                    }
                    (i = (tmp_next + 1));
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
        int fd = open(filename.ptr, O_RDONLY, 0);
        if ((fd < 0))
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s8}, (__lace_variadic_println){._tag = 0, ._0 = filename}, (__lace_variadic_println){._tag = 0, ._0 = s9}}, 3);
            panic(s10, s11, 149);
        }
        unsigned char c[1] = {0};
        int len = 0;
        int bytes_read = read(fd, &c, sizeof(c));
        if ((bytes_read > 0))
        {
            sb_push(&sb, c[0]);
            (len = (len + 1));
        }
        while((bytes_read > 0))
        {
            (bytes_read = read(fd, &c, sizeof(c)));
            sb_push(&sb, c[0]);
            (len = (len + 1));
        }
        string ret = (string){len,sb.chars};
        close(fd);
        return ret;
    }
void write_string_to_file(string content, string filename)
    {
        int fd = open(filename.ptr, (O_WRONLY | (O_CREAT | O_TRUNC)), 420);
        write(fd, content.ptr, content.length);
        close(fd);
    }
void write_string_builder_to_file(String_Builder* sb, string filename)
    {
        if ((sb->chars[(sb->length - 1)] != 0))
        {
            sb_push(sb, 0);
        }
        string tmp_str = (string){(sb->length - 1),sb->chars};
        write_string_to_file(tmp_str, filename);
    }
unsigned char fgetc(int fd)
    {
        unsigned char c[1] = {0};
        int bytes_read = read(fd, &c, sizeof(c));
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
        if (((sb->length + 1) >= sb->capacity))
        {
            unsigned int new_capacity;
            if ((sb->capacity == 0))
            {
                (new_capacity = SB_INITIAL_CAPACITY);
            }
            else
            {
                (new_capacity = (sb->capacity * 2));
            }
            unsigned char* p = realloc(sb->chars, (new_capacity * sizeof(char)));
            if ((p == 0))
            {
                write(1, s12.ptr, 18);
                exit(1);
            }
            memset((p + sb->length), 0, sb->capacity);
            (sb->chars = p);
            (sb->capacity = new_capacity);
        }
        (sb->chars[sb->length] = c);
        (sb->chars[(sb->length + 1)] = 0);
        (sb->length = (sb->length + 1));
    }
void sb_push_str(String_Builder* sb, string str)
    {
        for(int i = 0;
(i < str.length);(i = (i + 1)))
        {
            if ((str.ptr[i] == 0))
            {
                break;
            }
            sb_push(sb, str.ptr[i]);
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
(num > 0);(i = (i + 1)))
        {
            assert((i != 20), s13, s14, 246);
            (remainder = (num % 10));
            (buf[i] = (48 + remainder));
            (num = (num / 10));
            (len = (len + 1));
        }
        for(int i = (len - 1);
(i >= 0);(i = (i - 1)))
        {
            sb_push(sb, buf[i]);
        }
    }
string sb_to_string(String_Builder* sb)
    {
        unsigned char* ptr;
        (ptr = calloc((sb->length + 1), sizeof(char)));
        for(int i = 0;
(i < sb->length);(i = (i + 1)))
        {
            (ptr[i] = sb->chars[i]);
        }
        (ptr[sb->length] = 0);
        string ret = (string){sb->length,ptr};
        return ret;
    }
void sb_clear(String_Builder* sb)
    {
        (sb->length = 0);
    }
void sb_free(String_Builder* sb)
    {
        free(sb->chars);
        (sb->length = 0);
        (sb->chars = 0);
        (sb->capacity = 0);
    }
bool strcmp(string a, string b)
    {
        if ((a.length != b.length))
        {
            return false;
        }
        for(int i = 0;
(i < a.length);(i = (i + 1)))
        {
            if ((a.ptr[i] != b.ptr[i]))
            {
                return false;
            }
        }
        return true;
    }
string string_copy(string str)
    {
        unsigned char* ret_ptr = calloc(str.length, sizeof(char));
        memcpy(ret_ptr, str.ptr, str.length);
        string ret = (string){str.length,ret_ptr};
        return ret;
    }
int run_process(string name, unsigned char** args)
    {
        int pid = fork();
        if ((pid == 0))
        {
            execvp(s15.ptr, args);
        }
        int status;
        int ret = wait4(pid, &status, 0, 0);
        return status;
    }
void sb_push_string(String_Builder* sb, string value)
    {
        for(int i = 0;
(i < value.length);(i = (i + 1)))
        {
            unsigned char c = value.ptr[i];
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
            (value = (0 - value));
        }
        unsigned char buf[20] = {0};
        int len = 0;
        for(int i = 0;
(value > 0);(i = (i + 1)))
        {
            long remainder = (value % 10);
            (buf[i] = (48 + remainder));
            (value = (value / 10));
            (len = (len + 1));
        }
        for(int i = (len - 1);
(i >= 0);(i = (i - 1)))
        {
            sb_push(sb, buf[i]);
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
(value > 0);(i = (i + 1)))
        {
            unsigned long remainder = (value % 10);
            (buf[i] = (48 + remainder));
            (value = (value / 10));
            (len = (len + 1));
        }
        for(int i = (len - 1);
(i >= 0);(i = (i - 1)))
        {
            sb_push(sb, buf[i]);
        }
    }
void sb_push_bool(String_Builder* sb, bool value)
    {
        if (value)
        {
            sb_push_string(sb, s16);
        }
        else
        {
            sb_push_string(sb, s17);
        }
    }
void print(__lace_variadic_print* args, int __lace_count_args)
    {
        String_Builder sb = {0};
        for(int i = 0;
(i < __lace_count_args);(i = (i + 1)))
        {
            switch(args[i]._tag) {
            case 1: {
                char v = args[i]._1;
                sb_push_i64(&sb, v);
                break;
            }
            case 2: {
                short v = args[i]._2;
                sb_push_i64(&sb, v);
                break;
            }
            case 3: {
                int v = args[i]._3;
                sb_push_i64(&sb, v);
                break;
            }
            case 4: {
                long v = args[i]._4;
                sb_push_i64(&sb, v);
                break;
            }
            case 5: {
                unsigned char v = args[i]._5;
                sb_push_u64(&sb, v);
                break;
            }
            case 6: {
                unsigned short v = args[i]._6;
                sb_push_u64(&sb, v);
                break;
            }
            case 7: {
                unsigned int v = args[i]._7;
                sb_push_u64(&sb, v);
                break;
            }
            case 8: {
                unsigned long v = args[i]._8;
                sb_push_u64(&sb, v);
                break;
            }
            case 9: {
                bool v = args[i]._9;
                sb_push_bool(&sb, v);
                break;
            }
            case 0: {
                string v = args[i]._0;
                sb_push_string(&sb, v);
                break;
            }
            }
        }
        if ((sb.length > 0))
        {
            write(1, sb.chars, sb.length);
        }
        sb_free(&sb);
    }
void println(__lace_variadic_println* args, int __lace_count_args)
    {
        String_Builder sb = {0};
        for(int i = 0;
(i < __lace_count_args);(i = (i + 1)))
        {
            switch(args[i]._tag) {
            case 4: {
                char v = args[i]._4;
                sb_push_i64(&sb, v);
                break;
            }
            case 5: {
                short v = args[i]._5;
                sb_push_i64(&sb, v);
                break;
            }
            case 3: {
                int v = args[i]._3;
                sb_push_i64(&sb, v);
                break;
            }
            case 6: {
                long v = args[i]._6;
                sb_push_i64(&sb, v);
                break;
            }
            case 2: {
                unsigned char v = args[i]._2;
                sb_push_u64(&sb, v);
                break;
            }
            case 7: {
                unsigned short v = args[i]._7;
                sb_push_u64(&sb, v);
                break;
            }
            case 1: {
                unsigned int v = args[i]._1;
                sb_push_u64(&sb, v);
                break;
            }
            case 8: {
                unsigned long v = args[i]._8;
                sb_push_u64(&sb, v);
                break;
            }
            case 9: {
                bool v = args[i]._9;
                sb_push_bool(&sb, v);
                break;
            }
            case 0: {
                string v = args[i]._0;
                sb_push_string(&sb, v);
                break;
            }
            }
        }
        sb_push(&sb, 10);
        write(1, sb.chars, sb.length);
        sb_free(&sb);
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
        unsigned char* ptr;
        (ptr = calloc((str.length + 1), sizeof(char)));
        for(int i = 0;
(i < str.length);(i = (i + 1)))
        {
            (ptr[i] = str.ptr[i]);
        }
        (ptr[str.length] = 0);
        string ret = (string){str.length,ptr};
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
        if (strcmp(str, s18))
        {
            return TK_FOR;
        }
        else
if (strcmp(str, s19))
        {
            return TK_IF;
        }
        else
if (strcmp(str, s20))
        {
            return TK_ELSE;
        }
        else
if (strcmp(str, s21))
        {
            return TK_PROC;
        }
        else
if (strcmp(str, s22))
        {
            return TK_RETURN;
        }
        else
if (strcmp(str, s23))
        {
            return TK_IN;
        }
        else
if (strcmp(str, s24))
        {
            return TK_INCLUDE;
        }
        else
if (strcmp(str, s25))
        {
            return TK_DEFER;
        }
        else
if (strcmp(str, s26))
        {
            return TK_TYPE;
        }
        else
if (strcmp(str, s27))
        {
            return TK_STRUCT;
        }
        else
if (strcmp(str, s28))
        {
            return TK_IMPORT;
        }
        else
if (strcmp(str, s29))
        {
            return TK_MATCH;
        }
        else
if (strcmp(str, s30))
        {
            return TK_CHOICE;
        }
        else
if (strcmp(str, s31))
        {
            return TK_CONTINUE;
        }
        else
if (strcmp(str, s32))
        {
            return TK_CAST;
        }
        else
if (strcmp(str, s33))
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
        if (((str.length > 2) && ((str.ptr[0] == 48) && (str.ptr[1] == 120))))
        {
            for(int i = 2;
(i < str.length);(i = (i + 1)))
            {
                if (!is_hex_digit(str.ptr[i]))
                {
                    return false;
                }
            }
        }
        else
        {
            for(int i = 0;
(i < str.length);(i = (i + 1)))
            {
                if (!is_digit(str.ptr[i]))
                {
                    return false;
                }
            }
        }
        return true;
    }
unsigned char get_tt(string tok)
    {
        if ((tok.length == 1))
        {
            unsigned char tt = get_delim_tt(tok.ptr[0]);
            if ((tt != TK_UNKNOWN))
            {
                return tt;
            }
        }
        else
if ((tok.length == 2))
        {
            unsigned char c = tok.ptr[0];
            unsigned char p = tok.ptr[1];
            unsigned char tt = get_double_delim_tt(c, p);
            if ((tt != TK_UNKNOWN))
            {
                return tt;
            }
        }
        if (strcmp(tok, s34))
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
(i < src->length);(i = (i + 1)))
        {
            unsigned char c = src->ptr[i];
            unsigned char p = 0;
            if (((i + 1) >= src->length))
            {
                if ((current_string.length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                if (is_delim(c))
                {
                    (token_start_x = x);
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                }
                break;
            }
            else
            {
                (p = src->ptr[(i + 1)]);
            }
            if ((c == 10))
            {
                if ((current_string.length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                (x = 0);
                (y = (y + 1));
            }
            else
if (is_whitespace(c))
            {
                if ((current_string.length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                (x = (x + 1));
            }
            else
if ((c == 35))
            {
                if ((current_string.length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                (i = (i + 1));
                (c = src->ptr[i]);
                (x = (x + 1));
                (token_start_x = x);
                (p = src->ptr[(i + 1)]);
                while((!is_delim(p) && !is_whitespace(p)))
                {
                    sb_push(&current_string, c);
                    (i = (i + 1));
                    (x = (x + 1));
                    (c = src->ptr[i]);
                    if ((i >= (src->length + 1)))
                    {
                        panic(s35, s36, 470);
                    }
                    (p = src->ptr[(i + 1)]);
                }
                sb_push(&current_string, c);
                string tmp = sb_to_string(&current_string);
                if (strcmp(tmp, s37))
                {
                    Token token = create_token(token_start_x, y, filename, filename);
                    (token.tt = TK_DOUBLE_QUOTE);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                else
if (strcmp(tmp, s38))
                {
                    String_Builder num_sb = {0};
                    sb_push_i64(&num_sb, y);
                    string buf_string = sb_to_string(&num_sb);
                    Token token = create_token(token_start_x, y, buf_string, filename);
                    array_append((ret), (token));
                    free(buf_string.ptr);
                    sb_free(&num_sb);
                    sb_clear(&current_string);
                }
                else
                {
                    string dir_s = (string){current_string.length,current_string.chars};
                    print((__lace_variadic_print[]){(__lace_variadic_print){._tag = 0, ._0 = dir_s}}, 1);
                    panic(s39, s40, 493);
                }
                free(tmp.ptr);
                (x = (x + 1));
            }
            else
if (is_delim(c))
            {
                if ((current_string.length > 0))
                {
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                if (((c == 47) && (p == 47)))
                {
                    (i = (i + 1));
                    while(((i < src->length) && (c != 10)))
                    {
                        (c = src->ptr[i]);
                        (i = (i + 1));
                    }
                    if ((c == 10))
                    {
                        (i = (i - 1));
                        (y = (y + 1));
                        (x = 0);
                    }
                    continue;
                }
                if (((c == 46) && ((p == 46) && (((i + 2) < src->length) && (src->ptr[(i + 2)] == 46)))))
                {
                    (token_start_x = x);
                    sb_push(&current_string, 46);
                    sb_push(&current_string, 46);
                    sb_push(&current_string, 46);
                    (x = (x + 3));
                    (i = (i + 2));
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                else
if (is_double_delim(c, p))
                {
                    (token_start_x = x);
                    sb_push(&current_string, c);
                    sb_push(&current_string, p);
                    (x = (x + 2));
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                    (i = (i + 1));
                }
                else
if ((c == 34))
                {
                    (token_start_x = x);
                    (i = (i + 1));
                    (x = (x + 1));
                    (c = src->ptr[i]);
                    while((c != 34))
                    {
                        if ((c == 92))
                        {
                            (i = (i + 1));
                            (x = (x + 1));
                            (c = src->ptr[i]);
                            if ((c == 110))
                            {
                                sb_push(&current_string, 10);
                            }
                            else
if ((c == 116))
                            {
                                sb_push(&current_string, 9);
                            }
                            else
if ((c == 114))
                            {
                                sb_push(&current_string, 13);
                            }
                            else
if ((c == 48))
                            {
                                sb_push(&current_string, 0);
                            }
                            else
if ((c == 92))
                            {
                                sb_push(&current_string, 92);
                            }
                            else
if ((c == 39))
                            {
                                sb_push(&current_string, 39);
                            }
                            else
if ((c == 34))
                            {
                                sb_push(&current_string, 34);
                            }
                            else
                            {
                                sb_push(&current_string, c);
                            }
                            (i = (i + 1));
                            (x = (x + 1));
                            (c = src->ptr[i]);
                        }
                        else
                        {
                            sb_push(&current_string, c);
                            (i = (i + 1));
                            (x = (x + 1));
                            (c = src->ptr[i]);
                        }
                    }
                    (x = (x + 1));
                    Token token = (Token){token_start_x,y,sb_to_string(&current_string),TK_DOUBLE_QUOTE,filename};
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                else
if ((c == 39))
                {
                    (token_start_x = x);
                    (i = (i + 1));
                    (x = (x + 1));
                    (c = src->ptr[i]);
                    while((c != 39))
                    {
                        if ((c == 92))
                        {
                            sb_push(&current_string, c);
                            (i = (i + 1));
                            (x = (x + 1));
                            (c = src->ptr[i]);
                            sb_push(&current_string, c);
                            (i = (i + 1));
                            (x = (x + 1));
                            (c = src->ptr[i]);
                        }
                        else
                        {
                            sb_push(&current_string, c);
                            (i = (i + 1));
                            (x = (x + 1));
                            (c = src->ptr[i]);
                        }
                    }
                    (x = (x + 1));
                    Token token = (Token){token_start_x,y,sb_to_string(&current_string),TK_SINGLE_QUOTE,filename};
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
                else
                {
                    (token_start_x = x);
                    sb_push(&current_string, c);
                    (x = (x + 1));
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append((ret), (token));
                    sb_clear(&current_string);
                }
            }
            else
            {
                if ((current_string.length == 0))
                {
                    (token_start_x = x);
                }
                sb_push(&current_string, c);
                (x = (x + 1));
            }
        }
        sb_free(&current_string);
        return ret;
    }
string get_tt_string_repr(unsigned char tt)
    {
        if ((tt == TK_UNKNOWN))
        {
            return s41;
        }
        else
if ((tt == TK_AT))
        {
            return s42;
        }
        else
if ((tt == TK_PLUS))
        {
            return s43;
        }
        else
if ((tt == TK_SUB))
        {
            return s44;
        }
        else
if ((tt == TK_STAR))
        {
            return s45;
        }
        else
if ((tt == TK_SLASH))
        {
            return s46;
        }
        else
if ((tt == TK_PERCENT))
        {
            return s47;
        }
        else
if ((tt == TK_SEMICOLON))
        {
            return s48;
        }
        else
if ((tt == TK_ARROW))
        {
            return s49;
        }
        else
if ((tt == TK_COLON))
        {
            return s50;
        }
        else
if ((tt == TK_DOUBLE_COLON))
        {
            return s51;
        }
        else
if ((tt == TK_AMPERSAND))
        {
            return s52;
        }
        else
if ((tt == TK_DOUBLE_QUOTE))
        {
            return s53;
        }
        else
if ((tt == TK_SINGLE_QUOTE))
        {
            return s54;
        }
        else
if ((tt == TK_DOT))
        {
            return s55;
        }
        else
if ((tt == TK_HAT))
        {
            return s56;
        }
        else
if ((tt == TK_COMMA))
        {
            return s57;
        }
        else
if ((tt == TK_OR))
        {
            return s58;
        }
        else
if ((tt == TK_LOGICAL_OR))
        {
            return s59;
        }
        else
if ((tt == TK_LOGICAL_AND))
        {
            return s60;
        }
        else
if ((tt == TK_EQUAL))
        {
            return s61;
        }
        else
if ((tt == TK_NOT_EQUAL))
        {
            return s62;
        }
        else
if ((tt == TK_LT))
        {
            return s63;
        }
        else
if ((tt == TK_LTE))
        {
            return s64;
        }
        else
if ((tt == TK_SHORT_ASSIGN))
        {
            return s65;
        }
        else
if ((tt == TK_ASSIGN))
        {
            return s66;
        }
        else
if ((tt == TK_GT))
        {
            return s67;
        }
        else
if ((tt == TK_GTE))
        {
            return s68;
        }
        else
if ((tt == TK_NOT))
        {
            return s69;
        }
        else
if ((tt == TK_OPEN_PAREN))
        {
            return s70;
        }
        else
if ((tt == TK_CLOSE_PAREN))
        {
            return s71;
        }
        else
if ((tt == TK_OPEN_CURLY))
        {
            return s72;
        }
        else
if ((tt == TK_CLOSE_CURLY))
        {
            return s73;
        }
        else
if ((tt == TK_OPEN_SQUARE))
        {
            return s74;
        }
        else
if ((tt == TK_CLOSE_SQUARE))
        {
            return s75;
        }
        else
if ((tt == TK_TYPE))
        {
            return s76;
        }
        else
if ((tt == TK_STRUCT))
        {
            return s77;
        }
        else
if ((tt == TK_IMPORT))
        {
            return s78;
        }
        else
if ((tt == TK_DEFER))
        {
            return s79;
        }
        else
if ((tt == TK_FOR))
        {
            return s80;
        }
        else
if ((tt == TK_IN))
        {
            return s81;
        }
        else
if ((tt == TK_IF))
        {
            return s82;
        }
        else
if ((tt == TK_ELSE))
        {
            return s83;
        }
        else
if ((tt == TK_PROC))
        {
            return s84;
        }
        else
if ((tt == TK_RETURN))
        {
            return s85;
        }
        else
if ((tt == TK_INCLUDE))
        {
            return s86;
        }
        else
if ((tt == TK_WORD))
        {
            return s87;
        }
        else
if ((tt == TK_NUMBER))
        {
            return s88;
        }
        else
if ((tt == TK_BREAK))
        {
            return s89;
        }
        else
if ((tt == TK_CHOICE))
        {
            return s90;
        }
        else
if ((tt == TK_MATCH))
        {
            return s91;
        }
        else
if ((tt == TK_LEFT_SHIFT))
        {
            return s92;
        }
        else
if ((tt == TK_RIGHT_SHIFT))
        {
            return s93;
        }
        else
if ((tt == TK_TILDE))
        {
            return s94;
        }
        else
if ((tt == TK_ADD_ASSIGN))
        {
            return s95;
        }
        else
if ((tt == TK_SUB_ASSIGN))
        {
            return s96;
        }
        else
if ((tt == TK_DEREF))
        {
            return s97;
        }
        else
if ((tt == TK_CONTINUE))
        {
            return s98;
        }
        else
if ((tt == TK_CAST))
        {
            return s99;
        }
        else
if ((tt == TK_ELLIPSIS))
        {
            return s100;
        }
        else
if ((tt == TK_FAT_ARROW))
        {
            return s101;
        }
        else
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 2, ._2 = tt}}, 1);
            panic(s102, s103, 742);
        }
    }
void print_token(Token* token)
    {
        string t = token->tok;
        string tt_str = get_tt_string_repr(token->tt);
        string filename = token->filename;
        if (DEBUG_MODE)
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s104}, (__lace_variadic_println){._tag = 0, ._0 = t}, (__lace_variadic_println){._tag = 0, ._0 = s105}, (__lace_variadic_println){._tag = 0, ._0 = tt_str}, (__lace_variadic_println){._tag = 0, ._0 = s106}, (__lace_variadic_println){._tag = 3, ._3 = token->y}, (__lace_variadic_println){._tag = 0, ._0 = s107}, (__lace_variadic_println){._tag = 3, ._3 = token->x}, (__lace_variadic_println){._tag = 0, ._0 = s108}, (__lace_variadic_println){._tag = 0, ._0 = filename}, (__lace_variadic_println){._tag = 0, ._0 = s109}}, 11);
        }
    }
void print_tokens(Token* tokens)
    {
        unsigned int len = array_size(tokens);
        for(int i = 0;
(i < len);(i = (i + 1)))
        {
            Token token = tokens[i];
            string tt_str = get_tt_string_repr(token.tt);
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s110}, (__lace_variadic_println){._tag = 0, ._0 = token.tok}, (__lace_variadic_println){._tag = 0, ._0 = s111}, (__lace_variadic_println){._tag = 0, ._0 = tt_str}, (__lace_variadic_println){._tag = 0, ._0 = s112}, (__lace_variadic_println){._tag = 3, ._3 = token.y}, (__lace_variadic_println){._tag = 0, ._0 = s113}, (__lace_variadic_println){._tag = 3, ._3 = token.x}, (__lace_variadic_println){._tag = 0, ._0 = s114}, (__lace_variadic_println){._tag = 0, ._0 = token.filename}, (__lace_variadic_println){._tag = 0, ._0 = s115}}, 11);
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
unsigned char MATCH_SWITCH = 0;
unsigned char MATCH_CHOICE = 1;
unsigned char MATCH_UNKNOWN = 2;
Variable_Decl_Node* find_name_in_scope(Ast* ast, int scope_id, string name)
    {
        int size = array_size(ast->scopes);
        if (((scope_id < 0) || (scope_id >= size)))
        {
            return 0;
        }
        Scope scope = ast->scopes[scope_id];
        for(int i = 0;
(i < size);(i = (i + 1)))
        {
        }
        return 0;
    }
int create_new_scope(Ast* ast, int parent_scope)
    {
        Scope scope = (Scope){parent_scope,array_size(ast->scopes),array_new(Variable_Decl_Node)};
        array_append((ast->scopes), (scope));
        return (array_size(ast->scopes) - 1);
    }
Token* get_current_token(Ast* ast)
    {
        if ((ast->index >= array_size(ast->tokens)))
        {
            return 0;
        }
        return &ast->tokens[ast->index];
    }
Token* get_peek(Ast* ast)
    {
        if (((ast->index + 1) >= array_size(ast->tokens)))
        {
            return 0;
        }
        return &ast->tokens[(ast->index + 1)];
    }
void ast_match(Ast* ast, unsigned char tt, string file, int line)
    {
        Token* current_token = get_current_token(ast);
        string current_token_str = current_token->tok;
        string tt_str = get_tt_string_repr(current_token->tt);
        string tt_expected = get_tt_string_repr(tt);
        if ((current_token->tt != tt))
        {
            String_Builder sb = {0};
            sb_push_str(&sb, s116);
            sb_push_str(&sb, tt_expected);
            sb_push_str(&sb, s117);
            sb_push_str(&sb, tt_str);
            sb_push_str(&sb, s118);
            sb_push_str(&sb, current_token_str);
            sb_push_str(&sb, s119);
            string msg = sb_to_string(&sb);
            if (DEBUG_MODE)
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s120}, (__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s121}, (__lace_variadic_println){._tag = 3, ._3 = line}}, 4);
            }
            compile_error(current_token, msg, s122, 410);
        }
    }
void advance(Ast* ast)
    {
        (ast->index = (ast->index + 1));
    }
string get_type_string(Type type__)
    {
        Type type_ = type__;
        switch(type_._tag) {
        case 0: {
            Type_Builtin* x = &type_._0;
            int kind = x->kind;
            if ((kind == TYPE_U8))
            {
                return s123;
            }
            else
if ((kind == TYPE_U16))
            {
                return s124;
            }
            else
if ((kind == TYPE_U32))
            {
                return s125;
            }
            else
if ((kind == TYPE_U64))
            {
                return s126;
            }
            else
if ((kind == TYPE_I8))
            {
                return s127;
            }
            else
if ((kind == TYPE_I16))
            {
                return s128;
            }
            else
if ((kind == TYPE_I32))
            {
                return s129;
            }
            else
if ((kind == TYPE_I64))
            {
                return s130;
            }
            else
if ((kind == TYPE_STRING))
            {
                return s131;
            }
            else
if ((kind == TYPE_BOOL))
            {
                return s132;
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                return s133;
            }
            else
            {
                println((__lace_variadic_println*)0, 0);
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 3, ._3 = kind}}, 1);
                todo(s134, s135, 453);
            }
            break;
        }
        case 1: {
            Type_Pointer* x = &type_._1;
            Type* inner = x->inner;
            string inner_string = get_type_string(inner[0]);
            String_Builder sb = {0};
            sb_push_str(&sb, inner_string);
            sb_push(&sb, 42);
            string ret = sb_to_string(&sb);
            sb_free(&sb);
            return ret;
            break;
        }
        case 2: {
            Type_Proc* x = &type_._2;
            todo(s136, s137, 467);
            break;
        }
        case 3: {
            Type_Array* x = &type_._3;
            todo(s138, s139, 470);
            break;
        }
        case 4: {
            Type_Dynamic_Array* x = &type_._4;
            Type* inner = x->array_type;
            string inner_string = get_type_string(inner[0]);
            String_Builder sb = {0};
            sb_push_str(&sb, inner_string);
            sb_push(&sb, 42);
            string ret = sb_to_string(&sb);
            sb_free(&sb);
            return ret;
            break;
        }
        case 5: {
            Type_Choice* x = &type_._5;
            todo(s140, s141, 483);
            break;
        }
        case 6: {
            Type_Custom_Decl* x = &type_._6;
            todo(s142, s143, 486);
            break;
        }
        case 7: {
            Type_Custom* x = &type_._7;
            Token* name = x->name;
            return name->tok;
            break;
        }
        case 8: {
            Type_Unknown* x = &type_._8;
            return s144;
            break;
        }
        }
    }
Type get_type(Token* token)
    {
        if (strcmp(token->tok, s145))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U8,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s146))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U16,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s147))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U32,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s148))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U64,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s149))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I8,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s150))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I16,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s151))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I32,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s152))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I64,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s153))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_BOOL,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s154))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_VOID_PTR,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s155))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_STRING,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s156))
        {
            unreachable(s157, s158, 544);
            Type_Proc inner = {0};
            (inner.attributes = array_new(Attribute));
            (inner.args = array_new(Variable_Decl_Node));
            (inner.return_type = 0);
            (inner.name = 0);
            (inner.default_vals = array_new(Expression));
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
            if ((current_token->tt == TK_AT))
            {
                Attribute tmp = (Attribute){ATTRIBUTE_UNKNOWN};
                advance(ast);
                (current_token = get_current_token(ast));
                assert((current_token->tt == TK_WORD), s159, s160, 570);
                if (strcmp(current_token->tok, s161))
                {
                    (tmp.kind = ATTRIBUTE_EXTERN);
                    array_append((ret), (tmp));
                }
                else
if (strcmp(current_token->tok, s162))
                {
                    (tmp.kind = ATTRIBUTE_STATIC);
                    array_append((ret), (tmp));
                }
                else
if (strcmp(current_token->tok, s163))
                {
                    (tmp.kind = ATTRIBUTE_CONST);
                    array_append((ret), (tmp));
                }
                else
                {
                    compile_error(current_token, s164, s165, 581);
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
            Type_Builtin* tt = &t._0;
            unsigned char kind = tt->kind;
            if ((kind == TYPE_U8))
            {
                sb_push_str(&sb, s166);
            }
            else
if ((kind == TYPE_U16))
            {
                sb_push_str(&sb, s167);
            }
            else
if ((kind == TYPE_U32))
            {
                sb_push_str(&sb, s168);
            }
            else
if ((kind == TYPE_U64))
            {
                sb_push_str(&sb, s169);
            }
            else
if ((kind == TYPE_I8))
            {
                sb_push_str(&sb, s170);
            }
            else
if ((kind == TYPE_I16))
            {
                sb_push_str(&sb, s171);
            }
            else
if ((kind == TYPE_I32))
            {
                sb_push_str(&sb, s172);
            }
            else
if ((kind == TYPE_I64))
            {
                sb_push_str(&sb, s173);
            }
            else
if ((kind == TYPE_BOOL))
            {
                sb_push_str(&sb, s174);
            }
            else
if ((kind == TYPE_STRING))
            {
                sb_push_str(&sb, s175);
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                sb_push_str(&sb, s176);
            }
            else
            {
                sb_push_str(&sb, s177);
            }
            break;
        }
        case 7: {
            Type_Custom* tt = &t._7;
            Token* name_tok = tt->name;
            sb_push_str(&sb, name_tok->tok);
            break;
        }
        case 1: {
            Type_Pointer* tt = &t._1;
            Type* inner = tt->inner;
            sb_push_str(&sb, s178);
            string inner_s = type_mangle_string(inner[0]);
            sb_push_str(&sb, inner_s);
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = &t._4;
            Type* inner = tt->array_type;
            sb_push_str(&sb, s179);
            string inner_s = type_mangle_string(inner[0]);
            sb_push_str(&sb, inner_s);
            break;
        }
        case 3: {
            Type_Array* tt = &t._3;
            Type* inner = tt->array_type;
            sb_push_str(&sb, s180);
            string inner_s = type_mangle_string(inner[0]);
            sb_push_str(&sb, inner_s);
            break;
        }
        case 2: {
            Type_Proc* tt = &t._2;
            sb_push_str(&sb, s181);
            break;
        }
        case 5: {
            Type_Choice* tt = &t._5;
            sb_push_str(&sb, s182);
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = &t._6;
            sb_push_str(&sb, s183);
            break;
        }
        case 8: {
            Type_Unknown* tt = &t._8;
            sb_push_str(&sb, s184);
            break;
        }
        }
        string ret = sb_to_string(&sb);
        sb_free(&sb);
        return ret;
    }
Token* make_generic_type_name(Token* base_name, Type* args)
    {
        String_Builder sb = {0};
        sb_push_str(&sb, s185);
        sb_push_str(&sb, base_name->tok);
        for(int i = 0;
(i < array_size(args));(i = (i + 1)))
        {
            sb_push_str(&sb, s186);
            string arg_s = type_mangle_string(args[i]);
            sb_push_str(&sb, arg_s);
        }
        string name_s = sb_to_string(&sb);
        sb_free(&sb);
        Token tok_tmp = create_token((0 - 1), (0 - 1), name_s, s187);
        Token* ret = calloc(1, sizeof(Token));
        memcpy(ret, &tok_tmp, sizeof(Token));
        return ret;
    }
Type parse_generic_type_application(Ast* ast, Token* base_name)
    {
        advance(ast);
        ast_match(ast, TK_OPEN_SQUARE, s188, 673);
        advance(ast);
        Type* args = array_new(Type);
        while(true)
        {
            Token* current = get_current_token(ast);
            if ((current->tt == TK_CLOSE_SQUARE))
            {
                compile_error(current, s189, s190, 679);
            }
            Type arg_t = extract_type(ast);
            array_append((args), (arg_t));
            (current = get_current_token(ast));
            if ((current->tt == TK_COMMA))
            {
                advance(ast);
            }
            else
if ((current->tt == TK_CLOSE_SQUARE))
            {
                break;
            }
            else
            {
                compile_error(current, s191, s192, 689);
            }
        }
        ast_match(ast, TK_CLOSE_SQUARE, s193, 692);
        advance(ast);
        Token* concrete_tok = make_generic_type_name(base_name, args);
        Generic_Type_Request req = (Generic_Type_Request){base_name,concrete_tok,args,ast->parsing_generic_scope};
        array_append((ast->generic_requests), (req));
        Type_Custom inner = (Type_Custom){concrete_tok,array_new(Attribute)};
        Type ret = (Type){._tag = 7,._7=inner};
        return ret;
    }
bool looks_like_generic_struct_init(Ast* ast)
    {
        Token* tokens = ast->tokens;
        int size = array_size(tokens);
        int idx = ast->index;
        if (((idx + 1) >= size))
        {
            return false;
        }
        if ((tokens[(idx + 1)].tt != TK_OPEN_SQUARE))
        {
            return false;
        }
        int depth = 0;
        int j = (idx + 1);
        while((j < size))
        {
            unsigned char tt = tokens[j].tt;
            if ((tt == TK_OPEN_SQUARE))
            {
                (depth = (depth + 1));
            }
            else
if ((tt == TK_CLOSE_SQUARE))
            {
                (depth = (depth - 1));
                if ((depth == 0))
                {
                    (j = (j + 1));
                    break;
                }
            }
            else
if (((tt == TK_SEMICOLON) || ((tt == TK_OPEN_CURLY) || (tt == TK_CLOSE_CURLY))))
            {
                return false;
            }
            (j = (j + 1));
        }
        if ((depth != 0))
        {
            return false;
        }
        if ((j >= size))
        {
            return false;
        }
        return (tokens[j].tt == TK_OPEN_CURLY);
    }
Type extract_type(Ast* ast)
    {
        Token* current_token = get_current_token(ast);
        if ((current_token->tt == TK_WORD))
        {
            Token* peek_tok = get_peek(ast);
            if (((peek_tok != 0) && (peek_tok->tt == TK_OPEN_SQUARE)))
            {
                return parse_generic_type_application(ast, current_token);
            }
            Type t = get_type(current_token);
            switch(t._tag) {
            case 0: {
                Type_Builtin* _x = &t._0;
                advance(ast);
                return t;
                break;
            }
            case 1: {
                Type_Pointer* _x = &t._1;
                todo(s194, s195, 756);
                break;
            }
            case 2: {
                Type_Proc* _x = &t._2;
                unreachable(s196, s197, 759);
                break;
            }
            case 3: {
                Type_Array* _x = &t._3;
                todo(s198, s199, 762);
                break;
            }
            case 4: {
                Type_Dynamic_Array* _x = &t._4;
                todo(s200, s201, 765);
                break;
            }
            case 5: {
                Type_Choice* _x = &t._5;
                todo(s202, s203, 768);
                break;
            }
            case 6: {
                Type_Custom_Decl* _x = &t._6;
                unreachable(s204, s205, 771);
                break;
            }
            case 7: {
                Type_Custom* _x = &t._7;
                advance(ast);
                return t;
                break;
            }
            case 8: {
                Type_Unknown* _x = &t._8;
                unreachable(s206, s207, 779);
                break;
            }
            }
        }
        else
if ((current_token->tt == TK_PROC))
        {
            Token** generic_type_symbols = array_new(Token*);
            advance(ast);
            Token* current_token = get_current_token(ast);
            bool is_generic = false;
            if ((current_token->tt == TK_OPEN_SQUARE))
            {
                advance(ast);
                bool start = true;
                (is_generic = true);
                while(true)
                {
                    (current_token = get_current_token(ast));
                    if (((current_token->tt == TK_CLOSE_SQUARE) && start))
                    {
                        compile_error(current_token, s208, s209, 795);
                    }
                    ast_match(ast, TK_WORD, s210, 797);
                    array_append((generic_type_symbols), (current_token));
                    advance(ast);
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_COMMA))
                    {
                        (start = false);
                        advance(ast);
                    }
                    else
if ((current_token->tt == TK_CLOSE_SQUARE))
                    {
                        advance(ast);
                        break;
                    }
                    else
                    {
                        compile_error(current_token, s211, s212, 808);
                    }
                }
            }
            bool saved_proc_generic_scope = ast->parsing_generic_scope;
            if (is_generic)
            {
                (ast->parsing_generic_scope = true);
            }
            (current_token = get_current_token(ast));
            if ((current_token->tt == TK_OPEN_PAREN))
            {
                advance(ast);
                (current_token = get_current_token(ast));
            }
            else
            {
                compile_error(current_token, s213, s214, 822);
            }
            Attribute* attributes = array_new(Attribute);
            Expression* default_vals = array_new(Expression);
            Variable_Decl_Node* args = array_new(Variable_Decl_Node);
            bool is_variadic = false;
            Token* variadic_param = 0;
            while(true)
            {
                (current_token = get_current_token(ast));
                if ((current_token->tt == TK_CLOSE_PAREN))
                {
                    break;
                }
                else
if ((current_token->tt == TK_COMMA))
                {
                    advance(ast);
                    (current_token = get_current_token(ast));
                }
                Token* symbol = current_token;
                advance(ast);
                ast_match(ast, TK_COLON, s215, 840);
                advance(ast);
                (current_token = get_current_token(ast));
                if ((current_token->tt == TK_ELLIPSIS))
                {
                    (is_variadic = true);
                    (variadic_param = symbol);
                    advance(ast);
                    (current_token = get_current_token(ast));
                    if ((current_token->tt != TK_CLOSE_PAREN))
                    {
                        compile_error(current_token, s216, s217, 849);
                    }
                }
                else
                {
                    Variable_Decl_Node var_decl = (Variable_Decl_Node){symbol,0,extract_type(ast),true};
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_ASSIGN))
                    {
                        advance(ast);
                        Expression default_val = ast_create_expr(ast, ast->current_scope, false);
                        array_append((default_vals), (default_val));
                    }
                    array_append((args), (var_decl));
                }
            }
            ast_match(ast, TK_CLOSE_PAREN, s218, 862);
            advance(ast);
            (current_token = get_current_token(ast));
            Type* return_type = 0;
            if ((current_token->tt == TK_ARROW))
            {
                (return_type = calloc(1, sizeof(Type)));
                advance(ast);
                Type type_ = extract_type(ast);
                memcpy(return_type, &type_, sizeof(Type));
            }
            (current_token = get_current_token(ast));
            Block_Node* proc_block_alloc = 0;
            if ((current_token->tt == TK_OPEN_CURLY))
            {
                advance(ast);
                Block_Node proc_block = create_block(ast, false, ast->current_scope, 0);
                Scope* scopes_tmp = ast->scopes;
                Scope* proc_scope = &scopes_tmp[proc_block.scope];
                for(int arg_i = 0;
(arg_i < array_size(args));(arg_i = (arg_i + 1)))
                {
                    array_append((proc_scope->map), (args[arg_i]));
                }
                (proc_block_alloc = calloc(1, sizeof(Block_Node)));
                memcpy(proc_block_alloc, &proc_block, sizeof(Block_Node));
                ast_match(ast, TK_CLOSE_CURLY, s219, 891);
            }
            else
if ((current_token->tt == TK_SEMICOLON))
            {
            }
            else
            {
                print_token(current_token);
                panic(s220, s221, 896);
            }
            (ast->parsing_generic_scope = saved_proc_generic_scope);
            Type_Proc proc_type = (Type_Proc){attributes,args,return_type,0,proc_block_alloc,default_vals,is_generic,generic_type_symbols,0,is_variadic,variadic_param,0};
            Type ret = (Type){._tag = 2,._2=proc_type};
            return ret;
        }
        else
if ((current_token->tt == TK_TYPE))
        {
            bool is_generic = false;
            advance(ast);
            Token* current_token = get_current_token(ast);
            Token* new_name = 0;
            Token** generic_type_symbols = array_new(Token*);
            bool start = true;
            if ((current_token->tt == TK_STRUCT))
            {
                Field* fields = array_new(Field);
                advance(ast);
                Token* current_token = get_current_token(ast);
                (current_token = get_current_token(ast));
                if ((current_token->tt == TK_OPEN_SQUARE))
                {
                    advance(ast);
                    (is_generic = true);
                    while(true)
                    {
                        (current_token = get_current_token(ast));
                        if (((current_token->tt == TK_CLOSE_SQUARE) && start))
                        {
                            compile_error(current_token, s222, s223, 937);
                        }
                        ast_match(ast, TK_WORD, s224, 939);
                        array_append((generic_type_symbols), (current_token));
                        advance(ast);
                        (current_token = get_current_token(ast));
                        if ((current_token->tt == TK_COMMA))
                        {
                            (start = false);
                            advance(ast);
                        }
                        else
if ((current_token->tt == TK_CLOSE_SQUARE))
                        {
                            advance(ast);
                            break;
                        }
                        else
                        {
                            compile_error(current_token, s225, s226, 950);
                        }
                    }
                }
                ast_match(ast, TK_OPEN_CURLY, s227, 954);
                advance(ast);
                bool saved_struct_generic_scope = ast->parsing_generic_scope;
                if (is_generic)
                {
                    (ast->parsing_generic_scope = true);
                }
                unsigned char tag = 0;
                while(true)
                {
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_CLOSE_CURLY))
                    {
                        break;
                    }
                    ast_match(ast, TK_WORD, s228, 966);
                    Token* name = current_token;
                    advance(ast);
                    ast_match(ast, TK_COLON, s229, 969);
                    advance(ast);
                    Type field_type = extract_type(ast);
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                    else
if ((current_token->tt != TK_CLOSE_CURLY))
                    {
                        string current_token_str = current_token->tok;
                        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = current_token_str}}, 1);
                        panic(s230, s231, 979);
                    }
                    Field field = (Field){name,field_type,tag};
                    array_append((fields), (field));
                    (tag = (tag + 1));
                }
                (ast->parsing_generic_scope = saved_struct_generic_scope);
                Type_Custom_Decl struct_type = (Type_Custom_Decl){0,fields,array_new(Attribute),is_generic,generic_type_symbols,new_name};
                Type ret = (Type){._tag = 6,._6=struct_type};
                return ret;
            }
            else
if ((current_token->tt == TK_CHOICE))
            {
                advance(ast);
                ast_match(ast, TK_OPEN_CURLY, s232, 993);
                advance(ast);
                unsigned char tag = 0;
                Field* fields = array_new(Field);
                while(true)
                {
                    Token* current_token = get_current_token(ast);
                    if ((current_token->tt == TK_CLOSE_CURLY))
                    {
                        break;
                    }
                    ast_match(ast, TK_WORD, s233, 1003);
                    Token* name = current_token;
                    Type t = extract_type(ast);
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                    else
if ((current_token->tt != TK_CLOSE_CURLY))
                    {
                        string tmp_str = current_token->tok;
                        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = tmp_str}}, 1);
                        panic(s234, s235, 1013);
                    }
                    Field field = (Field){name,t,tag};
                    array_append((fields), (field));
                    (tag = (tag + 1));
                }
                ast_match(ast, TK_CLOSE_CURLY, s236, 1019);
                Type_Choice choice_type = (Type_Choice){0,fields,array_new(Attribute),false};
                Type ret = (Type){._tag = 5,._5=choice_type};
                return ret;
            }
            else
            {
                panic(s237, s238, 1025);
            }
        }
        else
if ((current_token->tt == TK_STAR))
        {
            advance(ast);
            Type* inner_type = calloc(1, sizeof(Type));
            Type tmp = extract_type(ast);
            memcpy(inner_type, &tmp, sizeof(Type));
            Type_Pointer ptr = (Type_Pointer){inner_type,array_new(Attribute)};
            Type ret = (Type){._tag = 1,._1=ptr};
            return ret;
        }
        else
if ((current_token->tt == TK_OPEN_SQUARE))
        {
            advance(ast);
            (current_token = get_current_token(ast));
            if ((current_token->tt == TK_PLUS))
            {
                advance(ast);
                ast_match(ast, TK_CLOSE_SQUARE, s239, 1042);
                advance(ast);
                Type array_type_tmp = extract_type(ast);
                Type* array_type = calloc(1, sizeof(Type));
                memcpy(array_type, &array_type_tmp, sizeof(Type));
                Type_Dynamic_Array array = (Type_Dynamic_Array){array_type,array_new(Attribute),false};
                Type ret = (Type){._tag = 4,._4=array};
                return ret;
            }
            else
if ((current_token->tt == TK_CLOSE_SQUARE))
            {
                todo(s240, s241, 1051);
            }
            else
if (((current_token->tt == TK_WORD) || ((current_token->tt == TK_NUMBER) || is_operator(current_token))))
            {
                Expression size_tmp = ast_create_expr(ast, ast->current_scope, false);
                Expression* size = calloc(1, sizeof(Expression));
                memcpy(size, &size_tmp, sizeof(Expression));
                ast_match(ast, TK_CLOSE_SQUARE, s242, 1057);
                advance(ast);
                Type array_type_tmp = extract_type(ast);
                Type* array_type = calloc(1, sizeof(Type));
                memcpy(array_type, &array_type_tmp, sizeof(Type));
                Type_Array array = (Type_Array){size,array_type,array_new(Attribute)};
                Type ret = (Type){._tag = 3,._3=array};
                return ret;
            }
        }
        else
if ((current_token->tt == TK_AT))
        {
            Attribute* attributes = extract_attributes(ast);
            Token* tmp = get_current_token(ast);
            print_token(tmp);
            Type type_ = extract_type(ast);
            switch(type_._tag) {
            case 0: {
                Type_Builtin* t = &type_._0;
                (t->attributes = attributes);
                break;
            }
            case 1: {
                Type_Pointer* t = &type_._1;
                (t->attributes = attributes);
                break;
            }
            case 2: {
                Type_Proc* t = &type_._2;
                (t->attributes = attributes);
                break;
            }
            case 3: {
                Type_Array* t = &type_._3;
                (t->attributes = attributes);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &type_._4;
                (t->attributes = attributes);
                break;
            }
            case 5: {
                Type_Choice* t = &type_._5;
                todo(s243, s244, 1088);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &type_._6;
                todo(s245, s246, 1089);
                break;
            }
            case 7: {
                Type_Custom* t = &type_._7;
                (t->attributes = attributes);
                break;
            }
            case 8: {
                Type_Unknown* t = &type_._8;
                todo(s247, s248, 1093);
                break;
            }
            }
            return type_;
        }
        else
        {
            string current_token_str = current_token->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = current_token_str}}, 1);
            todo(s249, s250, 1099);
        }
    }
long pow(long base, long exponent)
    {
        if ((exponent < 0))
        {
            panic(s251, s252, 1105);
        }
        long num = 1;
        for(int i = 0;
(i < exponent);(i = (i + 1)))
        {
            (num = (base * num));
        }
        return num;
    }
long strtoi(string str)
    {
        if (((str.length > 2) && ((str.ptr[0] == 48) && (str.ptr[1] == 120))))
        {
            long num = 0;
            int base = 16;
            for(int i = (str.length - 1);
(i > 1);(i = (i - 1)))
            {
                unsigned char c = str.ptr[i];
                long c_num;
                if (((c >= 48) && (c <= 57)))
                {
                    (c_num = (c - 48));
                }
                else
if (((c >= 65) && (c <= 70)))
                {
                    (c_num = (c - 55));
                }
                else
if (((c >= 97) && (c <= 102)))
                {
                    (c_num = (c - 87));
                }
                else
                {
                    putc(c);
                    putc(10);
                    unreachable(s253, s254, 1136);
                }
                (num = (num + (c_num * pow(base, (str.length - (i + 1))))));
            }
            return num;
        }
        else
        {
            long num = 0;
            long base = 1;
            for(int i = (str.length - 1);
(i >= 0);(i = (i - 1)))
            {
                unsigned char c = str.ptr[i];
                long c_num = (c - 48);
                if (((c_num < 0) || (c_num > 9)))
                {
                    println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 2, ._2 = c}}, 1);
                    panic(s255, s256, 1151);
                }
                (num = ((c_num * base) + num));
                (base = (base * 10));
            }
            return num;
        }
    }
unsigned long validate_char(Token* t)
    {
        string char_str = t->tok;
        assert((char_str.length <= 2), s257, s258, 1165);
        if ((char_str.length == 2))
        {
            if ((char_str.ptr[0] == 92))
            {
                unsigned char c1 = char_str.ptr[1];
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
                    print((__lace_variadic_print[]){(__lace_variadic_print){._tag = 0, ._0 = s259}}, 1);
                    putc(92);
                    putc(c1);
                    putc(39);
                    putc(10);
                    todo(s260, s261, 1187);
                }
            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s262}, (__lace_variadic_println){._tag = 0, ._0 = char_str}, (__lace_variadic_println){._tag = 0, ._0 = s263}}, 3);
                todo(s264, s265, 1191);
            }
        }
        else
        {
            return char_str.ptr[0];
        }
    }
Expression parse_primary(Ast* ast, unsigned int scope, bool in_if)
    {
        Token* current_token = get_current_token(ast);
        if ((current_token->tt == TK_NUMBER))
        {
            Number_Node num = (Number_Node){strtoi(current_token->tok)};
            Expression ret = (Expression){._tag = 1,._1=num};
            advance(ast);
            return ret;
        }
        else
if ((current_token->tt == TK_SINGLE_QUOTE))
        {
            unsigned long val = validate_char(current_token);
            Number_Node num = (Number_Node){val};
            Expression ret = (Expression){._tag = 1,._1=num};
            advance(ast);
            return ret;
        }
        else
if ((current_token->tt == TK_WORD))
        {
            Token* peek = get_peek(ast);
            if ((peek->tt == TK_OPEN_PAREN))
            {
                Token* name = current_token;
                advance(ast);
                advance(ast);
                Expression* args = array_new(Expression);
                while(true)
                {
                    Token* current_token = get_current_token(ast);
                    if ((current_token->tt == TK_CLOSE_PAREN))
                    {
                        break;
                    }
                    Expression arg = ast_create_expr(ast, scope, false);
                    array_append((args), (arg));
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_CLOSE_PAREN))
                    {
                        break;
                    }
                    else
if ((current_token->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                }
                ast_match(ast, TK_CLOSE_PAREN, s266, 1232);
                advance(ast);
                Call_Node call = (Call_Node){name,args,0,0,0,0};
                Expression ret = (Expression){._tag = 3,._3=call};
                return ret;
            }
            else
if (((peek->tt == TK_OPEN_CURLY) && !in_if))
            {
                Token* name = current_token;
                advance(ast);
                advance(ast);
                (current_token = get_current_token(ast));
                Struct_Init_Node custom = (Struct_Init_Node){name,array_new(Expression),false,0};
                while((current_token->tt != TK_CLOSE_CURLY))
                {
                    Expression value = ast_create_expr(ast, scope, false);
                    (current_token = get_current_token(ast));
                    array_append((custom.exprs), (value));
                    if ((current_token->tt == TK_COMMA))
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
                    Type_Builtin* it = &init_type._0;
                    break;
                }
                case 1: {
                    Type_Pointer* it = &init_type._1;
                    break;
                }
                case 2: {
                    Type_Proc* it = &init_type._2;
                    break;
                }
                case 3: {
                    Type_Array* it = &init_type._3;
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* it = &init_type._4;
                    break;
                }
                case 5: {
                    Type_Choice* it = &init_type._5;
                    break;
                }
                case 6: {
                    Type_Custom_Decl* it = &init_type._6;
                    break;
                }
                case 7: {
                    Type_Custom* it = &init_type._7;
                    (concrete_name = it->name);
                    break;
                }
                case 8: {
                    Type_Unknown* it = &init_type._8;
                    break;
                }
                }
                ast_match(ast, TK_OPEN_CURLY, s267, 1272);
                advance(ast);
                (current_token = get_current_token(ast));
                Struct_Init_Node custom = (Struct_Init_Node){concrete_name,array_new(Expression),false,0};
                while((current_token->tt != TK_CLOSE_CURLY))
                {
                    Expression value = ast_create_expr(ast, scope, false);
                    (current_token = get_current_token(ast));
                    array_append((custom.exprs), (value));
                    if ((current_token->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                }
                advance(ast);
                Expression ret = (Expression){._tag = 6,._6=custom};
                return ret;
            }
            else
if ((peek->tt == TK_OPEN_SQUARE))
            {
                Variable_Node variable = (Variable_Node){get_current_token(ast),false};
                Expression base_tmp = (Expression){._tag = 2,._2=variable};
                Expression* base_alloc = calloc(1, sizeof(Expression));
                memcpy(base_alloc, &base_tmp, sizeof(Expression));
                Expression* expr_alloc = calloc(1, sizeof(Expression));
                int op = get_op(peek);
                advance(ast);
                ast_match(ast, TK_OPEN_SQUARE, s268, 1295);
                advance(ast);
                Expression expr = ast_create_expr(ast, scope, in_if);
                ast_match(ast, TK_CLOSE_SQUARE, s269, 1298);
                advance(ast);
                memcpy(expr_alloc, &expr, sizeof(Expression));
                (expr_alloc->_tag = get_expr_tag(&expr));
                string tmp_str = current_token->tok;
                Unary_Node unary = (Unary_Node){op,base_alloc,expr_alloc,0};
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
if ((current_token->tt == TK_DOUBLE_QUOTE))
        {
            String_Literal string_literal = (String_Literal){current_token->tok,ast->strings_index};
            array_append((ast->strings), (string_literal));
            Expression ret = (Expression){._tag = 4,._4=string_literal};
            (ast->strings_index = (ast->strings_index + 1));
            advance(ast);
            return ret;
        }
        else
if ((current_token->tt == TK_OPEN_PAREN))
        {
            advance(ast);
            Expression expr = ast_create_expr(ast, scope, false);
            ast_match(ast, TK_CLOSE_PAREN, s270, 1325);
            advance(ast);
            return expr;
        }
        else
if (((current_token->tt == TK_TILDE) || ((current_token->tt == TK_AMPERSAND) || ((current_token->tt == TK_NOT) || (current_token->tt == TK_SUB)))))
        {
            Expression* base_alloc = calloc(1, sizeof(Expression));
            int op = 0;
            if ((current_token->tt == TK_SUB))
            {
                (op = OP_NEG);
            }
            else
            {
                (op = get_op(current_token));
            }
            advance(ast);
            Expression expr = parse_primary(ast, scope, in_if);
            memcpy(base_alloc, &expr, sizeof(Expression));
            (base_alloc->_tag = get_expr_tag(&expr));
            Unary_Node unary = (Unary_Node){op,base_alloc,0,0};
            Expression ret = (Expression){._tag = 5,._5=unary};
            return ret;
        }
        else
if ((current_token->tt == TK_CAST))
        {
            Expression* base_alloc = calloc(1, sizeof(Expression));
            int op = get_op(current_token);
            advance(ast);
            ast_match(ast, TK_OPEN_PAREN, s271, 1353);
            advance(ast);
            Type type_ = extract_type(ast);
            ast_match(ast, TK_CLOSE_PAREN, s272, 1356);
            advance(ast);
            Expression expr = parse_primary(ast, scope, in_if);
            memcpy(base_alloc, &expr, sizeof(Expression));
            Unary_Node unary = (Unary_Node){op,base_alloc,0,calloc(1, sizeof(Type))};
            memcpy(unary.cast_to, &type_, sizeof(Type));
            Expression ret = (Expression){._tag = 5,._5=unary};
            return ret;
        }
        else
if ((current_token->tt == TK_OPEN_SQUARE))
        {
            ast_match(ast, TK_OPEN_SQUARE, s273, 1366);
            advance(ast);
            Array_Literal array_lit = {0};
            (array_lit.elements = array_new(Expression));
            Token* current_token = get_current_token(ast);
            while(true)
            {
                if ((current_token->tt == TK_CLOSE_SQUARE))
                {
                    break;
                }
                else
if ((current_token->tt == TK_COMMA))
                {
                    advance(ast);
                }
                Expression element = ast_create_expr(ast, scope, false);
                array_append((array_lit.elements), (element));
                (current_token = get_current_token(ast));
            }
            ast_match(ast, TK_CLOSE_SQUARE, s274, 1381);
            advance(ast);
            Expression ret = (Expression){._tag = 7,._7=array_lit};
            return ret;
        }
        else
        {
            compile_error(current_token, s275, s276, 1386);
        }
    }
string get_op_string(int op)
    {
        if ((op == OP_ADD))
        {
            return s277;
        }
        else
if ((op == OP_SUB))
        {
            return s278;
        }
        else
if ((op == OP_MUL))
        {
            return s279;
        }
        else
if ((op == OP_DIV))
        {
            return s280;
        }
        else
if ((op == OP_OR))
        {
            return s281;
        }
        else
if ((op == OP_LOGICAL_OR))
        {
            return s282;
        }
        else
if ((op == OP_LOGICAL_AND))
        {
            return s283;
        }
        else
if ((op == OP_GT))
        {
            return s284;
        }
        else
if ((op == OP_GTE))
        {
            return s285;
        }
        else
if ((op == OP_LT))
        {
            return s286;
        }
        else
if ((op == OP_LTE))
        {
            return s287;
        }
        else
if ((op == OP_EQUAL))
        {
            return s288;
        }
        else
if ((op == OP_NOT_EQUAL))
        {
            return s289;
        }
        else
if ((op == OP_REFERENCE))
        {
            return s290;
        }
        else
if ((op == OP_ASSIGN))
        {
            return s291;
        }
        else
if ((op == OP_ARRAY_INDEX))
        {
            return s292;
        }
        else
if ((op == OP_ACCESS))
        {
            return s293;
        }
        else
if ((op == OP_NOT))
        {
            return s294;
        }
        else
if ((op == OP_AND))
        {
            return s295;
        }
        else
if ((op == OP_LEFT_SHIFT))
        {
            return s296;
        }
        else
if ((op == OP_RIGHT_SHIFT))
        {
            return s297;
        }
        else
if ((op == OP_BITWISE_XOR))
        {
            return s298;
        }
        else
if ((op == OP_BITWISE_NOT))
        {
            return s299;
        }
        else
if ((op == OP_ADD_ASSIGN))
        {
            return s300;
        }
        else
if ((op == OP_SUB_ASSIGN))
        {
            return s301;
        }
        else
if ((op == OP_DEREF))
        {
            return s302;
        }
        else
if ((op == OP_MOD))
        {
            return s303;
        }
        else
        {
            todo(s304, s305, 1446);
        }
    }
int PREC_SENTINEL = 1024;
int get_op(Token* token)
    {
        if ((token->tt == TK_PLUS))
        {
            return OP_ADD;
        }
        else
if ((token->tt == TK_SUB))
        {
            return OP_SUB;
        }
        else
if ((token->tt == TK_STAR))
        {
            return OP_MUL;
        }
        else
if ((token->tt == TK_SLASH))
        {
            return OP_DIV;
        }
        else
if ((token->tt == TK_OR))
        {
            return OP_OR;
        }
        else
if ((token->tt == TK_LOGICAL_OR))
        {
            return OP_LOGICAL_OR;
        }
        else
if ((token->tt == TK_LOGICAL_AND))
        {
            return OP_LOGICAL_AND;
        }
        else
if ((token->tt == TK_GT))
        {
            return OP_GT;
        }
        else
if ((token->tt == TK_GTE))
        {
            return OP_GTE;
        }
        else
if ((token->tt == TK_LT))
        {
            return OP_LT;
        }
        else
if ((token->tt == TK_LTE))
        {
            return OP_LTE;
        }
        else
if ((token->tt == TK_EQUAL))
        {
            return OP_EQUAL;
        }
        else
if ((token->tt == TK_NOT_EQUAL))
        {
            return OP_NOT_EQUAL;
        }
        else
if ((token->tt == TK_AMPERSAND))
        {
            return OP_REFERENCE;
        }
        else
if ((token->tt == TK_ASSIGN))
        {
            return OP_ASSIGN;
        }
        else
if ((token->tt == TK_OPEN_SQUARE))
        {
            return OP_ARRAY_INDEX;
        }
        else
if ((token->tt == TK_DOT))
        {
            return OP_ACCESS;
        }
        else
if ((token->tt == TK_NOT))
        {
            return OP_NOT;
        }
        else
if ((token->tt == TK_LEFT_SHIFT))
        {
            return OP_LEFT_SHIFT;
        }
        else
if ((token->tt == TK_RIGHT_SHIFT))
        {
            return OP_RIGHT_SHIFT;
        }
        else
if ((token->tt == TK_HAT))
        {
            return OP_BITWISE_XOR;
        }
        else
if ((token->tt == TK_TILDE))
        {
            return OP_BITWISE_NOT;
        }
        else
if ((token->tt == TK_ADD_ASSIGN))
        {
            return OP_ADD_ASSIGN;
        }
        else
if ((token->tt == TK_SUB_ASSIGN))
        {
            return OP_SUB_ASSIGN;
        }
        else
if ((token->tt == TK_DEREF))
        {
            return OP_DEREF;
        }
        else
if ((token->tt == TK_PERCENT))
        {
            return OP_MOD;
        }
        else
if ((token->tt == TK_CAST))
        {
            return OP_CAST;
        }
        else
        {
            string str = token->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = str}}, 1);
            panic(s306, s307, 1511);
        }
    }
int get_prec(Ast* ast, Token* token)
    {
        if (((token->tt == TK_OPEN_SQUARE) || (token->tt == TK_DOT)))
        {
            return 14;
        }
        else
if (((token->tt == TK_DEREF) || ((token->tt == TK_AMPERSAND) || (token->tt == TK_CAST))))
        {
            return 13;
        }
        else
if ((token->tt == TK_TILDE))
        {
            return 12;
        }
        else
if (((token->tt == TK_STAR) || ((token->tt == TK_SLASH) || (token->tt == TK_PERCENT))))
        {
            return 11;
        }
        else
if (((token->tt == TK_PLUS) || (token->tt == TK_SUB)))
        {
            return 10;
        }
        else
if (((token->tt == TK_LEFT_SHIFT) || (token->tt == TK_RIGHT_SHIFT)))
        {
            return 9;
        }
        else
if (((token->tt == TK_GT) || (token->tt == TK_GTE)))
        {
            return 8;
        }
        else
if (((token->tt == TK_LT) || (token->tt == TK_LTE)))
        {
            return 8;
        }
        else
if (((token->tt == TK_EQUAL) || (token->tt == TK_NOT_EQUAL)))
        {
            return 7;
        }
        else
if ((token->tt == TK_HAT))
        {
            return 6;
        }
        else
if ((token->tt == TK_OR))
        {
            return 5;
        }
        else
if ((token->tt == TK_LOGICAL_AND))
        {
            return 4;
        }
        else
if ((token->tt == TK_LOGICAL_OR))
        {
            return 3;
        }
        else
if (((token->tt == TK_ASSIGN) || ((token->tt == TK_ADD_ASSIGN) || (token->tt == TK_SUB_ASSIGN))))
        {
            return 2;
        }
        else
if (((token->tt == TK_SEMICOLON) || ((token->tt == TK_COMMA) || ((token->tt == TK_CLOSE_PAREN) || ((token->tt == TK_CLOSE_SQUARE) || ((token->tt == TK_OPEN_CURLY) || (token->tt == TK_CLOSE_CURLY)))))))
        {
            return PREC_SENTINEL;
        }
        else
        {
            string str = token->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s308}, (__lace_variadic_println){._tag = 0, ._0 = str}, (__lace_variadic_println){._tag = 0, ._0 = s309}}, 3);
            panic(s310, s311, 1559);
        }
    }
int get_expr_tag(Expression* expr_)
    {
        Expression* expr = expr_;
        switch(expr->_tag) {
        case 0: {
            Binary_Node* _e = &expr->_0;
            return 0;
            break;
        }
        case 1: {
            Number_Node* _e = &expr->_1;
            return 1;
            break;
        }
        case 2: {
            Variable_Node* _e = &expr->_2;
            return 2;
            break;
        }
        case 3: {
            Call_Node* _e = &expr->_3;
            return 3;
            break;
        }
        case 4: {
            String_Literal* _e = &expr->_4;
            return 4;
            break;
        }
        case 5: {
            Unary_Node* _e = &expr->_5;
            return 5;
            break;
        }
        case 6: {
            Struct_Init_Node* _e = &expr->_6;
            return 6;
            break;
        }
        case 7: {
            Array_Literal* _e = &expr->_7;
            return 7;
            break;
        }
        }
    }
Binary_Node ast_create_binary(int op, Expression lhs, Expression rhs)
    {
        Expression* lhs_alloc = calloc(1, sizeof(Expression));
        Expression* rhs_alloc = calloc(1, sizeof(Expression));
        memcpy(lhs_alloc, &lhs, sizeof(Expression));
        memcpy(rhs_alloc, &rhs, sizeof(Expression));
        (lhs_alloc->_tag = get_expr_tag(&lhs));
        (rhs_alloc->_tag = get_expr_tag(&rhs));
        Binary_Node ret = (Binary_Node){op,lhs_alloc,rhs_alloc,false};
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
            if ((op_token->tt == TK_DEREF))
            {
                Expression* base_alloc = calloc(1, sizeof(Expression));
                int op = get_op(op_token);
                memcpy(base_alloc, &lhs, sizeof(Expression));
                (base_alloc->_tag = get_expr_tag(&lhs));
                Unary_Node unary = (Unary_Node){op,base_alloc,0};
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
        ast_match(ast, TK_FOR, s312, 1656);
        advance(ast);
        Token* peek = get_peek(ast);
        bool is_classic_for = false;
        Expression* expr = 0;
        Statement* init = 0;
        Expression* post = 0;
        unsigned int for_scope = scope;
        Token* current_token = get_current_token(ast);
        if ((current_token->tt == TK_OPEN_CURLY))
        {
            advance(ast);
            Block_Node block = create_block(ast, false, scope, 0);
            For_Node for_node = (For_Node){block,is_classic_for,init,expr,post};
            return for_node;
        }
        if ((peek->tt == TK_COLON))
        {
            (for_scope = create_new_scope(ast, for_scope));
            (init = create_statement(ast, for_scope));
            ast_match(ast, TK_SEMICOLON, s313, 1681);
            advance(ast);
            Expression expr_tmp = ast_create_expr(ast, scope, true);
            (expr = calloc(1, sizeof(Expression)));
            memcpy(expr, &expr_tmp, sizeof(Expression));
            ast_match(ast, TK_SEMICOLON, s314, 1687);
            advance(ast);
            Expression post_tmp = ast_create_expr(ast, scope, true);
            (post = calloc(1, sizeof(Expression)));
            memcpy(post, &post_tmp, sizeof(Expression));
            (is_classic_for = true);
        }
        else
        {
            Expression expr_tmp = ast_create_expr(ast, scope, true);
            (expr = calloc(1, sizeof(Expression)));
            memcpy(expr, &expr_tmp, sizeof(Expression));
        }
        ast_match(ast, TK_OPEN_CURLY, s315, 1700);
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
        if ((current_token->tt == TK_IF))
        {
            advance(ast);
        }
        else
if (((current_token->tt == TK_ELSE) && (peek->tt == TK_OPEN_CURLY)))
        {
            (skip_condition = true);
            (is_else = true);
            advance(ast);
        }
        else
if (((current_token->tt == TK_ELSE) && (peek->tt == TK_IF)))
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
            memcpy(condition, &expr, sizeof(Expression));
        }
        ast_match(ast, TK_OPEN_CURLY, s316, 1737);
        advance(ast);
        Block_Node if_block = create_block(ast, false, scope, 0);
        ast_match(ast, TK_CLOSE_CURLY, s317, 1740);
        (peek = get_peek(ast));
        If_Node* next = 0;
        if ((peek->tt == TK_ELSE))
        {
            advance(ast);
            If_Node next_if = ast_create_if(ast, scope);
            (next = calloc(1, sizeof(If_Node)));
            memcpy(next, &next_if, sizeof(If_Node));
        }
        If_Node if_node = (If_Node){if_block,condition,next,is_else};
        return if_node;
    }
bool is_operator(Token* token)
    {
        if ((token->tt == TK_GT))
        {
            return true;
        }
        else
if ((token->tt == TK_GTE))
        {
            return true;
        }
        else
if ((token->tt == TK_LT))
        {
            return true;
        }
        else
if ((token->tt == TK_LTE))
        {
            return true;
        }
        else
if ((token->tt == TK_ASSIGN))
        {
            return true;
        }
        else
if ((token->tt == TK_ADD_ASSIGN))
        {
            return true;
        }
        else
if ((token->tt == TK_SUB_ASSIGN))
        {
            return true;
        }
        else
if ((token->tt == TK_PLUS))
        {
            return true;
        }
        else
if ((token->tt == TK_DOT))
        {
            return true;
        }
        else
if ((token->tt == TK_LOGICAL_OR))
        {
            return true;
        }
        else
if ((token->tt == TK_LOGICAL_AND))
        {
            return true;
        }
        else
if ((token->tt == TK_OPEN_SQUARE))
        {
            return true;
        }
        else
if ((token->tt == TK_AMPERSAND))
        {
            return true;
        }
        else
if ((token->tt == TK_OR))
        {
            return true;
        }
        else
if ((token->tt == TK_NOT))
        {
            return true;
        }
        else
if ((token->tt == TK_LEFT_SHIFT))
        {
            return true;
        }
        else
if ((token->tt == TK_RIGHT_SHIFT))
        {
            return true;
        }
        else
if ((token->tt == TK_SLASH))
        {
            return true;
        }
        else
if ((token->tt == TK_STAR))
        {
            return true;
        }
        else
if ((token->tt == TK_DEREF))
        {
            return true;
        }
        else
if ((token->tt == TK_CAST))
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
        memcpy(stmt_alloc, &stmt, sizeof(Statement));
        return stmt_alloc;
    }
string add_current_directory(Ast* ast, string filename)
    {
        Token filepath_tmp = ast->tokens[0];
        string filepath_tmp_str = filepath_tmp.filename;
        int cut_index = 0;
        for(int i = 0;
(i < filepath_tmp_str.length);(i = (i + 1)))
        {
            if ((filepath_tmp_str.ptr[i] == 47))
            {
                (cut_index = i);
            }
        }
        string ret;
        if ((cut_index != 0))
        {
            String_Builder sb = {0};
            for(int i = 0;
(i < (cut_index + 1));(i = (i + 1)))
            {
                sb_push(&sb, filepath_tmp_str.ptr[i]);
            }
            for(int i = 0;
(i < filename.length);(i = (i + 1)))
            {
                sb_push(&sb, filename.ptr[i]);
            }
            (ret = sb_to_string(&sb));
            sb_free(&sb);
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
        sb_push_str(&sb, s318);
        sb_push_str(&sb, proc_name->tok);
        string name_str = sb_to_string(&sb);
        sb_free(&sb);
        Token tok_tmp = create_token((0 - 1), (0 - 1), name_str, s319);
        Token* ret = calloc(1, sizeof(Token));
        memcpy(ret, &tok_tmp, sizeof(Token));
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
        if ((current_token->tt == TK_WORD))
        {
            Expression* rhs = 0;
            Token* name = current_token;
            Token* peek = get_peek(ast);
            if ((peek->tt == TK_COLON))
            {
                advance(ast);
                advance(ast);
                Type stmt_type = extract_type(ast);
                bool skip = false;
                bool rhs_check = true;
                switch(stmt_type._tag) {
                case 0: {
                    Type_Builtin* type_ = &stmt_type._0;
                    break;
                }
                case 1: {
                    Type_Pointer* type_ = &stmt_type._1;
                    break;
                }
                case 2: {
                    Type_Proc* type_ = &stmt_type._2;
                    (type_->name = name);
                    if (type_->is_variadic)
                    {
                        if ((type_->block == 0))
                        {
                            compile_error(name, s320, s321, 1894);
                        }
                        Token* choice_name_tok = make_variadic_choice_name(name);
                        (type_->variadic_choice_name = choice_name_tok);
                        Type_Custom inner_custom = (Type_Custom){choice_name_tok,array_new(Attribute)};
                        Type* inner_type = calloc(1, sizeof(Type));
                        Type inner_tmp = (Type){._tag = 7,._7=inner_custom};
                        memcpy(inner_type, &inner_tmp, sizeof(Type));
                        Type_Dynamic_Array dyn = (Type_Dynamic_Array){inner_type,array_new(Attribute),true};
                        Type dyn_type = (Type){._tag = 4,._4=dyn};
                        Token* vp = type_->variadic_param;
                        Variable_Decl_Node vp_decl = (Variable_Decl_Node){vp,0,dyn_type,true};
                        Block_Node* blk = type_->block;
                        Scope* scopes_tmp = ast->scopes;
                        Scope* proc_scope = &scopes_tmp[blk->scope];
                        array_append((proc_scope->map), (vp_decl));
                    }
                    Proc_Header_Node proc_header = (Proc_Header_Node){name,type_->args,type_->return_type,type_->attributes,type_->is_generic,type_->is_variadic,type_->variadic_param,type_->variadic_choice_name};
                    array_append((ast->procs), (proc_header));
                    (rhs_check = false);
                    break;
                }
                case 3: {
                    Type_Array* type_ = &stmt_type._3;
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* type_ = &stmt_type._4;
                    break;
                }
                case 5: {
                    Type_Choice* type_ = &stmt_type._5;
                    (type_->name = name);
                    array_append((ast->types), (stmt_type));
                    (skip = true);
                    (rhs_check = false);
                    break;
                }
                case 6: {
                    Type_Custom_Decl* type_ = &stmt_type._6;
                    (type_->name = name);
                    array_append((ast->types), (stmt_type));
                    (skip = true);
                    (rhs_check = false);
                    break;
                }
                case 7: {
                    Type_Custom* type_ = &stmt_type._7;
                    break;
                }
                case 8: {
                    Type_Unknown* type_ = &stmt_type._8;
                    unreachable(s322, s323, 1946);
                    break;
                }
                }
                Token* ct = get_current_token(ast);
                if (((ct->tt == TK_ASSIGN) && rhs_check))
                {
                    ast_match(ast, TK_ASSIGN, s324, 1952);
                    advance(ast);
                    Expression r = ast_create_expr(ast, scope, false);
                    (rhs = calloc(1, sizeof(Expression)));
                    memcpy(rhs, &r, sizeof(Expression));
                    ast_match(ast, TK_SEMICOLON, s325, 1957);
                }
                if (!skip)
                {
                    Variable_Decl_Node var_decl = (Variable_Decl_Node){name,rhs,stmt_type,false};
                    Decl_Node decl = (Decl_Node){._tag = 0,._0=var_decl};
                    Statement stmt = (Statement){._tag = 1,._1=decl};
                    (stmt_ret = copy_statement(stmt));
                    Scope* s = &ast->scopes[scope];
                    array_append((s->map), (var_decl));
                }
            }
            else
if ((peek->tt == TK_OPEN_PAREN))
            {
                assert(!root, s326, s327, 1969);
                Expression expr = ast_create_expr(ast, scope, false);
                Expression_Statement expr_stmt = (Expression_Statement){._tag = 0,._0=expr};
                Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
                (stmt_ret = copy_statement(stmt));
            }
            else
if ((is_operator(peek) || (peek->tt == TK_OPEN_PAREN)))
            {
                if (root)
                {
                    print_token(current_token);
                }
                assert(!root, s328, s329, 1978);
                Expression expr = ast_create_expr(ast, scope, false);
                Expression_Statement expr_stmt = (Expression_Statement){._tag = 0,._0=expr};
                Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
                (stmt_ret = copy_statement(stmt));
            }
            else
if ((peek->tt == TK_SHORT_ASSIGN))
            {
                advance(ast);
                advance(ast);
                Expression r = ast_create_expr(ast, scope, false);
                (rhs = calloc(1, sizeof(Expression)));
                memcpy(rhs, &r, sizeof(Expression));
                ast_match(ast, TK_SEMICOLON, s330, 1990);
                Type_Unknown unknown = (Type_Unknown){false,0};
                Type stmt_type = (Type){._tag = 8,._8=unknown};
                Variable_Decl_Node var_decl = (Variable_Decl_Node){name,rhs,stmt_type,false};
                Decl_Node decl = (Decl_Node){._tag = 0,._0=var_decl};
                Scope* s = &ast->scopes[scope];
                array_append((s->map), (var_decl));
                Statement stmt = (Statement){._tag = 1,._1=decl};
                (stmt_ret = copy_statement(stmt));
            }
            else
            {
                string tmp = current_token->tok;
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s331}, (__lace_variadic_println){._tag = 0, ._0 = tmp}, (__lace_variadic_println){._tag = 0, ._0 = s332}}, 3);
                print_token(current_token);
                panic(s333, s334, 2003);
            }
        }
        else
if ((current_token->tt == TK_RETURN))
        {
            advance(ast);
            (current_token = get_current_token(ast));
            Expression* expr = 0;
            if ((current_token->tt != TK_SEMICOLON))
            {
                Expression expr_tmp = ast_create_expr(ast, scope, false);
                (expr = calloc(1, sizeof(Expression)));
                Return_Node return_node = (Return_Node){expr};
                memcpy(return_node.expr, &expr_tmp, sizeof(Expression));
                ast_match(ast, TK_SEMICOLON, s335, 2014);
                Statement stmt = (Statement){._tag = 2,._2=return_node};
                (stmt_ret = copy_statement(stmt));
            }
            else
            {
                Return_Node return_node = (Return_Node){expr};
                ast_match(ast, TK_SEMICOLON, s336, 2019);
                Statement stmt = (Statement){._tag = 2,._2=return_node};
                (stmt_ret = copy_statement(stmt));
            }
        }
        else
if ((current_token->tt == TK_OPEN_PAREN))
        {
            assert(!root, s337, s338, 2024);
            Expression expr = ast_create_expr(ast, scope, false);
            Expression_Statement expr_stmt = (Expression_Statement){._tag = 0,._0=expr};
            Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_IF))
        {
            If_Node if_node = ast_create_if(ast, scope);
            Expression_Statement_With_Block expr_stmt_with_block = (Expression_Statement_With_Block){._tag = 0,._0=if_node};
            Expression_Statement expr_stmt = (Expression_Statement){._tag = 1,._1=expr_stmt_with_block};
            Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_FOR))
        {
            For_Node for_node = ast_create_for(ast, scope);
            Expression_Statement_With_Block expr_stmt_with_block = (Expression_Statement_With_Block){._tag = 1,._1=for_node};
            Expression_Statement expr_stmt = (Expression_Statement){._tag = 1,._1=expr_stmt_with_block};
            Statement stmt = (Statement){._tag = 0,._0=expr_stmt};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_INCLUDE))
        {
            advance(ast);
            Token* filepath = get_current_token(ast);
            advance(ast);
            ast_match(ast, TK_SEMICOLON, s339, 2045);
            string filepath_str = filepath->tok;
            string new_filename = add_current_directory(ast, filepath_str);
            string file_src = read_file_to_string(new_filename);
            Token* tokens = tokenize(&file_src, filepath_str);
            for(int i = (array_size(tokens) - 1);
(i >= 0);(i = (i - 1)))
            {
                array_insert((ast->tokens), (tokens[i]), ((ast->index + 1)));
            }
            for(int i = 0;
(i < array_size(ast->tokens));(i = (i + 1)))
            {
                print_token(&ast->tokens[i]);
            }
        }
        else
if ((current_token->tt == TK_CONTINUE))
        {
            advance(ast);
            ast_match(ast, TK_SEMICOLON, s340, 2064);
            Continue_Node cont = (Continue_Node){0};
            Statement stmt = (Statement){._tag = 3,._3=cont};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_BREAK))
        {
            advance(ast);
            ast_match(ast, TK_SEMICOLON, s341, 2070);
            Break_Node b = (Break_Node){0};
            Statement stmt = (Statement){._tag = 4,._4=b};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_MATCH))
        {
            Token* match_token = current_token;
            advance(ast);
            ast_match(ast, TK_WORD, s342, 2078);
            Token* subject_name = get_current_token(ast);
            Variable_Decl_Node* subject = 0;
            advance(ast);
            (current_token = get_current_token(ast));
            Field* fields = array_new(Field);
            Block_Node* blocks = array_new(Block_Node);
            unsigned char match_kind = MATCH_UNKNOWN;
            bool needs_deref = false;
            if ((current_token->tt == TK_SHORT_ASSIGN))
            {
                (match_kind = MATCH_SWITCH);
                advance(ast);
                Expression subject_expr = ast_create_expr(ast, scope, true);
                Expression* subject_rhs = allocate_expression(&subject_expr);
                ast_match(ast, TK_OPEN_CURLY, s343, 2092);
                advance(ast);
                Type_Unknown t_unknown = (Type_Unknown){false,0};
                Type subject_type = (Type){._tag = 8,._8=t_unknown};
                Variable_Decl_Node subject_tmp = (Variable_Decl_Node){subject_name,subject_rhs,subject_type,false};
                (subject = malloc(sizeof(Variable_Decl_Node)));
                memcpy(subject, &subject_tmp, sizeof(Variable_Decl_Node));
                Type_Unknown tu = (Type_Unknown){0,0};
                Type t = (Type){._tag = 8,._8=tu};
                while(true)
                {
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_CLOSE_CURLY))
                    {
                        break;
                    }
                    ast_match(ast, TK_WORD, s344, 2111);
                    Token* name = current_token;
                    Field field = (Field){name,t,0};
                    array_append((fields), (field));
                    advance(ast);
                    ast_match(ast, TK_FAT_ARROW, s345, 2118);
                    advance(ast);
                    ast_match(ast, TK_OPEN_CURLY, s346, 2121);
                    advance(ast);
                    Block_Node block = create_block(ast, false, scope, 1);
                    array_append((blocks), (block));
                    Token* save = get_current_token(ast);
                    ast_match(ast, TK_CLOSE_CURLY, s347, 2127);
                    advance(ast);
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                    else
if ((current_token->tt == TK_WORD))
                    {
                        compile_error(save, s348, s349, 2133);
                    }
                }
            }
            else
            {
                (match_kind = MATCH_SWITCH);
                todo(s350, s351, 2138);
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
            string tmp = current_token->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s352}, (__lace_variadic_println){._tag = 0, ._0 = tmp}, (__lace_variadic_println){._tag = 0, ._0 = s353}}, 3);
            panic(s354, s355, 2149);
        }
        return stmt_ret;
    }
Block_Node create_block(Ast* ast, bool root, unsigned int parent_scope, unsigned int reserve)
    {
        Block_Node block = {0};
        (block.statements = array_new(Statement));
        (block.scope = create_new_scope(ast, parent_scope));
        (block.defers = array_new(Expression));
        (block.defer_positions = array_new(int));
        (ast->current_scope = block.scope);
        for(int i = 0;
(i < reserve);(i = (i + 1)))
        {
            Reserve_Statement reserve = (Reserve_Statement){0};
            Statement stmt = (Statement){._tag = 5,._5=reserve};
            array_append((block.statements), (stmt));
        }
        while(true)
        {
            Token* current_token = get_current_token(ast);
            if ((current_token->tt == TK_CLOSE_CURLY))
            {
                if (root)
                {
                    panic(s356, s357, 2173);
                }
                else
                {
                    break;
                }
            }
            if ((current_token->tt == TK_DEFER))
            {
                if (root)
                {
                    compile_error(current_token, s358, s359, 2181);
                }
                advance(ast);
                Expression defer_expr = ast_create_expr(ast, block.scope, false);
                ast_match(ast, TK_SEMICOLON, s360, 2185);
                array_append((block.defers), (defer_expr));
                array_append((block.defer_positions), (array_size(block.statements)));
            }
            else
            {
                Statement* stmt = create_statement(ast, block.scope);
                if ((stmt != 0))
                {
                    array_append((block.statements), (stmt[0]));
                }
            }
            advance(ast);
            if ((ast->index >= array_size(ast->tokens)))
            {
                break;
            }
        }
        if (root)
        {
        }
        (ast->current_scope = parent_scope);
        return block;
    }
void add_buildtin_procs(Ast* a)
    {
    }
string resolve_include_path(string base_file, string include_path)
    {
        int cut = 0;
        for(int i = 0;
(i < base_file.length);(i = (i + 1)))
        {
            if ((base_file.ptr[i] == 47))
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
(i < (cut + 1));(i = (i + 1)))
        {
            sb_push(&sb, base_file.ptr[i]);
        }
        for(int i = 0;
(i < include_path.length);(i = (i + 1)))
        {
            sb_push(&sb, include_path.ptr[i]);
        }
        return sb_to_string(&sb);
    }
Token* expand_includes(Token* tokens, string base_filename)
    {
        Token* result = array_new(Token);
        int len = array_size(tokens);
        int i = 0;
        while((i < len))
        {
            Token tok = tokens[i];
            if ((tok.tt != TK_INCLUDE))
            {
                array_append((result), (tok));
                (i = (i + 1));
            }
            else
            {
                assert(((i + 2) < len), s361, s362, 2250);
                Token filepath_tok = tokens[(i + 1)];
                string filepath_str = filepath_tok.tok;
                Token semicolon_tok = tokens[(i + 2)];
                assert((semicolon_tok.tt == TK_SEMICOLON), s363, s364, 2254);
                string full_path = resolve_include_path(base_filename, filepath_str);
                string src = read_file_to_string(full_path);
                register_source(filepath_str, src);
                Token* child_tokens = tokenize(&src, filepath_str);
                Token* expanded = expand_includes(child_tokens, full_path);
                for(int j = 0;
(j < array_size(expanded));(j = (j + 1)))
                {
                    array_append((result), (expanded[j]));
                }
                array_free(child_tokens);
                array_free(expanded);
                (i = (i + 3));
            }
        }
        return result;
    }
string get_c_type(Type type__, bool safe)
    {
        Type type_ = type__;
        switch(type_._tag) {
        case 0: {
            Type_Builtin* t = &type_._0;
            string c_type;
            if ((t->kind == TYPE_U8))
            {
                (c_type = s365);
            }
            else
if ((t->kind == TYPE_U16))
            {
                (c_type = s366);
            }
            else
if ((t->kind == TYPE_U32))
            {
                (c_type = s367);
            }
            else
if ((t->kind == TYPE_U64))
            {
                (c_type = s368);
            }
            else
if ((t->kind == TYPE_I8))
            {
                (c_type = s369);
            }
            else
if ((t->kind == TYPE_I16))
            {
                (c_type = s370);
            }
            else
if ((t->kind == TYPE_I32))
            {
                (c_type = s371);
            }
            else
if ((t->kind == TYPE_I64))
            {
                (c_type = s372);
            }
            else
if ((t->kind == TYPE_BOOL))
            {
                (c_type = s373);
            }
            else
if ((t->kind == TYPE_STRING))
            {
                (c_type = s374);
            }
            else
if ((t->kind == TYPE_VOID_PTR))
            {
                if (safe)
                {
                    (c_type = s375);
                }
                else
                {
                    (c_type = s376);
                }
            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s377}, (__lace_variadic_println){._tag = 2, ._2 = t->kind}}, 2);
                assert(false, s378, s379, 2312);
            }
            String_Builder sb = {0};
            sb_push_str(&sb, attributes_to_string(t->attributes));
            sb_push_str(&sb, c_type);
            string ret = sb_to_string(&sb);
            sb_free(&sb);
            return ret;
            break;
        }
        case 1: {
            Type_Pointer* t = &type_._1;
            Type* inner = t->inner;
            string c_type = get_c_type(inner[0], safe);
            String_Builder sb = {0};
            sb_push_str(&sb, attributes_to_string(t->attributes));
            sb_push_str(&sb, c_type);
            if (safe)
            {
                sb_push_str(&sb, s380);
            }
            else
            {
                sb_push_str(&sb, s381);
            }
            string ret = sb_to_string(&sb);
            sb_free(&sb);
            return ret;
            break;
        }
        case 2: {
            Type_Proc* t = &type_._2;
            String_Builder sb = {0};
            sb_push_str(&sb, attributes_to_string(t->attributes));
            if ((t->return_type == 0))
            {
                sb_push_str(&sb, s382);
            }
            else
            {
                string c_type = get_c_type(t->return_type[0], safe);
                sb_push_str(&sb, c_type);
            }
            string ret = sb_to_string(&sb);
            sb_free(&sb);
            return ret;
            break;
        }
        case 3: {
            Type_Array* t = &type_._3;
            string array_type = get_c_type(t->array_type[0], safe);
            String_Builder sb = {0};
            sb_push_str(&sb, attributes_to_string(t->attributes));
            sb_push_str(&sb, array_type);
            string ret = sb_to_string(&sb);
            sb_free(&sb);
            return ret;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &type_._4;
            string array_type = get_c_type(t->array_type[0], safe);
            String_Builder sb = {0};
            sb_push_str(&sb, attributes_to_string(t->attributes));
            sb_push_str(&sb, array_type);
            if (safe)
            {
                sb_push_str(&sb, s383);
            }
            else
            {
                sb_push(&sb, 42);
            }
            string ret = sb_to_string(&sb);
            sb_free(&sb);
            return ret;
            break;
        }
        case 5: {
            Type_Choice* t = &type_._5;
            todo(s384, s385, 2376);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_._6;
            todo(s386, s387, 2379);
            break;
        }
        case 7: {
            Type_Custom* t = &type_._7;
            Token* name = t->name;
            String_Builder sb = {0};
            sb_push_str(&sb, attributes_to_string(t->attributes));
            sb_push_str(&sb, name->tok);
            string ret = sb_to_string(&sb);
            sb_free(&sb);
            return ret;
            break;
        }
        case 8: {
            Type_Unknown* t = &type_._8;
            assert(t->resolved, s388, s389, 2391);
            return get_c_type(t->type_[0], safe);
            break;
        }
        }
    }
Ast ast_start(Token* tokens)
    {
        Ast ast = {0};
        (ast.tokens = tokens);
        (ast.strings_index = 0);
        (ast.index = 0);
        (ast.scopes = array_new(Scope));
        (ast.types = array_new(Type));
        (ast.procs = array_new(Proc_Header_Node));
        (ast.strings = array_new(String_Literal));
        (ast.generic_requests = array_new(Generic_Type_Request));
        (ast.parsing_generic_scope = false);
        (ast.root_block = create_block(&ast, true, (0 - 1), 0));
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
        sb_push_str(&sb, s390);
        for(int i = 0;
(i < path.length);(i = (i + 1)))
        {
            unsigned char c = path.ptr[i];
            if (is_ident_char(c))
            {
                sb_push(&sb, c);
            }
            else
            {
                sb_push(&sb, 95);
            }
        }
        sb_push_str(&sb, s391);
        string ret = sb_to_string(&sb);
        sb_free(&sb);
        return ret;
    }
string path_dirname(string path)
    {
        int last = (0 - 1);
        for(int i = 0;
(i < path.length);(i = (i + 1)))
        {
            if ((path.ptr[i] == 47))
            {
                (last = i);
            }
        }
        if ((last < 0))
        {
            return s392;
        }
        if ((last == 0))
        {
            return s393;
        }
        string ret = (string){last,path.ptr};
        return ret;
    }
string path_basename(string path)
    {
        int start = 0;
        for(int i = 0;
(i < path.length);(i = (i + 1)))
        {
            if ((path.ptr[i] == 47))
            {
                (start = (i + 1));
            }
        }
        string ret = (string){(path.length - start),(path.ptr + start)};
        return ret;
    }
string path_stem(string path)
    {
        string base = path_basename(path);
        int dot = (0 - 1);
        for(int i = 0;
(i < base.length);(i = (i + 1)))
        {
            if ((base.ptr[i] == 46))
            {
                (dot = i);
            }
        }
        if ((dot > 0))
        {
            string ret = (string){dot,base.ptr};
            return ret;
        }
        return base;
    }
string join_paths(string dir, string name)
    {
        if (((name.length > 0) && (name.ptr[0] == 47)))
        {
            return name;
        }
        if ((dir.length == 0))
        {
            return name;
        }
        String_Builder sb = {0};
        sb_push_str(&sb, dir);
        if ((dir.ptr[(dir.length - 1)] != 47))
        {
            sb_push(&sb, 47);
        }
        sb_push_str(&sb, name);
        string ret = sb_to_string(&sb);
        sb_free(&sb);
        return ret;
    }
string normalize_module_path(string path)
    {
        bool is_abs = false;
        if (((path.length > 0) && (path.ptr[0] == 47)))
        {
            (is_abs = true);
        }
        string* parts = array_new(string);
        int i = 0;
        while((i < path.length))
        {
            while(((i < path.length) && (path.ptr[i] == 47)))
            {
                (i = (i + 1));
            }
            int start = i;
            while(((i < path.length) && (path.ptr[i] != 47)))
            {
                (i = (i + 1));
            }
            if ((i > start))
            {
                string comp = (string){(i - start),(path.ptr + start)};
                if (strcmp(comp, s394))
                {
                }
                else
if (strcmp(comp, s395))
                {
                    int sz = array_size(parts);
                    if ((sz > 0))
                    {
                        array_resize(parts, (sz - 1));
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
            sb_push(&sb, 47);
        }
        for(int j = 0;
(j < array_size(parts));(j = (j + 1)))
        {
            if ((j > 0))
            {
                sb_push(&sb, 47);
            }
            string part = parts[j];
            sb_push_str(&sb, part);
        }
        string ret = sb_to_string(&sb);
        array_free(parts);
        sb_free(&sb);
        return ret;
    }
bool file_exists(string path)
    {
        int fd = open(path.ptr, O_RDONLY, 0);
        if ((fd < 0))
        {
            return false;
        }
        close(fd);
        return true;
    }
string resolve_bare_module_path(string name, string* search_dirs)
    {
        string file_name = concat_name(name, s396);
        for(int i = 0;
(i < array_size(search_dirs));(i = (i + 1)))
        {
            string dir = search_dirs[i];
            string cand = join_paths(dir, file_name);
            if (file_exists(cand))
            {
                return normalize_module_path(cand);
            }
        }
        string roots[5] = {s397,s398,s399,s400,s401};
        for(int i = 0;
(i < 5);(i = (i + 1)))
        {
            string root_dir = roots[i];
            string cand = join_paths(root_dir, file_name);
            if (file_exists(cand))
            {
                return normalize_module_path(cand);
            }
        }
        return s402;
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
            Token tok = tokens[i];
            if (((brace_depth == 0) && ((paren_depth == 0) && ((square_depth == 0) && (tok.tt == TK_IMPORT)))))
            {
                Token* tok_ptr = &tokens[i];
                (i = (i + 1));
                if ((i >= len))
                {
                    compile_error(tok_ptr, s403, s404, 253);
                }
                Import_Decl decl = (Import_Decl){tok_ptr,s405,false,false,array_new(string),s406,(0 - 1)};
                Token current = tokens[i];
                if ((current.tt == TK_DOUBLE_QUOTE))
                {
                    (decl.raw_name = current.tok);
                    (decl.is_path = true);
                    (decl.namespace = path_stem(current.tok));
                    (i = (i + 1));
                }
                else
if ((current.tt == TK_WORD))
                {
                    (decl.raw_name = current.tok);
                    (decl.is_path = false);
                    (decl.namespace = current.tok);
                    (i = (i + 1));
                }
                else
                {
                    compile_error(tok_ptr, s407, s408, 268);
                }
                bool alias_used = false;
                if ((i < len))
                {
                    Token maybe_as = tokens[i];
                    if (((maybe_as.tt == TK_WORD) && strcmp(maybe_as.tok, s409)))
                    {
                        (alias_used = true);
                        (i = (i + 1));
                        if ((i >= len))
                        {
                            compile_error(tok_ptr, s410, s411, 277);
                        }
                        Token alias_tok = tokens[i];
                        if ((alias_tok.tt != TK_WORD))
                        {
                            compile_error(tok_ptr, s412, s413, 281);
                        }
                        (decl.namespace = alias_tok.tok);
                        (i = (i + 1));
                    }
                }
                if ((i >= len))
                {
                    compile_error(tok_ptr, s414, s415, 288);
                }
                (current = tokens[i]);
                if ((current.tt == TK_COLON))
                {
                    if (alias_used)
                    {
                        compile_error(tok_ptr, s416, s417, 293);
                    }
                    (decl.has_selection = true);
                    (decl.namespace = s418);
                    (i = (i + 1));
                    while(true)
                    {
                        if ((i >= len))
                        {
                            compile_error(tok_ptr, s419, s420, 300);
                        }
                        Token sel_tok = tokens[i];
                        if ((sel_tok.tt != TK_WORD))
                        {
                            compile_error(tok_ptr, s421, s422, 304);
                        }
                        array_append((decl.selected), (sel_tok.tok));
                        (i = (i + 1));
                        if ((i >= len))
                        {
                            compile_error(tok_ptr, s423, s424, 309);
                        }
                        Token next_tok = tokens[i];
                        if ((next_tok.tt == TK_COMMA))
                        {
                            (i = (i + 1));
                        }
                        else
if ((next_tok.tt == TK_SEMICOLON))
                        {
                            (i = (i + 1));
                            break;
                        }
                        else
                        {
                            compile_error(tok_ptr, s425, s426, 318);
                        }
                    }
                }
                else
if ((current.tt == TK_SEMICOLON))
                {
                    (i = (i + 1));
                }
                else
                {
                    compile_error(tok_ptr, s427, s428, 324);
                }
                array_append((imports), (decl));
            }
            else
            {
                if ((tok.tt == TK_OPEN_CURLY))
                {
                    (brace_depth = (brace_depth + 1));
                }
                else
if ((tok.tt == TK_CLOSE_CURLY))
                {
                    (brace_depth = (brace_depth - 1));
                }
                else
if ((tok.tt == TK_OPEN_PAREN))
                {
                    (paren_depth = (paren_depth + 1));
                }
                else
if ((tok.tt == TK_CLOSE_PAREN))
                {
                    (paren_depth = (paren_depth - 1));
                }
                else
if ((tok.tt == TK_OPEN_SQUARE))
                {
                    (square_depth = (square_depth + 1));
                }
                else
if ((tok.tt == TK_CLOSE_SQUARE))
                {
                    (square_depth = (square_depth - 1));
                }
                array_append((out_tokens), (tok));
                (i = (i + 1));
            }
        }
        Stripped_Imports ret = (Stripped_Imports){out_tokens,imports};
        return ret;
    }
int find_module_by_path(Module_State* state, string path)
    {
        for(int i = 0;
(i < array_size(state->modules));(i = (i + 1)))
        {
            string mod_path = state->modules[i].path;
            if (strcmp(mod_path, path))
            {
                return i;
            }
        }
        return (0 - 1);
    }
int load_module(Module_State* state, string path_in, Token* import_tok, bool is_core)
    {
        string path = normalize_module_path(path_in);
        int existing = find_module_by_path(state, path);
        if ((existing >= 0))
        {
            int status = state->modules[existing].status;
            if ((status == 0))
            {
                compile_error(import_tok, s429, s430, 365);
            }
            return existing;
        }
        if (!file_exists(path))
        {
            compile_error(import_tok, s431, s432, 370);
        }
        string src = read_file_to_string(path);
        register_source(path, src);
        Token* tokens = tokenize(&src, path);
        Stripped_Imports stripped = strip_imports(tokens, path);
        string prefix = module_prefix_from_path(path);
        if (is_core)
        {
            (prefix = s433);
        }
        Module_Record rec = (Module_Record){path,prefix,is_core,0,stripped.tokens,stripped.imports,array_new(string),array_new(string),array_new(string)};
        int idx = array_size(state->modules);
        array_append((state->modules), (rec));
        int imp_count = array_size(state->modules[idx].imports);
        for(int i = 0;
(i < imp_count);(i = (i + 1)))
        {
            Token* imp_tok = state->modules[idx].imports[i].import_tok;
            string raw_name = state->modules[idx].imports[i].raw_name;
            bool is_path = state->modules[idx].imports[i].is_path;
            string target_path = s434;
            if (is_path)
            {
                string dir = path_dirname(path);
                string joined = join_paths(dir, raw_name);
                (target_path = normalize_module_path(joined));
            }
            else
            {
                (target_path = resolve_bare_module_path(raw_name, state->search_dirs));
                if ((target_path.length == 0))
                {
                    compile_error(imp_tok, s435, s436, 400);
                }
            }
            bool target_is_core = false;
            if ((!is_path && strcmp(raw_name, s437)))
            {
                (target_is_core = true);
            }
            int target_idx = load_module(state, target_path, imp_tok, target_is_core);
            (state->modules[idx].imports[i].target_module = target_idx);
        }
        (state->modules[idx].status = 1);
        return idx;
    }
void topo_visit(Module_State* state, int idx)
    {
        if ((state->visited[idx] != 0))
        {
            return;        }
        (state->visited[idx] = 1);
        int count = array_size(state->modules[idx].imports);
        for(int i = 0;
(i < count);(i = (i + 1)))
        {
            int target = state->modules[idx].imports[i].target_module;
            if ((target >= 0))
            {
                topo_visit(state, target);
            }
        }
        array_append((state->order), (idx));
    }
bool list_contains(string* items, string name)
    {
        for(int i = 0;
(i < array_size(items));(i = (i + 1)))
        {
            string item = items[i];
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
        sb_push_str(&sb, prefix);
        sb_push_str(&sb, name);
        string ret = sb_to_string(&sb);
        sb_free(&sb);
        return ret;
    }
string mapping_find(Name_Mapping* mappings, string name)
    {
        for(int i = 0;
(i < array_size(mappings));(i = (i + 1)))
        {
            Name_Mapping m = mappings[i];
            if (strcmp(m.old_name, name))
            {
                return m.new_name;
            }
        }
        return s438;
    }
void collect_exports(Module_State* state, int idx, Ast* ast)
    {
        string* val_exports = array_new(string);
        string* ext_exports = array_new(string);
        Block_Node* rb = &ast->root_block;
        for(int i = 0;
(i < array_size(rb->statements));(i = (i + 1)))
        {
            Statement* stmt = &rb->statements[i];
            switch(stmt->_tag) {
            case 1: {
                Decl_Node* st = &stmt->_1;
                Decl_Node* d_choice = st;
                switch(d_choice->_tag) {
                case 0: {
                    Variable_Decl_Node* d = &d_choice->_0;
                    Token* sym = d->symbol;
                    string sym_name = sym->tok;
                    array_append((val_exports), (sym_name));
                    Type* vt = &d->var_type;
                    switch(vt->_tag) {
                    case 2: {
                        Type_Proc* td = &vt->_2;
                        Attribute* attrs = td->attributes;
                        bool is_ext = false;
                        for(int ai = 0;
(ai < array_size(attrs));(ai = (ai + 1)))
                        {
                            Attribute attr = attrs[ai];
                            if ((attr.kind == ATTRIBUTE_EXTERN))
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
                        Type_Builtin* td = &vt->_0;
                        break;
                    }
                    case 1: {
                        Type_Pointer* td = &vt->_1;
                        break;
                    }
                    case 3: {
                        Type_Array* td = &vt->_3;
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* td = &vt->_4;
                        break;
                    }
                    case 5: {
                        Type_Choice* td = &vt->_5;
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* td = &vt->_6;
                        break;
                    }
                    case 7: {
                        Type_Custom* td = &vt->_7;
                        break;
                    }
                    case 8: {
                        Type_Unknown* td = &vt->_8;
                        break;
                    }
                    }
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = &stmt->_0;
                break;
            }
            case 2: {
                Return_Node* st = &stmt->_2;
                break;
            }
            case 3: {
                Continue_Node* st = &stmt->_3;
                break;
            }
            case 4: {
                Break_Node* st = &stmt->_4;
                break;
            }
            case 5: {
                Reserve_Statement* st = &stmt->_5;
                break;
            }
            }
        }
        string* type_exports = array_new(string);
        for(int i = 0;
(i < array_size(ast->types));(i = (i + 1)))
        {
            Type* tp = &ast->types[i];
            switch(tp->_tag) {
            case 6: {
                Type_Custom_Decl* t = &tp->_6;
                Token* name_tok = t->name;
                array_append((type_exports), (name_tok->tok));
                break;
            }
            case 5: {
                Type_Choice* t = &tp->_5;
                Token* name_tok = t->name;
                array_append((type_exports), (name_tok->tok));
                break;
            }
            case 0: {
                Type_Builtin* t = &tp->_0;
                break;
            }
            case 1: {
                Type_Pointer* t = &tp->_1;
                break;
            }
            case 2: {
                Type_Proc* t = &tp->_2;
                break;
            }
            case 3: {
                Type_Array* t = &tp->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &tp->_4;
                break;
            }
            case 7: {
                Type_Custom* t = &tp->_7;
                break;
            }
            case 8: {
                Type_Unknown* t = &tp->_8;
                break;
            }
            }
        }
        (state->modules[idx].value_exports = val_exports);
        (state->modules[idx].type_exports = type_exports);
        (state->modules[idx].extern_values = ext_exports);
    }
Token* rewrite_qualified_tokens(Module_State* state, int idx)
    {
        Token* tokens = state->modules[idx].tokens;
        Token* out = array_new(Token);
        int i = 0;
        int len = array_size(tokens);
        while((i < len))
        {
            Token tok = tokens[i];
            bool replaced = false;
            if (((tok.tt == TK_WORD) && ((i + 2) < len)))
            {
                Token dot_tok = tokens[(i + 1)];
                Token member_tok = tokens[(i + 2)];
                if (((dot_tok.tt == TK_DOT) && (member_tok.tt == TK_WORD)))
                {
                    int target_mod_i = (0 - 1);
                    Import_Decl* imports = state->modules[idx].imports;
                    for(int j = 0;
(j < array_size(imports));(j = (j + 1)))
                    {
                        Import_Decl imp = imports[j];
                        if (!imp.has_selection)
                        {
                            string ns = imp.namespace;
                            if (strcmp(ns, tok.tok))
                            {
                                (target_mod_i = imp.target_module);
                            }
                        }
                    }
                    if ((target_mod_i >= 0))
                    {
                        string target_prefix = state->modules[target_mod_i].prefix;
                        string member_name = member_tok.tok;
                        bool in_val = list_contains(state->modules[target_mod_i].value_exports, member_name);
                        bool in_type = list_contains(state->modules[target_mod_i].type_exports, member_name);
                        if ((!in_val && !in_type))
                        {
                            Token* use_tok = &tokens[i];
                            compile_error(use_tok, s439, s440, 562);
                        }
                        string new_name = member_name;
                        if (!list_contains(state->modules[target_mod_i].extern_values, member_name))
                        {
                            (new_name = concat_name(target_prefix, member_name));
                        }
                        Token new_tok = (Token){tok.x,tok.y,new_name,TK_WORD,tok.filename};
                        array_append((out), (new_tok));
                        (i = (i + 3));
                        (replaced = true);
                    }
                }
            }
            if (!replaced)
            {
                array_append((out), (tok));
                (i = (i + 1));
            }
        }
        return out;
    }
void validate_imports(Module_State* state, int idx)
    {
        Import_Decl* imports = state->modules[idx].imports;
        for(int i = 0;
(i < array_size(imports));(i = (i + 1)))
        {
            Import_Decl imp = imports[i];
            if (imp.has_selection)
            {
                int target = imp.target_module;
                string* val_exports = state->modules[target].value_exports;
                string* type_exports = state->modules[target].type_exports;
                for(int j = 0;
(j < array_size(imp.selected));(j = (j + 1)))
                {
                    string sel_name = imp.selected[j];
                    bool in_val = list_contains(val_exports, sel_name);
                    bool in_type = list_contains(type_exports, sel_name);
                    if ((!in_val && !in_type))
                    {
                        compile_error(imp.import_tok, s441, s442, 596);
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
            Scope scope = scopes[cur];
            Variable_Decl_Node* map = scope.map;
            for(int i = 0;
(i < array_size(map));(i = (i + 1)))
            {
                Variable_Decl_Node* vd = &map[i];
                Token* sym = vd->symbol;
                if (strcmp(sym->tok, name))
                {
                    return cur;
                }
            }
            if ((cur == 0))
            {
                return (0 - 1);
            }
            (cur = scope.parent_scope);
        }
        return (0 - 1);
    }
void rw_type_name_token(Rewrite_Context* ctx, Token* tok)
    {
        string name = tok->tok;
        if (strcmp(name, s443))
        {
            return;        }
        if (list_contains(ctx->own_types, name))
        {
            (tok->tok = concat_name(ctx->prefix, name));
            return;        }
        string mapped = mapping_find(ctx->selected_types, name);
        if ((mapped.length > 0))
        {
            (tok->tok = mapped);
            return;        }
        if (!ctx->is_core)
        {
            if (list_contains(ctx->core_types, name))
            {
                (tok->tok = concat_name(s444, name));
                return;            }
        }
    }
void rw_value_token(Rewrite_Context* ctx, Token* tok, unsigned int scope)
    {
        string name = tok->tok;
        int sid = rw_lookup_scope(ctx->ast->scopes, scope, name);
        if ((sid == 0))
        {
            if ((strcmp(name, s445) && ctx->is_root))
            {
                return;            }
            if (list_contains(ctx->extern_values, name))
            {
                return;            }
            if (list_contains(ctx->own_values, name))
            {
                (tok->tok = concat_name(ctx->prefix, name));
            }
            return;        }
        if ((sid > 0))
        {
            return;        }
        string mapped = mapping_find(ctx->selected_values, name);
        if ((mapped.length > 0))
        {
            (tok->tok = mapped);
            return;        }
        if (!ctx->is_core)
        {
            if ((strcmp(name, s446) || strcmp(name, s447)))
            {
                return;            }
            if (list_contains(ctx->core_values, name))
            {
                if (list_contains(ctx->core_extern_values, name))
                {
                    return;                }
                (tok->tok = concat_name(s448, name));
                return;            }
        }
    }
void rw_type(Rewrite_Context* ctx, Type* t)
    {
        if ((t == 0))
        {
            return;        }
        switch(t->_tag) {
        case 7: {
            Type_Custom* tt = &t->_7;
            rw_type_name_token(ctx, tt->name);
            break;
        }
        case 1: {
            Type_Pointer* tt = &t->_1;
            rw_type(ctx, tt->inner);
            break;
        }
        case 3: {
            Type_Array* tt = &t->_3;
            rw_type(ctx, tt->array_type);
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = &t->_4;
            rw_type(ctx, tt->array_type);
            break;
        }
        case 2: {
            Type_Proc* tt = &t->_2;
            Variable_Decl_Node* args = tt->args;
            for(int i = 0;
(i < array_size(args));(i = (i + 1)))
            {
                Variable_Decl_Node* arg = &args[i];
                Type* arg_type = &arg->var_type;
                rw_type(ctx, arg_type);
            }
            if ((tt->return_type != 0))
            {
                rw_type(ctx, tt->return_type);
            }
            break;
        }
        case 0: {
            Type_Builtin* tt = &t->_0;
            break;
        }
        case 5: {
            Type_Choice* tt = &t->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = &t->_6;
            break;
        }
        case 8: {
            Type_Unknown* tt = &t->_8;
            break;
        }
        }
    }
void rw_expr(Rewrite_Context* ctx, Expression* expr, unsigned int scope)
    {
        switch(expr->_tag) {
        case 0: {
            Binary_Node* e = &expr->_0;
            if ((e->op == OP_ACCESS))
            {
                rw_expr(ctx, e->lhs, scope);
            }
            else
            {
                rw_expr(ctx, e->lhs, scope);
                rw_expr(ctx, e->rhs, scope);
            }
            break;
        }
        case 1: {
            Number_Node* e = &expr->_1;
            break;
        }
        case 2: {
            Variable_Node* e = &expr->_2;
            rw_value_token(ctx, e->symbol, scope);
            break;
        }
        case 3: {
            Call_Node* e = &expr->_3;
            rw_value_token(ctx, e->name, scope);
            for(int i = 0;
(i < array_size(e->args));(i = (i + 1)))
            {
                Expression* arg = &e->args[i];
                rw_expr(ctx, arg, scope);
            }
            break;
        }
        case 4: {
            String_Literal* e = &expr->_4;
            break;
        }
        case 5: {
            Unary_Node* e = &expr->_5;
            rw_expr(ctx, e->base, scope);
            if ((e->expr != 0))
            {
                rw_expr(ctx, e->expr, scope);
            }
            if ((e->cast_to != 0))
            {
                rw_type(ctx, e->cast_to);
            }
            break;
        }
        case 6: {
            Struct_Init_Node* e = &expr->_6;
            rw_type_name_token(ctx, e->name);
            for(int i = 0;
(i < array_size(e->exprs));(i = (i + 1)))
            {
                Expression* arg = &e->exprs[i];
                rw_expr(ctx, arg, scope);
            }
            break;
        }
        case 7: {
            Array_Literal* e = &expr->_7;
            for(int i = 0;
(i < array_size(e->elements));(i = (i + 1)))
            {
                Expression* arg = &e->elements[i];
                rw_expr(ctx, arg, scope);
            }
            break;
        }
        }
    }
void rw_type_proc_args(Rewrite_Context* ctx, Type_Proc* pt)
    {
        Variable_Decl_Node* args = pt->args;
        for(int i = 0;
(i < array_size(args));(i = (i + 1)))
        {
            Variable_Decl_Node* arg = &args[i];
            Type* arg_type = &arg->var_type;
            rw_type(ctx, arg_type);
        }
        if ((pt->return_type != 0))
        {
            rw_type(ctx, pt->return_type);
        }
    }
void rw_if_node(Rewrite_Context* ctx, If_Node* node)
    {
        if ((node->condition != 0))
        {
            rw_expr(ctx, node->condition, node->block.scope);
        }
        rw_block(ctx, &node->block);
        if ((node->next != 0))
        {
            rw_if_node(ctx, node->next);
        }
    }
void rw_block(Rewrite_Context* ctx, Block_Node* block)
    {
        for(int i = 0;
(i < array_size(block->statements));(i = (i + 1)))
        {
            Statement* stmt = &block->statements[i];
            rw_statement(ctx, stmt, block->scope);
        }
        for(int i = 0;
(i < array_size(block->defers));(i = (i + 1)))
        {
            Expression* defer_expr = &block->defers[i];
            rw_expr(ctx, defer_expr, block->scope);
        }
    }
void rw_match_node(Rewrite_Context* ctx, Match_Node* node, unsigned int scope)
    {
        for(int i = 0;
(i < array_size(node->fields));(i = (i + 1)))
        {
            Field* field = &node->fields[i];
            Token* arm_tok = field->name;
            if ((arm_tok != 0))
            {
                rw_type_name_token(ctx, arm_tok);
            }
        }
        Variable_Decl_Node* subj = node->subject;
        if ((subj->rhs != 0))
        {
            rw_expr(ctx, subj->rhs, scope);
        }
        for(int i = 0;
(i < array_size(node->blocks));(i = (i + 1)))
        {
            Block_Node* blk = &node->blocks[i];
            rw_block(ctx, blk);
        }
    }
void rw_statement(Rewrite_Context* ctx, Statement* stmt, unsigned int scope)
    {
        switch(stmt->_tag) {
        case 0: {
            Expression_Statement* st = &stmt->_0;
            Expression_Statement* es = st;
            switch(es->_tag) {
            case 0: {
                Expression* inner = &es->_0;
                rw_expr(ctx, inner, scope);
                break;
            }
            case 1: {
                Expression_Statement_With_Block* inner = &es->_1;
                switch(inner->_tag) {
                case 0: {
                    If_Node* wb = &inner->_0;
                    rw_if_node(ctx, wb);
                    break;
                }
                case 1: {
                    For_Node* wb = &inner->_1;
                    if ((wb->init != 0))
                    {
                        rw_statement(ctx, wb->init, scope);
                    }
                    if (wb->is_classic_for)
                    {
                        if ((wb->condition != 0))
                        {
                            rw_expr(ctx, wb->condition, wb->block.scope);
                        }
                        if ((wb->post != 0))
                        {
                            rw_expr(ctx, wb->post, wb->block.scope);
                        }
                    }
                    else
                    {
                        if ((wb->condition != 0))
                        {
                            rw_expr(ctx, wb->condition, scope);
                        }
                    }
                    rw_block(ctx, &wb->block);
                    break;
                }
                case 2: {
                    Match_Node* wb = &inner->_2;
                    rw_match_node(ctx, wb, scope);
                    break;
                }
                }
                break;
            }
            }
            break;
        }
        case 1: {
            Decl_Node* st = &stmt->_1;
            Decl_Node* d_choice = st;
            switch(d_choice->_tag) {
            case 0: {
                Variable_Decl_Node* d = &d_choice->_0;
                Type* vt = &d->var_type;
                switch(vt->_tag) {
                case 2: {
                    Type_Proc* td = &vt->_2;
                    rw_type_proc_args(ctx, td);
                    if ((td->block != 0))
                    {
                        rw_block(ctx, td->block);
                    }
                    break;
                }
                case 0: {
                    Type_Builtin* td = &vt->_0;
                    if ((d->rhs != 0))
                    {
                        rw_expr(ctx, d->rhs, scope);
                    }
                    break;
                }
                case 1: {
                    Type_Pointer* td = &vt->_1;
                    rw_type(ctx, vt);
                    if ((d->rhs != 0))
                    {
                        rw_expr(ctx, d->rhs, scope);
                    }
                    break;
                }
                case 3: {
                    Type_Array* td = &vt->_3;
                    rw_type(ctx, vt);
                    if ((d->rhs != 0))
                    {
                        rw_expr(ctx, d->rhs, scope);
                    }
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* td = &vt->_4;
                    rw_type(ctx, vt);
                    if ((d->rhs != 0))
                    {
                        rw_expr(ctx, d->rhs, scope);
                    }
                    break;
                }
                case 5: {
                    Type_Choice* td = &vt->_5;
                    rw_type(ctx, vt);
                    if ((d->rhs != 0))
                    {
                        rw_expr(ctx, d->rhs, scope);
                    }
                    break;
                }
                case 6: {
                    Type_Custom_Decl* td = &vt->_6;
                    rw_type(ctx, vt);
                    if ((d->rhs != 0))
                    {
                        rw_expr(ctx, d->rhs, scope);
                    }
                    break;
                }
                case 7: {
                    Type_Custom* td = &vt->_7;
                    rw_type(ctx, vt);
                    if ((d->rhs != 0))
                    {
                        rw_expr(ctx, d->rhs, scope);
                    }
                    break;
                }
                case 8: {
                    Type_Unknown* td = &vt->_8;
                    if ((d->rhs != 0))
                    {
                        rw_expr(ctx, d->rhs, scope);
                    }
                    break;
                }
                }
                break;
            }
            }
            break;
        }
        case 2: {
            Return_Node* st = &stmt->_2;
            if ((st->expr != 0))
            {
                rw_expr(ctx, st->expr, scope);
            }
            break;
        }
        case 3: {
            Continue_Node* st = &stmt->_3;
            break;
        }
        case 4: {
            Break_Node* st = &stmt->_4;
            break;
        }
        case 5: {
            Reserve_Statement* st = &stmt->_5;
            break;
        }
        }
    }
void rw_finish_names(Rewrite_Context* ctx, Ast* ast)
    {
        Block_Node* rb = &ast->root_block;
        for(int i = 0;
(i < array_size(rb->statements));(i = (i + 1)))
        {
            Statement* stmt = &rb->statements[i];
            switch(stmt->_tag) {
            case 1: {
                Decl_Node* st = &stmt->_1;
                Decl_Node* d_choice = st;
                switch(d_choice->_tag) {
                case 0: {
                    Variable_Decl_Node* d = &d_choice->_0;
                    Token* sym = d->symbol;
                    string old_name = sym->tok;
                    bool skip_main = false;
                    if ((strcmp(old_name, s449) && ctx->is_root))
                    {
                        (skip_main = true);
                    }
                    if ((!skip_main && !list_contains(ctx->extern_values, old_name)))
                    {
                        (sym->tok = concat_name(ctx->prefix, old_name));
                    }
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = &stmt->_0;
                break;
            }
            case 2: {
                Return_Node* st = &stmt->_2;
                break;
            }
            case 3: {
                Continue_Node* st = &stmt->_3;
                break;
            }
            case 4: {
                Break_Node* st = &stmt->_4;
                break;
            }
            case 5: {
                Reserve_Statement* st = &stmt->_5;
                break;
            }
            }
        }
        for(int i = 0;
(i < array_size(ast->types));(i = (i + 1)))
        {
            Type* tp = &ast->types[i];
            switch(tp->_tag) {
            case 6: {
                Type_Custom_Decl* t = &tp->_6;
                Token* name_tok = t->name;
                string old_name = name_tok->tok;
                if ((ctx->is_core && strcmp(old_name, s450)))
                {
                }
                else
                {
                    (name_tok->tok = concat_name(ctx->prefix, old_name));
                }
                break;
            }
            case 5: {
                Type_Choice* t = &tp->_5;
                Token* name_tok = t->name;
                string old_name = name_tok->tok;
                (name_tok->tok = concat_name(ctx->prefix, old_name));
                break;
            }
            case 0: {
                Type_Builtin* t = &tp->_0;
                break;
            }
            case 1: {
                Type_Pointer* t = &tp->_1;
                break;
            }
            case 2: {
                Type_Proc* t = &tp->_2;
                break;
            }
            case 3: {
                Type_Array* t = &tp->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &tp->_4;
                break;
            }
            case 7: {
                Type_Custom* t = &tp->_7;
                break;
            }
            case 8: {
                Type_Unknown* t = &tp->_8;
                break;
            }
            }
        }
    }
void rewrite_module(Module_State* state, int idx, Ast* ast)
    {
        Rewrite_Context ctx = {0};
        (ctx.ast = ast);
        (ctx.prefix = state->modules[idx].prefix);
        (ctx.is_core = state->modules[idx].is_core);
        (ctx.is_root = (idx == state->root_index));
        (ctx.own_values = state->modules[idx].value_exports);
        (ctx.own_types = state->modules[idx].type_exports);
        (ctx.selected_values = array_new(Name_Mapping));
        (ctx.selected_types = array_new(Name_Mapping));
        int core_idx = state->core_index;
        (ctx.core_values = state->modules[core_idx].value_exports);
        (ctx.core_types = state->modules[core_idx].type_exports);
        (ctx.extern_values = state->modules[idx].extern_values);
        (ctx.core_extern_values = state->modules[core_idx].extern_values);
        Import_Decl* imports = state->modules[idx].imports;
        for(int i = 0;
(i < array_size(imports));(i = (i + 1)))
        {
            Import_Decl imp = imports[i];
            if (imp.has_selection)
            {
                int target = imp.target_module;
                string target_prefix = state->modules[target].prefix;
                for(int j = 0;
(j < array_size(imp.selected));(j = (j + 1)))
                {
                    string sel_name = imp.selected[j];
                    string new_name = concat_name(target_prefix, sel_name);
                    if (list_contains(state->modules[target].extern_values, sel_name))
                    {
                        (new_name = sel_name);
                    }
                    if (list_contains(state->modules[target].value_exports, sel_name))
                    {
                        Name_Mapping mapping = (Name_Mapping){sel_name,new_name};
                        array_append((ctx.selected_values), (mapping));
                    }
                    if (list_contains(state->modules[target].type_exports, sel_name))
                    {
                        Name_Mapping mapping = (Name_Mapping){sel_name,new_name};
                        array_append((ctx.selected_types), (mapping));
                    }
                }
            }
        }
        rw_block(&ctx, &ast->root_block);
        for(int i = 0;
(i < array_size(ast->types));(i = (i + 1)))
        {
            Type* tp = &ast->types[i];
            switch(tp->_tag) {
            case 6: {
                Type_Custom_Decl* t = &tp->_6;
                Field* fields = t->fields;
                for(int j = 0;
(j < array_size(fields));(j = (j + 1)))
                {
                    Field* f = &fields[j];
                    Type* ft = &f->type_name;
                    rw_type(&ctx, ft);
                }
                break;
            }
            case 5: {
                Type_Choice* t = &tp->_5;
                Field* fields = t->fields;
                for(int j = 0;
(j < array_size(fields));(j = (j + 1)))
                {
                    Field* f = &fields[j];
                    Type* ft = &f->type_name;
                    rw_type(&ctx, ft);
                }
                break;
            }
            case 0: {
                Type_Builtin* t = &tp->_0;
                break;
            }
            case 1: {
                Type_Pointer* t = &tp->_1;
                break;
            }
            case 2: {
                Type_Proc* t = &tp->_2;
                break;
            }
            case 3: {
                Type_Array* t = &tp->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &tp->_4;
                break;
            }
            case 7: {
                Type_Custom* t = &tp->_7;
                break;
            }
            case 8: {
                Type_Unknown* t = &tp->_8;
                break;
            }
            }
        }
        for(int i = 0;
(i < array_size(ast->generic_requests));(i = (i + 1)))
        {
            Generic_Type_Request* req = &ast->generic_requests[i];
            Token* base_tok = req->base_name;
            rw_type_name_token(&ctx, base_tok);
            Type* req_args = req->args;
            for(int j = 0;
(j < array_size(req_args));(j = (j + 1)))
            {
                Type* arg_t = &req_args[j];
                rw_type(&ctx, arg_t);
            }
        }
        rw_finish_names(&ctx, ast);
    }
bool tokens_have_include(Token* tokens)
    {
        for(int i = 0;
(i < array_size(tokens));(i = (i + 1)))
        {
            Token tok = tokens[i];
            if ((tok.tt == TK_INCLUDE))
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
        Token* probe_tokens = tokenize(&probe_src, filename);
        if (tokens_have_include(probe_tokens))
        {
            Token* expanded_legacy = expand_includes(probe_tokens, filename);
            return expanded_legacy;
        }
        Module_State state = {0};
        (state.modules = array_new(Module_Record));
        (state.order = array_new(int));
        (state.visited = array_new(int));
        (state.core_index = (0 - 1));
        (state.root_index = (0 - 1));
        (state.search_dirs = search_dirs);
        Token core_tok_tmp = create_token(0, 0, s451, s452);
        Token* core_tok = calloc(1, sizeof(Token));
        memcpy(core_tok, &core_tok_tmp, sizeof(Token));
        string core_path = resolve_bare_module_path(s453, search_dirs);
        if ((core_path.length == 0))
        {
            compile_error(core_tok, s454, s455, 1101);
        }
        int core_idx = load_module(&state, core_path, core_tok, true);
        (state.core_index = core_idx);
        string root_path = normalize_module_path(filename);
        int root_idx = core_idx;
        if (!strcmp(root_path, state.modules[core_idx].path))
        {
            (root_idx = load_module(&state, root_path, core_tok, false));
        }
        (state.root_index = root_idx);
        int mod_count = array_size(state.modules);
        for(int i = 0;
(i < mod_count);(i = (i + 1)))
        {
            array_append((state.visited), (0));
        }
        topo_visit(&state, core_idx);
        if ((root_idx != core_idx))
        {
            topo_visit(&state, root_idx);
        }
        Ast* module_asts = array_new(Ast);
        int* module_ast_pos = array_new(int);
        for(int i = 0;
(i < mod_count);(i = (i + 1)))
        {
            array_append((module_ast_pos), ((0 - 1)));
        }
        for(int oi = 0;
(oi < array_size(state.order));(oi = (oi + 1)))
        {
            int idx = state.order[oi];
            Token* processed = rewrite_qualified_tokens(&state, idx);
            (state.modules[idx].tokens = processed);
            Ast ast_m = ast_start(processed);
            collect_exports(&state, idx, &ast_m);
            int pos = array_size(module_asts);
            array_append((module_asts), (ast_m));
            (module_ast_pos[idx] = pos);
        }
        for(int idx = 0;
(idx < mod_count);(idx = (idx + 1)))
        {
            validate_imports(&state, idx);
            int pos = module_ast_pos[idx];
            Ast ast_for_rewrite = module_asts[pos];
            rewrite_module(&state, idx, &ast_for_rewrite);
        }
        Token* result = array_new(Token);
        for(int oi = 0;
(oi < array_size(state.order));(oi = (oi + 1)))
        {
            int idx = state.order[oi];
            int pos = module_ast_pos[idx];
            Token* toks = module_asts[pos].tokens;
            for(int j = 0;
(j < array_size(toks));(j = (j + 1)))
            {
                array_append((result), (toks[j]));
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
        unsigned int index = (array_size(call_stack) - 1);
        array_resize(call_stack, index);
        Token* ret = call_stack[index];
        return ret;
    }
void unknown_type_name_error(Token* name)
    {
        String_Builder sb = {0};
        string name_str = name->tok;
        sb_push_str(&sb, s456);
        sb_push_str(&sb, name_str);
        sb_push_str(&sb, s457);
        string msg = sb_to_string(&sb);
        compile_error(name, msg, s458, 40);
    }
Type* create_type_builtin(unsigned char kind)
    {
        Type* ret = calloc(1, sizeof(Type));
        Type_Builtin t = (Type_Builtin){0,array_new(Attribute)};
        (t.kind = kind);
        (ret->_0 = t);
        return ret;
    }
Type* create_type_pointer(Type* inner)
    {
        Type* ret = calloc(1, sizeof(Type));
        Type_Pointer t = (Type_Pointer){inner,array_new(Attribute)};
        (ret->_1 = t);
        (ret->_tag = 1);
        return ret;
    }
Type* get_builtin_proc_type(string name)
    {
        if (strcmp(name, s459))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s460))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s461))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s462))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s463))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s464))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s465))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s466))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s467))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s468))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s469))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s470))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
        {
            return 0;
        }
    }
Variable_Decl_Node* lookup_name(Scope* scopes, unsigned int current_scope, string name)
    {
        Scope scope = scopes[current_scope];
        for(int i = 0;
(i < array_size(scope.map));(i = (i + 1)))
        {
            Variable_Decl_Node* var_decl = &scope.map[i];
            Type var_type = var_decl->var_type;
            Token* name_tmp = var_decl->symbol;
            string name_t = name_tmp->tok;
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
            return lookup_name(scopes, scope.parent_scope, name);
        }
    }
Type* get_type_definition_from_name(State* s, unsigned int current_scope, Token* var_name)
    {
        Ast* ast = s->ast;
        Scope* scopes = ast->scopes;
        Variable_Decl_Node* var_decl = lookup_name(scopes, current_scope, var_name->tok);
        if ((var_decl == 0))
        {
            return 0;
        }
        Type var_type = var_decl->var_type;
        switch(var_type._tag) {
        case 0: {
            Type_Builtin* v = &var_type._0;
            break;
        }
        case 1: {
            Type_Pointer* v = &var_type._1;
            break;
        }
        case 2: {
            Type_Proc* v = &var_type._2;
            break;
        }
        case 3: {
            Type_Array* v = &var_type._3;
            break;
        }
        case 4: {
            Type_Dynamic_Array* v = &var_type._4;
            break;
        }
        case 5: {
            Type_Choice* v = &var_type._5;
            break;
        }
        case 6: {
            Type_Custom_Decl* v = &var_type._6;
            return lookup_type(s, v->name);
            break;
        }
        case 7: {
            Type_Custom* v = &var_type._7;
            return lookup_type(s, v->name);
            break;
        }
        case 8: {
            Type_Unknown* v = &var_type._8;
            break;
        }
        }
        todo(s471, s472, 157);
    }
Type* lookup_type(State* s, Token* name)
    {
        Ast* ast = s->ast;
        Type* types = ast->types;
        string name_str = name->tok;
        for(int i = 0;
(i < array_size(ast->types));(i = (i + 1)))
        {
            Type* type_ = &types[i];
            switch(type_->_tag) {
            case 0: {
                Type_Builtin* t = &type_->_0;
                break;
            }
            case 1: {
                Type_Pointer* t = &type_->_1;
                break;
            }
            case 2: {
                Type_Proc* t = &type_->_2;
                break;
            }
            case 3: {
                Type_Array* t = &type_->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &type_->_4;
                break;
            }
            case 5: {
                Type_Choice* t = &type_->_5;
                Token* type_name = t->name;
                string type_name_str = type_name->tok;
                if (strcmp(type_name_str, name_str))
                {
                    return type_;
                }
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &type_->_6;
                Token* type_name = t->name;
                string type_name_str = type_name->tok;
                if (strcmp(type_name_str, name_str))
                {
                    return type_;
                }
                break;
            }
            case 7: {
                Type_Custom* t = &type_->_7;
                break;
            }
            case 8: {
                Type_Unknown* t = &type_->_8;
                break;
            }
            }
        }
        return 0;
    }
bool match_tags(Struct_Init_Node* init, Type_Choice* choice_type, Type* expr_type)
    {
        switch(expr_type->_tag) {
        case 0: {
            Type_Builtin* et = &expr_type->_0;
            todo(s473, s474, 196);
            break;
        }
        case 1: {
            Type_Pointer* et = &expr_type->_1;
            todo(s475, s476, 197);
            break;
        }
        case 2: {
            Type_Proc* et = &expr_type->_2;
            todo(s477, s478, 198);
            break;
        }
        case 3: {
            Type_Array* et = &expr_type->_3;
            todo(s479, s480, 199);
            break;
        }
        case 4: {
            Type_Dynamic_Array* et = &expr_type->_4;
            todo(s481, s482, 200);
            break;
        }
        case 5: {
            Type_Choice* et = &expr_type->_5;
            todo(s483, s484, 201);
            break;
        }
        case 6: {
            Type_Custom_Decl* et = &expr_type->_6;
            todo(s485, s486, 202);
            break;
        }
        case 7: {
            Type_Custom* et = &expr_type->_7;
            Token* expr_type_name = et->name;
            string expr_type_name_str = expr_type_name->tok;
            for(int j = 0;
(j < array_size(choice_type->fields));(j = (j + 1)))
            {
                Field* field = &choice_type->fields[j];
                Token* field_token = field->name;
                string field_name = field_token->tok;
                if (strcmp(field_name, expr_type_name_str))
                {
                    (init->tag = field->tag);
                    return true;
                }
            }
            break;
        }
        case 8: {
            Type_Unknown* et = &expr_type->_8;
            assert(et->resolved, s487, s488, 217);
            Type* inner = et->type_;
            return match_tags(init, choice_type, inner);
            break;
        }
        }
        return false;
    }
void determine_choice_tags(State* s, Struct_Init_Node* init, Type_Choice* choice_type)
    {
        Ast* ast = s->ast;
        Type* types = ast->types;
        int tag = 0;
        assert(init->is_choice, s489, s490, 229);
        assert((array_size(init->exprs) == 1), s491, s492, 230);
        Expression expr = init->exprs[0];
        Type* expr_type = match_expression(s, &expr);
        bool success = match_tags(init, choice_type, expr_type);
        if (!success)
        {
            panic(s493, s494, 236);
        }
    }
Type* get_proc_return_type(Variable_Decl_Node* p)
    {
        Variable_Decl_Node* proc_var = p;
        Type proc_var_type = proc_var->var_type;
        switch(proc_var_type._tag) {
        case 0: {
            Type_Builtin* p_ = &proc_var_type._0;
            panic(s495, s496, 249);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s497, s498, 250);
            break;
        }
        case 2: {
            Type_Proc* p_ = &proc_var_type._2;
            Type* ret_type = p_->return_type;
            return ret_type;
            break;
        }
        case 3: {
            Type_Array* p_ = &proc_var_type._3;
            panic(s499, s500, 255);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s501, s502, 256);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s503, s504, 257);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s505, s506, 258);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s507, s508, 259);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s509, s510, 261);
            break;
        }
        }
    }
Expression* get_proc_default_values(Variable_Decl_Node* p)
    {
        Variable_Decl_Node* proc_var = p;
        Type proc_var_type = proc_var->var_type;
        switch(proc_var_type._tag) {
        case 0: {
            Type_Builtin* p_ = &proc_var_type._0;
            panic(s511, s512, 275);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s513, s514, 276);
            break;
        }
        case 2: {
            Type_Proc* p_ = &proc_var_type._2;
            Expression* ret_type = p_->default_vals;
            return ret_type;
            break;
        }
        case 3: {
            Type_Array* p_ = &proc_var_type._3;
            panic(s515, s516, 281);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s517, s518, 282);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s519, s520, 283);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s521, s522, 284);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s523, s524, 285);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s525, s526, 287);
            break;
        }
        }
    }
Variable_Decl_Node* get_proc_args(Variable_Decl_Node* p)
    {
        Variable_Decl_Node* proc_var = p;
        Type proc_var_type = proc_var->var_type;
        switch(proc_var_type._tag) {
        case 0: {
            Type_Builtin* p_ = &proc_var_type._0;
            panic(s527, s528, 301);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s529, s530, 302);
            break;
        }
        case 2: {
            Type_Proc* p_ = &proc_var_type._2;
            Variable_Decl_Node* ret_type = p_->args;
            return ret_type;
            break;
        }
        case 3: {
            Type_Array* p_ = &proc_var_type._3;
            panic(s531, s532, 307);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s533, s534, 308);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s535, s536, 309);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s537, s538, 310);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s539, s540, 311);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s541, s542, 313);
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
        switch(t1->_tag) {
        case 0: {
            Type_Builtin* t1_ = &t1->_0;
            (kind1 = 1);
            (builtin_kind1 = t1_->kind);
            break;
        }
        case 1: {
            Type_Pointer* t1_ = &t1->_1;
            (kind1 = 2);
            (inner1 = t1_->inner);
            break;
        }
        case 2: {
            Type_Proc* t1_ = &t1->_2;
            (kind1 = 3);
            (return_type1 = t1_->return_type);
            break;
        }
        case 3: {
            Type_Array* t1_ = &t1->_3;
            (kind1 = 4);
            (array_type1 = t1_->array_type);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t1_ = &t1->_4;
            (kind1 = 5);
            (array_type1 = t1_->array_type);
            break;
        }
        case 5: {
            Type_Choice* t1_ = &t1->_5;
            (kind1 = 6);
            break;
        }
        case 6: {
            Type_Custom_Decl* t1_ = &t1->_6;
            (kind1 = 7);
            (name1 = t1_->name);
            break;
        }
        case 7: {
            Type_Custom* t1_ = &t1->_7;
            (kind1 = 8);
            (name1 = t1_->name);
            break;
        }
        case 8: {
            Type_Unknown* t1_ = &t1->_8;
            (kind1 = 9);
            break;
        }
        }
        unsigned char kind2 = 69;
        unsigned char builtin_kind2 = 0;
        Type* inner2 = 0;
        Type* return_type2 = 0;
        Type* array_type2 = 0;
        Token* name2 = 0;
        switch(t2->_tag) {
        case 0: {
            Type_Builtin* t2_ = &t2->_0;
            (kind2 = 1);
            (builtin_kind2 = t2_->kind);
            break;
        }
        case 1: {
            Type_Pointer* t2_ = &t2->_1;
            (kind2 = 2);
            (inner2 = t2_->inner);
            break;
        }
        case 2: {
            Type_Proc* t2_ = &t2->_2;
            (kind2 = 3);
            (return_type2 = t2_->return_type);
            break;
        }
        case 3: {
            Type_Array* t2_ = &t2->_3;
            (kind2 = 4);
            (array_type2 = t2_->array_type);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t2_ = &t2->_4;
            (kind2 = 5);
            (array_type2 = t2_->array_type);
            break;
        }
        case 5: {
            Type_Choice* t2_ = &t2->_5;
            (kind2 = 6);
            break;
        }
        case 6: {
            Type_Custom_Decl* t2_ = &t2->_6;
            (kind2 = 7);
            (name2 = t2_->name);
            break;
        }
        case 7: {
            Type_Custom* t2_ = &t2->_7;
            (kind2 = 8);
            (name2 = t2_->name);
            break;
        }
        case 8: {
            Type_Unknown* t2_ = &t2->_8;
            (kind2 = 9);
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
            return strcmp(name1->tok, name2->tok);
        }
        else
if ((kind1 == 8))
        {
            return strcmp(name1->tok, name2->tok);
        }
        else
if ((kind1 == 9))
        {
            panic(s543, s544, 384);
        }
        assert(((kind1 != 69) || (kind2 != 69)), s545, s546, 387);
        return false;
    }
Type* construct_type_custom(Token* name)
    {
        Type_Custom ret_inner = (Type_Custom){name,0};
        Type* ret = calloc(1, sizeof(Type));
        Type ret_tmp = (Type){._tag = 7,._7=ret_inner};
        memcpy(ret, &ret_tmp, sizeof(Type));
        return ret;
    }
void* array_get(int type_size, void* arr, int index)
    {
        assert((arr != 0), s547, s548, 403);
        if (((index >= array_size(arr)) || (index < 0)))
        {
            panic(s549, s550, 405);
        }
        return (arr + (index * type_size));
    }
Type* deep_copy_type(Type* t)
    {
        Type* ret = calloc(1, sizeof(Type));
        memcpy(ret, t, sizeof(Type));
        switch(t->_tag) {
        case 0: {
            Type_Builtin* tt = &t->_0;
            break;
        }
        case 1: {
            Type_Pointer* tt = &t->_1;
            Type_Pointer p = ret->_1;
            (p.inner = deep_copy_type(tt->inner));
            (ret->_1 = p);
            break;
        }
        case 2: {
            Type_Proc* tt = &t->_2;
            Variable_Decl_Node* new_args = array_new(Variable_Decl_Node);
            for(int i = 0;
(i < array_size(tt->args));(i = (i + 1)))
            {
                Variable_Decl_Node tmp = deep_copy_var_decl(&tt->args[i]);
                array_append((new_args), (tmp));
            }
            Type_Proc p = ret->_2;
            (p.args = new_args);
            (p.default_vals = tt->default_vals);
            (p.attributes = tt->attributes);
            (p.generic_type_symbols = tt->generic_type_symbols);
            (p.name = tt->name);
            (p.new_name = 0);
            (p.is_generic = false);
            (p.is_variadic = tt->is_variadic);
            (p.variadic_param = tt->variadic_param);
            (p.variadic_choice_name = tt->variadic_choice_name);
            if ((tt->return_type != 0))
            {
                (p.return_type = deep_copy_type(tt->return_type));
            }
            else
            {
                (p.return_type = 0);
            }
            if ((tt->block != 0))
            {
                (p.block = deep_copy_block(tt->block));
            }
            else
            {
                (p.block = 0);
            }
            (ret->_2 = p);
            break;
        }
        case 3: {
            Type_Array* tt = &t->_3;
            Type_Array a = ret->_3;
            (a.array_type = deep_copy_type(tt->array_type));
            (ret->_3 = a);
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = &t->_4;
            Type_Dynamic_Array a = ret->_4;
            (a.array_type = deep_copy_type(tt->array_type));
            (ret->_4 = a);
            break;
        }
        case 5: {
            Type_Choice* tt = &t->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = &t->_6;
            break;
        }
        case 7: {
            Type_Custom* tt = &t->_7;
            break;
        }
        case 8: {
            Type_Unknown* tt = &t->_8;
            break;
        }
        }
        return ret;
    }
Variable_Decl_Node deep_copy_var_decl(Variable_Decl_Node* v)
    {
        Type* new_type = deep_copy_type(&v->var_type);
        Variable_Decl_Node ret = (Variable_Decl_Node){v->symbol,v->rhs,new_type[0],v->is_arg};
        return ret;
    }
Block_Node* deep_copy_block(Block_Node* b)
    {
        Block_Node* ret = calloc(1, sizeof(Block_Node));
        (ret->scope = b->scope);
        (ret->statements = array_new(Statement));
        for(int i = 0;
(i < array_size(b->statements));(i = (i + 1)))
        {
            array_append((ret->statements), (b->statements[i]));
        }
        (ret->defers = array_new(Expression));
        for(int i = 0;
(i < array_size(b->defers));(i = (i + 1)))
        {
            array_append((ret->defers), (b->defers[i]));
        }
        (ret->defer_positions = array_new(int));
        for(int i = 0;
(i < array_size(b->defer_positions));(i = (i + 1)))
        {
            array_append((ret->defer_positions), (b->defer_positions[i]));
        }
        return ret;
    }
string derive_generic_proc_name(State* s, string base_name, Variable_Decl_Node* args, Token** generic_type_symbols, Call_Node* call)
    {
        String_Builder sb = {0};
        sb_push_str(&sb, base_name);
        for(int i = 0;
(i < array_size(args));(i = (i + 1)))
        {
            Variable_Decl_Node* arg = &args[i];
            Type* arg_type = &arg->var_type;
            for(int j = 0;
(j < array_size(generic_type_symbols));(j = (j + 1)))
            {
                Token* type_symbol = generic_type_symbols[j];
                string type_symbol_str = type_symbol->tok;
                Concrete_Type* ct = find_underlying_type(arg_type);
                Token* at_name;
                string at_name_str;
                switch(ct->_tag) {
                case 0: {
                    Type_Builtin* t = &ct->_0;
                    todo(s551, s552, 524);
                    break;
                }
                case 1: {
                    Type_Custom* t = &ct->_1;
                    (at_name = t->name);
                    (at_name_str = at_name->tok);
                    break;
                }
                }
                if (strcmp(at_name_str, type_symbol_str))
                {
                    Expression* expr = array_get(sizeof(Expression), call->args, i);
                    Type* expr_type = match_expression(s, expr);
                    Type* sub = underlying_substitution_type(arg_type, expr_type);
                    string type_str = get_c_type(sub[0], true);
                    sb_push(&sb, 95);
                    sb_push_str(&sb, type_symbol_str);
                    sb_push(&sb, 95);
                    sb_push_str(&sb, type_str);
                }
            }
        }
        string ret = sb_to_string(&sb);
        sb_free(&sb);
        return ret;
    }
void substitute_generic_arg_types(State* s, Variable_Decl_Node* args, Token** generic_type_symbols, Call_Node* call)
    {
        for(int i = 0;
(i < array_size(args));(i = (i + 1)))
        {
            Variable_Decl_Node* arg = &args[i];
            Type* arg_type = &arg->var_type;
            for(int j = 0;
(j < array_size(generic_type_symbols));(j = (j + 1)))
            {
                Token* type_symbol = generic_type_symbols[j];
                string type_symbol_str = type_symbol->tok;
                Concrete_Type* ct = find_underlying_type(arg_type);
                Token* at_name;
                string at_name_str;
                switch(ct->_tag) {
                case 0: {
                    Type_Builtin* t = &ct->_0;
                    todo(s553, s554, 569);
                    break;
                }
                case 1: {
                    Type_Custom* t = &ct->_1;
                    (at_name = t->name);
                    (at_name_str = at_name->tok);
                    break;
                }
                }
                if (strcmp(at_name_str, type_symbol_str))
                {
                    Expression* expr = array_get(sizeof(Expression), call->args, i);
                    Type* expr_type = match_expression(s, expr);
                    Type* sub = underlying_substitution_type(arg_type, expr_type);
                    replace_underlying_type(arg_type, sub);
                }
            }
        }
    }
void substitute_generic_var_types(State* s, Variable_Decl_Node* var, Token* type_symbol, Call_Node* call, int call_index)
    {
        Type* var_type = &var->var_type;
        string type_symbol_str = type_symbol->tok;
        Concrete_Type* ct = find_underlying_type(var_type);
        Token* at_name;
        string at_name_str;
        switch(ct->_tag) {
        case 0: {
            Type_Builtin* t = &ct->_0;
            todo(s555, s556, 599);
            break;
        }
        case 1: {
            Type_Custom* t = &ct->_1;
            (at_name = t->name);
            (at_name_str = at_name->tok);
            break;
        }
        }
        if (strcmp(at_name_str, type_symbol_str))
        {
            Expression* expr = array_get(sizeof(Expression), call->args, call_index);
            Type* expr_type = match_expression(s, expr);
            Concrete_Type* ct = find_underlying_type(expr_type);
            switch(ct->_tag) {
            case 0: {
                Type_Builtin* c = &ct->_0;
                Type* concrete = create_type_builtin(c->kind);
                replace_underlying_type(var_type, concrete);
                break;
            }
            case 1: {
                Type_Custom* c = &ct->_1;
                Type* concrete = construct_type_custom(c->name);
                replace_underlying_type(var_type, concrete);
                break;
            }
            }
        }
    }
Type* unwrap_one(Type* t_outer)
    {
        switch(t_outer->_tag) {
        case 1: {
            Type_Pointer* t = &t_outer->_1;
            return t->inner;
            break;
        }
        case 0: {
            Type_Builtin* t = &t_outer->_0;
            unreachable(s557, s558, 626);
            break;
        }
        case 2: {
            Type_Proc* t = &t_outer->_2;
            unreachable(s559, s560, 627);
            break;
        }
        case 3: {
            Type_Array* t = &t_outer->_3;
            return t->array_type;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t_outer->_4;
            return t->array_type;
            break;
        }
        case 5: {
            Type_Choice* t = &t_outer->_5;
            unreachable(s561, s562, 630);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_outer->_6;
            unreachable(s563, s564, 631);
            break;
        }
        case 7: {
            Type_Custom* t = &t_outer->_7;
            unreachable(s565, s566, 632);
            break;
        }
        case 8: {
            Type_Unknown* t = &t_outer->_8;
            unreachable(s567, s568, 633);
            break;
        }
        }
    }
Type* underlying_substitution_type(Type* param_type, Type* arg_type)
    {
        switch(param_type->_tag) {
        case 1: {
            Type_Pointer* t = &param_type->_1;
            return underlying_substitution_type(t->inner, unwrap_one(arg_type));
            break;
        }
        case 0: {
            Type_Builtin* t = &param_type->_0;
            return deep_copy_type(arg_type);
            break;
        }
        case 2: {
            Type_Proc* t = &param_type->_2;
            todo(s569, s570, 643);
            break;
        }
        case 3: {
            Type_Array* t = &param_type->_3;
            return underlying_substitution_type(t->array_type, unwrap_one(arg_type));
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &param_type->_4;
            return underlying_substitution_type(t->array_type, unwrap_one(arg_type));
            break;
        }
        case 5: {
            Type_Choice* t = &param_type->_5;
            unreachable(s571, s572, 650);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &param_type->_6;
            unreachable(s573, s574, 651);
            break;
        }
        case 7: {
            Type_Custom* t = &param_type->_7;
            return deep_copy_type(arg_type);
            break;
        }
        case 8: {
            Type_Unknown* t = &param_type->_8;
            unreachable(s575, s576, 653);
            break;
        }
        }
    }
void substitute_generic_return_type(Type_Proc* new_proc_type, Variable_Decl_Node* orig_args, Token** generic_type_symbols)
    {
        Type* ret_type = new_proc_type->return_type;
        if ((ret_type == 0))
        {
            return;        }
        for(int j = 0;
(j < array_size(generic_type_symbols));(j = (j + 1)))
        {
            Token* sym = generic_type_symbols[j];
            string sym_name = sym->tok;
            int found_idx = (0 - 1);
            for(int i = 0;
(i < array_size(orig_args));(i = (i + 1)))
            {
                Variable_Decl_Node* arg = &orig_args[i];
                Type* arg_type = &arg->var_type;
                Concrete_Type* ct = find_underlying_type(arg_type);
                switch(ct->_tag) {
                case 0: {
                    Type_Builtin* c = &ct->_0;
                    break;
                }
                case 1: {
                    Type_Custom* c = &ct->_1;
                    Token* cname = c->name;
                    if (strcmp(cname->tok, sym_name))
                    {
                        (found_idx = i);
                    }
                    break;
                }
                }
            }
            if ((found_idx >= 0))
            {
                Concrete_Type* rct = find_underlying_type(ret_type);
                switch(rct->_tag) {
                case 0: {
                    Type_Builtin* rc = &rct->_0;
                    break;
                }
                case 1: {
                    Type_Custom* rc = &rct->_1;
                    Token* rname = rc->name;
                    if (strcmp(rname->tok, sym_name))
                    {
                        Variable_Decl_Node* concrete_arg = &new_proc_type->args[found_idx];
                        Type* concrete_type = deep_copy_type(&concrete_arg->var_type);
                        replace_underlying_type(ret_type, concrete_type);
                    }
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
        switch(pt->_tag) {
        case 7: {
            Type_Custom* p = &pt->_7;
            Token* pname = p->name;
            bool handled = false;
            for(int j = 0;
(j < array_size(symbols));(j = (j + 1)))
            {
                Token* sym = symbols[j];
                if (strcmp(pname->tok, sym->tok))
                {
                    (concrete_args[j] = at[0]);
                    (found[j] = 1);
                    (handled = true);
                }
            }
            if (!handled)
            {
                Generic_Type_Request* req_p = find_generic_request(s->ast, pname);
                if ((req_p != 0))
                {
                    switch(at->_tag) {
                    case 7: {
                        Type_Custom* a = &at->_7;
                        Generic_Type_Request* req_a = find_generic_request(s->ast, a->name);
                        if ((req_a != 0))
                        {
                            if (strcmp(req_p->base_name->tok, req_a->base_name->tok))
                            {
                                if ((array_size(req_p->args) == array_size(req_a->args)))
                                {
                                    for(int k = 0;
(k < array_size(req_p->args));(k = (k + 1)))
                                    {
                                        Type* p_arg = &req_p->args[k];
                                        Type* a_arg = &req_a->args[k];
                                        unify_generic_type(s, p_arg, a_arg, symbols, concrete_args, found);
                                    }
                                }
                            }
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* a = &at->_0;
                        break;
                    }
                    case 1: {
                        Type_Pointer* a = &at->_1;
                        break;
                    }
                    case 2: {
                        Type_Proc* a = &at->_2;
                        break;
                    }
                    case 3: {
                        Type_Array* a = &at->_3;
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* a = &at->_4;
                        break;
                    }
                    case 5: {
                        Type_Choice* a = &at->_5;
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* a = &at->_6;
                        break;
                    }
                    case 8: {
                        Type_Unknown* a = &at->_8;
                        break;
                    }
                    }
                }
            }
            break;
        }
        case 1: {
            Type_Pointer* p = &pt->_1;
            switch(at->_tag) {
            case 1: {
                Type_Pointer* a = &at->_1;
                unify_generic_type(s, p->inner, a->inner, symbols, concrete_args, found);
                break;
            }
            case 0: {
                Type_Builtin* a = &at->_0;
                break;
            }
            case 2: {
                Type_Proc* a = &at->_2;
                break;
            }
            case 3: {
                Type_Array* a = &at->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* a = &at->_4;
                break;
            }
            case 5: {
                Type_Choice* a = &at->_5;
                break;
            }
            case 7: {
                Type_Custom* a = &at->_7;
                break;
            }
            case 6: {
                Type_Custom_Decl* a = &at->_6;
                break;
            }
            case 8: {
                Type_Unknown* a = &at->_8;
                break;
            }
            }
            break;
        }
        case 4: {
            Type_Dynamic_Array* p = &pt->_4;
            switch(at->_tag) {
            case 4: {
                Type_Dynamic_Array* a = &at->_4;
                unify_generic_type(s, p->array_type, a->array_type, symbols, concrete_args, found);
                break;
            }
            case 0: {
                Type_Builtin* a = &at->_0;
                break;
            }
            case 1: {
                Type_Pointer* a = &at->_1;
                break;
            }
            case 2: {
                Type_Proc* a = &at->_2;
                break;
            }
            case 3: {
                Type_Array* a = &at->_3;
                break;
            }
            case 5: {
                Type_Choice* a = &at->_5;
                break;
            }
            case 7: {
                Type_Custom* a = &at->_7;
                break;
            }
            case 6: {
                Type_Custom_Decl* a = &at->_6;
                break;
            }
            case 8: {
                Type_Unknown* a = &at->_8;
                break;
            }
            }
            break;
        }
        case 3: {
            Type_Array* p = &pt->_3;
            switch(at->_tag) {
            case 3: {
                Type_Array* a = &at->_3;
                unify_generic_type(s, p->array_type, a->array_type, symbols, concrete_args, found);
                break;
            }
            case 0: {
                Type_Builtin* a = &at->_0;
                break;
            }
            case 1: {
                Type_Pointer* a = &at->_1;
                break;
            }
            case 2: {
                Type_Proc* a = &at->_2;
                break;
            }
            case 4: {
                Type_Dynamic_Array* a = &at->_4;
                break;
            }
            case 5: {
                Type_Choice* a = &at->_5;
                break;
            }
            case 7: {
                Type_Custom* a = &at->_7;
                break;
            }
            case 6: {
                Type_Custom_Decl* a = &at->_6;
                break;
            }
            case 8: {
                Type_Unknown* a = &at->_8;
                break;
            }
            }
            break;
        }
        case 0: {
            Type_Builtin* p = &pt->_0;
            break;
        }
        case 2: {
            Type_Proc* p = &pt->_2;
            break;
        }
        case 5: {
            Type_Choice* p = &pt->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* p = &pt->_6;
            break;
        }
        case 8: {
            Type_Unknown* p = &pt->_8;
            break;
        }
        }
    }
Token* substitute_generic_ctor_name(State* s, Token* name_tok, Token** symbols, Type* args)
    {
        Generic_Type_Request* req = find_generic_request(s->ast, name_tok);
        if ((req == 0))
        {
            return name_tok;
        }
        Type_Custom tc = (Type_Custom){name_tok,array_new(Attribute)};
        Type wrapped = (Type){._tag = 7,._7=tc};
        Type* tmp_t = calloc(1, sizeof(Type));
        memcpy(tmp_t, &wrapped, sizeof(Type));
        Type* sub_t = substitute_generic_field_type(s->ast, tmp_t, symbols, args);
        Token* result = name_tok;
        switch(sub_t->_tag) {
        case 7: {
            Type_Custom* st = &sub_t->_7;
            (result = st->name);
            break;
        }
        case 0: {
            Type_Builtin* st = &sub_t->_0;
            break;
        }
        case 1: {
            Type_Pointer* st = &sub_t->_1;
            break;
        }
        case 2: {
            Type_Proc* st = &sub_t->_2;
            break;
        }
        case 3: {
            Type_Array* st = &sub_t->_3;
            break;
        }
        case 4: {
            Type_Dynamic_Array* st = &sub_t->_4;
            break;
        }
        case 5: {
            Type_Choice* st = &sub_t->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* st = &sub_t->_6;
            break;
        }
        case 8: {
            Type_Unknown* st = &sub_t->_8;
            break;
        }
        }
        return result;
    }
Expression* substitute_generic_expr_copy(State* s, Expression* expr, Token** symbols, Type* args)
    {
        switch(expr->_tag) {
        case 0: {
            Binary_Node* e = &expr->_0;
            Expression* new_lhs = substitute_generic_expr_copy(s, e->lhs, symbols, args);
            Expression* new_rhs = substitute_generic_expr_copy(s, e->rhs, symbols, args);
            Binary_Node nb = (Binary_Node){e->op,new_lhs,new_rhs,e->needs_ptr_deref};
            Expression ne = (Expression){._tag = 0,._0=nb};
            return allocate_expression(&ne);
            break;
        }
        case 1: {
            Number_Node* e = &expr->_1;
            Number_Node nn = (Number_Node){e->val};
            Expression ne = (Expression){._tag = 1,._1=nn};
            return allocate_expression(&ne);
            break;
        }
        case 2: {
            Variable_Node* e = &expr->_2;
            Variable_Node nv = (Variable_Node){e->symbol,e->skip_check};
            Expression ne = (Expression){._tag = 2,._2=nv};
            return allocate_expression(&ne);
            break;
        }
        case 3: {
            Call_Node* e = &expr->_3;
            Expression* new_args = array_new(Expression);
            for(int i = 0;
(i < array_size(e->args));(i = (i + 1)))
            {
                Expression* na = substitute_generic_expr_copy(s, &e->args[i], symbols, args);
                array_append((new_args), (na[0]));
            }
            Call_Node nc = (Call_Node){e->name,new_args,e->new_name,e->variadic_choice_name,e->variadic_fixed_count,e->variadic_tags};
            Expression ne = (Expression){._tag = 3,._3=nc};
            return allocate_expression(&ne);
            break;
        }
        case 4: {
            String_Literal* e = &expr->_4;
            String_Literal ns = (String_Literal){e->str,e->index};
            Expression ne = (Expression){._tag = 4,._4=ns};
            return allocate_expression(&ne);
            break;
        }
        case 5: {
            Unary_Node* e = &expr->_5;
            Expression* new_base = substitute_generic_expr_copy(s, e->base, symbols, args);
            Expression* new_expr = 0;
            if ((e->expr != 0))
            {
                (new_expr = substitute_generic_expr_copy(s, e->expr, symbols, args));
            }
            Type* new_cast = 0;
            if ((e->cast_to != 0))
            {
                (new_cast = substitute_generic_field_type(s->ast, e->cast_to, symbols, args));
            }
            Unary_Node nu = (Unary_Node){e->op,new_base,new_expr,new_cast};
            Expression ne = (Expression){._tag = 5,._5=nu};
            return allocate_expression(&ne);
            break;
        }
        case 6: {
            Struct_Init_Node* e = &expr->_6;
            Token* new_name = substitute_generic_ctor_name(s, e->name, symbols, args);
            Expression* new_exprs = array_new(Expression);
            for(int i = 0;
(i < array_size(e->exprs));(i = (i + 1)))
            {
                Expression* na = substitute_generic_expr_copy(s, &e->exprs[i], symbols, args);
                array_append((new_exprs), (na[0]));
            }
            Struct_Init_Node ns = (Struct_Init_Node){new_name,new_exprs,e->is_choice,e->tag};
            Expression ne = (Expression){._tag = 6,._6=ns};
            return allocate_expression(&ne);
            break;
        }
        case 7: {
            Array_Literal* e = &expr->_7;
            Expression* new_elems = array_new(Expression);
            for(int i = 0;
(i < array_size(e->elements));(i = (i + 1)))
            {
                Expression* na = substitute_generic_expr_copy(s, &e->elements[i], symbols, args);
                array_append((new_elems), (na[0]));
            }
            Array_Literal na_arr = (Array_Literal){new_elems,e->size};
            Expression ne = (Expression){._tag = 7,._7=na_arr};
            return allocate_expression(&ne);
            break;
        }
        }
        return expr;
    }
If_Node* substitute_generic_if_copy(State* s, If_Node* node, Token** symbols, Type* args)
    {
        Block_Node* new_block = substitute_generic_block_copy(s, &node->block, symbols, args);
        Expression* new_cond = 0;
        if ((node->condition != 0))
        {
            (new_cond = substitute_generic_expr_copy(s, node->condition, symbols, args));
        }
        If_Node* new_next = 0;
        if ((node->next != 0))
        {
            (new_next = substitute_generic_if_copy(s, node->next, symbols, args));
        }
        If_Node ni = (If_Node){new_block[0],new_cond,new_next,node->is_else};
        If_Node* ret = calloc(1, sizeof(If_Node));
        memcpy(ret, &ni, sizeof(If_Node));
        return ret;
    }
For_Node* substitute_generic_for_copy(State* s, For_Node* node, Token** symbols, Type* args)
    {
        Block_Node* new_block = substitute_generic_block_copy(s, &node->block, symbols, args);
        Statement* new_init = 0;
        if ((node->init != 0))
        {
            Statement init_val = substitute_generic_statement_copy(s, node->init, symbols, args);
            (new_init = calloc(1, sizeof(Statement)));
            memcpy(new_init, &init_val, sizeof(Statement));
        }
        Expression* new_cond = 0;
        if ((node->condition != 0))
        {
            (new_cond = substitute_generic_expr_copy(s, node->condition, symbols, args));
        }
        Expression* new_post = 0;
        if ((node->post != 0))
        {
            (new_post = substitute_generic_expr_copy(s, node->post, symbols, args));
        }
        For_Node nf = (For_Node){new_block[0],node->is_classic_for,new_init,new_cond,new_post};
        For_Node* ret = calloc(1, sizeof(For_Node));
        memcpy(ret, &nf, sizeof(For_Node));
        return ret;
    }
Match_Node* substitute_generic_match_copy(State* s, Match_Node* node, Token** symbols, Type* args)
    {
        Field* new_fields = array_new(Field);
        for(int i = 0;
(i < array_size(node->fields));(i = (i + 1)))
        {
            array_append((new_fields), (node->fields[i]));
        }
        Variable_Decl_Node old_sub = node->subject[0];
        Expression* new_rhs = 0;
        if ((old_sub.rhs != 0))
        {
            (new_rhs = substitute_generic_expr_copy(s, old_sub.rhs, symbols, args));
        }
        Type* sub_type = substitute_generic_field_type(s->ast, &old_sub.var_type, symbols, args);
        Variable_Decl_Node new_sub_val = (Variable_Decl_Node){old_sub.symbol,new_rhs,sub_type[0],old_sub.is_arg};
        Variable_Decl_Node* new_sub = calloc(1, sizeof(Variable_Decl_Node));
        memcpy(new_sub, &new_sub_val, sizeof(Variable_Decl_Node));
        Block_Node* new_blocks = array_new(Block_Node);
        for(int i = 0;
(i < array_size(node->blocks));(i = (i + 1)))
        {
            Block_Node* nb = substitute_generic_block_copy(s, &node->blocks[i], symbols, args);
            array_append((new_blocks), (nb[0]));
        }
        Match_Node nm = (Match_Node){node->match_kind,new_fields,new_sub,new_blocks,node->needs_deref,node->token};
        Match_Node* ret = calloc(1, sizeof(Match_Node));
        memcpy(ret, &nm, sizeof(Match_Node));
        return ret;
    }
Statement substitute_generic_statement_copy(State* s, Statement* stmt, Token** symbols, Type* args)
    {
        switch(stmt->_tag) {
        case 0: {
            Expression_Statement* st = &stmt->_0;
            Expression_Statement* es_ptr = st;
            switch(es_ptr->_tag) {
            case 0: {
                Expression* inner = &es_ptr->_0;
                Expression* new_expr = substitute_generic_expr_copy(s, inner, symbols, args);
                Expression_Statement es_new = (Expression_Statement){._tag = 0,._0=new_expr[0]};
                return (Statement){._tag = 0,._0=es_new};
                break;
            }
            case 1: {
                Expression_Statement_With_Block* inner = &es_ptr->_1;
                switch(inner->_tag) {
                case 0: {
                    If_Node* wb = &inner->_0;
                    If_Node* new_if = substitute_generic_if_copy(s, wb, symbols, args);
                    Expression_Statement_With_Block wb_val = (Expression_Statement_With_Block){._tag = 0,._0=new_if[0]};
                    Expression_Statement es_new = (Expression_Statement){._tag = 1,._1=wb_val};
                    return (Statement){._tag = 0,._0=es_new};
                    break;
                }
                case 1: {
                    For_Node* wb = &inner->_1;
                    For_Node* new_for = substitute_generic_for_copy(s, wb, symbols, args);
                    Expression_Statement_With_Block wb_val = (Expression_Statement_With_Block){._tag = 1,._1=new_for[0]};
                    Expression_Statement es_new = (Expression_Statement){._tag = 1,._1=wb_val};
                    return (Statement){._tag = 0,._0=es_new};
                    break;
                }
                case 2: {
                    Match_Node* wb = &inner->_2;
                    Match_Node* new_match = substitute_generic_match_copy(s, wb, symbols, args);
                    Expression_Statement_With_Block wb_val = (Expression_Statement_With_Block){._tag = 2,._2=new_match[0]};
                    Expression_Statement es_new = (Expression_Statement){._tag = 1,._1=wb_val};
                    return (Statement){._tag = 0,._0=es_new};
                    break;
                }
                }
                break;
            }
            }
            break;
        }
        case 1: {
            Decl_Node* st = &stmt->_1;
            Decl_Node* d_choice = st;
            switch(d_choice->_tag) {
            case 0: {
                Variable_Decl_Node* d = &d_choice->_0;
                Expression* new_rhs = 0;
                if ((d->rhs != 0))
                {
                    (new_rhs = substitute_generic_expr_copy(s, d->rhs, symbols, args));
                }
                Type* new_type = substitute_generic_field_type(s->ast, &d->var_type, symbols, args);
                Variable_Decl_Node nv = (Variable_Decl_Node){d->symbol,new_rhs,new_type[0],d->is_arg};
                Decl_Node nd = (Decl_Node){._tag = 0,._0=nv};
                return (Statement){._tag = 1,._1=nd};
                break;
            }
            }
            break;
        }
        case 2: {
            Return_Node* st = &stmt->_2;
            Expression* new_expr = 0;
            if ((st->expr != 0))
            {
                (new_expr = substitute_generic_expr_copy(s, st->expr, symbols, args));
            }
            Return_Node nr = (Return_Node){new_expr};
            return (Statement){._tag = 2,._2=nr};
            break;
        }
        case 3: {
            Continue_Node* st = &stmt->_3;
            Continue_Node c = (Continue_Node){0};
            return (Statement){._tag = 3,._3=c};
            break;
        }
        case 4: {
            Break_Node* st = &stmt->_4;
            Break_Node b = (Break_Node){0};
            return (Statement){._tag = 4,._4=b};
            break;
        }
        case 5: {
            Reserve_Statement* st = &stmt->_5;
            Reserve_Statement r = (Reserve_Statement){0};
            return (Statement){._tag = 5,._5=r};
            break;
        }
        }
        return stmt[0];
    }
int scope_remap_find(State* s, int old_id)
    {
        for(int i = 0;
(i < array_size(s->scope_remap_old));(i = (i + 1)))
        {
            if ((s->scope_remap_old[i] == old_id))
            {
                return s->scope_remap_new[i];
            }
        }
        return (0 - 1);
    }
void scope_remap_add(State* s, int old_id, int new_id)
    {
        array_append((s->scope_remap_old), (old_id));
        array_append((s->scope_remap_new), (new_id));
    }
unsigned int clone_generic_scope(State* s, unsigned int old_scope_id, Token** symbols, Type* args)
    {
        int old_i = old_scope_id;
        int existing = scope_remap_find(s, old_i);
        if ((existing >= 0))
        {
            return existing;
        }
        Ast* ast = s->ast;
        Scope old_scope = ast->scopes[old_scope_id];
        unsigned int parent_new = old_scope.parent_scope;
        if ((parent_new != 0))
        {
            int mapped_parent = scope_remap_find(s, parent_new);
            if ((mapped_parent >= 0))
            {
                (parent_new = mapped_parent);
            }
        }
        Variable_Decl_Node* new_map = array_new(Variable_Decl_Node);
        Variable_Decl_Node* old_map = old_scope.map;
        for(int i = 0;
(i < array_size(old_map));(i = (i + 1)))
        {
            Variable_Decl_Node vd = old_map[i];
            Expression* new_rhs = 0;
            if ((vd.rhs != 0))
            {
                (new_rhs = substitute_generic_expr_copy(s, vd.rhs, symbols, args));
            }
            Type* new_type = substitute_generic_field_type(ast, &vd.var_type, symbols, args);
            Variable_Decl_Node nvd = (Variable_Decl_Node){vd.symbol,new_rhs,new_type[0],vd.is_arg};
            array_append((new_map), (nvd));
        }
        unsigned int new_id = array_size(ast->scopes);
        Scope new_scope = (Scope){parent_new,new_id,new_map};
        array_append((ast->scopes), (new_scope));
        scope_remap_add(s, old_i, new_id);
        return new_id;
    }
Block_Node* substitute_generic_block_copy(State* s, Block_Node* block, Token** symbols, Type* args)
    {
        Block_Node* ret = calloc(1, sizeof(Block_Node));
        (ret->scope = clone_generic_scope(s, block->scope, symbols, args));
        (ret->statements = array_new(Statement));
        for(int i = 0;
(i < array_size(block->statements));(i = (i + 1)))
        {
            Statement new_st = substitute_generic_statement_copy(s, &block->statements[i], symbols, args);
            array_append((ret->statements), (new_st));
        }
        (ret->defers = array_new(Expression));
        (ret->defer_positions = array_new(int));
        for(int i = 0;
(i < array_size(block->defers));(i = (i + 1)))
        {
            Expression defer_expr = block->defers[i];
            Expression* new_defer = substitute_generic_expr_copy(s, &defer_expr, symbols, args);
            array_append((ret->defers), (new_defer[0]));
        }
        for(int i = 0;
(i < array_size(block->defer_positions));(i = (i + 1)))
        {
            array_append((ret->defer_positions), (block->defer_positions[i]));
        }
        return ret;
    }
string* create_new_typed_proc(State* s, Variable_Decl_Node* proc_decl, Type_Proc* proc_type, Call_Node* call)
    {
        Ast* ast = s->ast;
        assert(proc_type->is_generic, s577, s578, 1163);
        Type* proc_decl_type = &proc_decl->var_type;
        Variable_Decl_Node* new_proc_decl = calloc(1, sizeof(Variable_Decl_Node));
        memcpy(new_proc_decl, proc_decl, sizeof(Variable_Decl_Node));
        Type* new_proc_decl_type = &new_proc_decl->var_type;
        Token** generic_type_symbols = array_new(Token*);
        Variable_Decl_Node* orig_args = 0;
        Type_Proc* new_proc_type = 0;
        switch(proc_decl_type->_tag) {
        case 1: {
            Type_Pointer* pt = &proc_decl_type->_1;
            unreachable(s579, s580, 1173);
            break;
        }
        case 0: {
            Type_Builtin* pt = &proc_decl_type->_0;
            unreachable(s581, s582, 1174);
            break;
        }
        case 2: {
            Type_Proc* pt = &proc_decl_type->_2;
            switch(new_proc_decl_type->_tag) {
            case 1: {
                Type_Pointer* new_pt = &new_proc_decl_type->_1;
                unreachable(s583, s584, 1177);
                break;
            }
            case 0: {
                Type_Builtin* new_pt = &new_proc_decl_type->_0;
                unreachable(s585, s586, 1178);
                break;
            }
            case 2: {
                Type_Proc* new_pt = &new_proc_decl_type->_2;
                (new_pt->is_generic = false);
                (generic_type_symbols = pt->generic_type_symbols);
                (orig_args = pt->args);
                (new_pt->args = array_new(Variable_Decl_Node));
                for(int i = 0;
(i < array_size(pt->args));(i = (i + 1)))
                {
                    Variable_Decl_Node tmp = deep_copy_var_decl(&pt->args[i]);
                    array_append((new_pt->args), (tmp));
                }
                if ((pt->return_type != 0))
                {
                    (new_pt->return_type = deep_copy_type(pt->return_type));
                }
                else
                {
                    (new_pt->return_type = 0);
                }
                if ((pt->block != 0))
                {
                    (new_pt->block = deep_copy_block(pt->block));
                }
                else
                {
                    (new_pt->block = 0);
                }
                (new_pt->new_name = calloc(1, sizeof(Token)));
                memcpy(new_pt->new_name, pt->name, sizeof(Token));
                (new_pt->attributes = pt->attributes);
                (new_pt->default_vals = pt->default_vals);
                (new_pt->name = pt->name);
                (new_pt->is_variadic = pt->is_variadic);
                (new_pt->variadic_param = pt->variadic_param);
                (new_pt->variadic_choice_name = pt->variadic_choice_name);
                (new_proc_type = new_pt);
                break;
            }
            case 3: {
                Type_Array* new_pt = &new_proc_decl_type->_3;
                unreachable(s587, s588, 1220);
                break;
            }
            case 4: {
                Type_Dynamic_Array* new_pt = &new_proc_decl_type->_4;
                unreachable(s589, s590, 1221);
                break;
            }
            case 5: {
                Type_Choice* new_pt = &new_proc_decl_type->_5;
                unreachable(s591, s592, 1222);
                break;
            }
            case 6: {
                Type_Custom_Decl* new_pt = &new_proc_decl_type->_6;
                unreachable(s593, s594, 1223);
                break;
            }
            case 7: {
                Type_Custom* new_pt = &new_proc_decl_type->_7;
                unreachable(s595, s596, 1224);
                break;
            }
            case 8: {
                Type_Unknown* new_pt = &new_proc_decl_type->_8;
                unreachable(s597, s598, 1225);
                break;
            }
            }
            break;
        }
        case 3: {
            Type_Array* pt = &proc_decl_type->_3;
            unreachable(s599, s600, 1228);
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = &proc_decl_type->_4;
            unreachable(s601, s602, 1229);
            break;
        }
        case 5: {
            Type_Choice* pt = &proc_decl_type->_5;
            unreachable(s603, s604, 1230);
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = &proc_decl_type->_6;
            unreachable(s605, s606, 1231);
            break;
        }
        case 7: {
            Type_Custom* pt = &proc_decl_type->_7;
            unreachable(s607, s608, 1232);
            break;
        }
        case 8: {
            Type_Unknown* pt = &proc_decl_type->_8;
            unreachable(s609, s610, 1233);
            break;
        }
        }
        assert((array_size(new_proc_type->default_vals) == 0), s611, s612, 1240);
        assert((new_proc_type != 0), s613, s614, 1241);
        (new_proc_type->is_generic = false);
        Token* new_name = new_proc_type->new_name;
        Type* concrete_args = array_new(Type);
        int* found_args = array_new(int);
        for(int j = 0;
(j < array_size(generic_type_symbols));(j = (j + 1)))
        {
            Type* dummy = create_type_builtin(TYPE_I32);
            array_append((concrete_args), (dummy[0]));
            array_append((found_args), (0));
        }
        for(int i = 0;
(i < array_size(orig_args));(i = (i + 1)))
        {
            if ((i < array_size(call->args)))
            {
                Variable_Decl_Node* param_arg = &orig_args[i];
                Expression* actual_expr = &call->args[i];
                Type* actual_type = match_expression(s, actual_expr);
                unify_generic_type(s, &param_arg->var_type, actual_type, generic_type_symbols, concrete_args, found_args);
            }
        }
        for(int j = 0;
(j < array_size(found_args));(j = (j + 1)))
        {
            if ((found_args[j] == 0))
            {
                compile_error(call->name, s615, s616, 1262);
            }
        }
        String_Builder name_sb = {0};
        sb_push_str(&name_sb, new_name->tok);
        for(int j = 0;
(j < array_size(generic_type_symbols));(j = (j + 1)))
        {
            Token* sym = generic_type_symbols[j];
            sb_push_str(&name_sb, s617);
            sb_push_str(&name_sb, sym->tok);
            sb_push_str(&name_sb, s618);
            string t_str = type_mangle_string(concrete_args[j]);
            sb_push_str(&name_sb, t_str);
        }
        string derived_name = sb_to_string(&name_sb);
        sb_free(&name_sb);
        (new_name->tok = derived_name);
        for(int i = 0;
(i < array_size(new_proc_type->args));(i = (i + 1)))
        {
            Variable_Decl_Node* arg_copy = &new_proc_type->args[i];
            Type* arg_type_ptr = &arg_copy->var_type;
            Type* arg_sub = substitute_generic_field_type(ast, arg_type_ptr, generic_type_symbols, concrete_args);
            (arg_copy->var_type = arg_sub[0]);
        }
        if ((new_proc_type->return_type != 0))
        {
            Type* ret_sub = substitute_generic_field_type(ast, new_proc_type->return_type, generic_type_symbols, concrete_args);
            (new_proc_type->return_type = ret_sub);
        }
        if ((new_proc_type->block != 0))
        {
            (s->scope_remap_old = array_new(int));
            (s->scope_remap_new = array_new(int));
            (new_proc_type->block = substitute_generic_block_copy(s, new_proc_type->block, generic_type_symbols, concrete_args));
        }
        process_generic_type_requests(s);
        (new_proc_type->new_name = new_name);
        (new_proc_decl->symbol = new_name);
        string* ret = &new_name->tok;
        Proc_Header_Node new_proc_header = (Proc_Header_Node){new_proc_decl->symbol,new_proc_type->args,new_proc_type->return_type,new_proc_type->attributes,false,false,0,0};
        array_append((ast->procs), (new_proc_header));
        Block_Node* root_block = &ast->root_block;
        Statement* statements = root_block->statements;
        Variable_Decl_Node new_proc_var = new_proc_decl[0];
        Decl_Node decl = (Decl_Node){._tag = 0,._0=new_proc_var};
        Statement new_stmt = (Statement){._tag = 1,._1=decl};
        array_append((statements), (new_stmt));
        return ret;
    }
Concrete_Type* find_underlying_type(Type* big_type)
    {
        switch(big_type->_tag) {
        case 1: {
            Type_Pointer* t = &big_type->_1;
            Concrete_Type* ret = find_underlying_type(t->inner);
            return ret;
            break;
        }
        case 0: {
            Type_Builtin* t = &big_type->_0;
            Concrete_Type* ret = calloc(1, sizeof(Concrete_Type));
            Type_Builtin val = t[0];
            Concrete_Type ret_tmp = (Concrete_Type){._tag = 0,._0=val};
            memcpy(ret, &ret_tmp, sizeof(Concrete_Type));
            return ret;
            break;
        }
        case 2: {
            Type_Proc* t = &big_type->_2;
            break;
        }
        case 3: {
            Type_Array* t = &big_type->_3;
            Concrete_Type* ret = find_underlying_type(t->array_type);
            return ret;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &big_type->_4;
            Concrete_Type* ret = find_underlying_type(t->array_type);
            return ret;
            break;
        }
        case 5: {
            Type_Choice* t = &big_type->_5;
            unreachable(s619, s620, 1337);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &big_type->_6;
            unreachable(s621, s622, 1338);
            break;
        }
        case 7: {
            Type_Custom* t = &big_type->_7;
            Concrete_Type* ret = calloc(1, sizeof(Concrete_Type));
            Type_Custom val = t[0];
            Concrete_Type ret_tmp = (Concrete_Type){._tag = 1,._1=val};
            memcpy(ret, &ret_tmp, sizeof(Concrete_Type));
            return ret;
            break;
        }
        case 8: {
            Type_Unknown* t = &big_type->_8;
            unreachable(s623, s624, 1346);
            break;
        }
        }
    }
void replace_underlying_type(Type* t1, Type* t2)
    {
        bool both_dyn_array = false;
        Type* t2_dyn_arry_inner;
        switch(t2->_tag) {
        case 1: {
            Type_Pointer* t = &t2->_1;
            break;
        }
        case 0: {
            Type_Builtin* t = &t2->_0;
            break;
        }
        case 2: {
            Type_Proc* t = &t2->_2;
            break;
        }
        case 3: {
            Type_Array* t = &t2->_3;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t2->_4;
            (both_dyn_array = true);
            (t2_dyn_arry_inner = t->array_type);
            break;
        }
        case 5: {
            Type_Choice* t = &t2->_5;
            unreachable(s625, s626, 1364);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t2->_6;
            unreachable(s627, s628, 1365);
            break;
        }
        case 7: {
            Type_Custom* t = &t2->_7;
            break;
        }
        case 8: {
            Type_Unknown* t = &t2->_8;
            assert(t->resolved, s629, s630, 1368);
            (t2 = t->type_);
            break;
        }
        }
        switch(t1->_tag) {
        case 1: {
            Type_Pointer* t = &t1->_1;
            replace_underlying_type(t->inner, t2);
            break;
        }
        case 0: {
            Type_Builtin* t = &t1->_0;
            memcpy(t1, t2, sizeof(Type));
            break;
        }
        case 2: {
            Type_Proc* t = &t1->_2;
            break;
        }
        case 3: {
            Type_Array* t = &t1->_3;
            replace_underlying_type(t->array_type, t2);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t1->_4;
            if (both_dyn_array)
            {
                replace_underlying_type(t->array_type, t2_dyn_arry_inner);
            }
            else
            {
                replace_underlying_type(t->array_type, t2);
            }
            break;
        }
        case 5: {
            Type_Choice* t = &t1->_5;
            unreachable(s631, s632, 1392);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t1->_6;
            unreachable(s633, s634, 1393);
            break;
        }
        case 7: {
            Type_Custom* t = &t1->_7;
            memcpy(t1, t2, sizeof(Type));
            break;
        }
        case 8: {
            Type_Unknown* t = &t1->_8;
            unreachable(s635, s636, 1398);
            break;
        }
        }
    }
bool handle_generic_procs(State* s, Variable_Decl_Node* proc_decl, Call_Node* call)
    {
        Type* proc_type = &proc_decl->var_type;
        Ast* ast = s->ast;
        Scope* scopes = ast->scopes;
        Proc_Header_Node* procs = ast->procs;
        switch(proc_type->_tag) {
        case 1: {
            Type_Pointer* pt = &proc_type->_1;
            unreachable(s637, s638, 1411);
            break;
        }
        case 0: {
            Type_Builtin* pt = &proc_type->_0;
            unreachable(s639, s640, 1412);
            break;
        }
        case 2: {
            Type_Proc* pt = &proc_type->_2;
            if (pt->is_generic)
            {
                string* new_name = create_new_typed_proc(s, proc_decl, pt, call);
                (call->new_name = new_name);
            }
            return pt->is_generic;
            break;
        }
        case 3: {
            Type_Array* pt = &proc_type->_3;
            unreachable(s641, s642, 1423);
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = &proc_type->_4;
            unreachable(s643, s644, 1424);
            break;
        }
        case 5: {
            Type_Choice* pt = &proc_type->_5;
            unreachable(s645, s646, 1425);
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = &proc_type->_6;
            unreachable(s647, s648, 1426);
            break;
        }
        case 7: {
            Type_Custom* pt = &proc_type->_7;
            unreachable(s649, s650, 1427);
            break;
        }
        case 8: {
            Type_Unknown* pt = &proc_type->_8;
            unreachable(s651, s652, 1428);
            break;
        }
        }
        unreachable(s653, s654, 1430);
    }
Type* lookup_field_type(State* s, Type* base, Token* field_name)
    {
        if ((base == 0))
        {
            return 0;
        }
        switch(base->_tag) {
        case 7: {
            Type_Custom* t = &base->_7;
            Type* def = lookup_type(s, t->name);
            if ((def != 0))
            {
                switch(def->_tag) {
                case 6: {
                    Type_Custom_Decl* d = &def->_6;
                    Field* fields = d->fields;
                    for(int i = 0;
(i < array_size(fields));(i = (i + 1)))
                    {
                        Field* f = &fields[i];
                        Token* fn = f->name;
                        if (strcmp(fn->tok, field_name->tok))
                        {
                            return &f->type_name;
                        }
                    }
                    return 0;
                    break;
                }
                case 0: {
                    Type_Builtin* d = &def->_0;
                    break;
                }
                case 1: {
                    Type_Pointer* d = &def->_1;
                    break;
                }
                case 2: {
                    Type_Proc* d = &def->_2;
                    break;
                }
                case 3: {
                    Type_Array* d = &def->_3;
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* d = &def->_4;
                    break;
                }
                case 5: {
                    Type_Choice* d = &def->_5;
                    break;
                }
                case 7: {
                    Type_Custom* d = &def->_7;
                    break;
                }
                case 8: {
                    Type_Unknown* d = &def->_8;
                    break;
                }
                }
            }
            return 0;
            break;
        }
        case 0: {
            Type_Builtin* t = &base->_0;
            if ((t->kind == TYPE_STRING))
            {
                Token* fname = field_name;
                if (strcmp(fname->tok, s655))
                {
                    return create_type_builtin(TYPE_U32);
                }
                if (strcmp(fname->tok, s656))
                {
                    Type* inner_u8 = create_type_builtin(TYPE_U8);
                    return create_type_pointer(inner_u8);
                }
            }
            return 0;
            break;
        }
        case 1: {
            Type_Pointer* t = &base->_1;
            break;
        }
        case 2: {
            Type_Proc* t = &base->_2;
            break;
        }
        case 3: {
            Type_Array* t = &base->_3;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &base->_4;
            break;
        }
        case 5: {
            Type_Choice* t = &base->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &base->_6;
            break;
        }
        case 8: {
            Type_Unknown* t = &base->_8;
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
        switch(base->_tag) {
        case 1: {
            Type_Pointer* t = &base->_1;
            return t->inner;
            break;
        }
        case 3: {
            Type_Array* t = &base->_3;
            return t->array_type;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &base->_4;
            return t->array_type;
            break;
        }
        case 0: {
            Type_Builtin* t = &base->_0;
            break;
        }
        case 2: {
            Type_Proc* t = &base->_2;
            break;
        }
        case 5: {
            Type_Choice* t = &base->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &base->_6;
            break;
        }
        case 7: {
            Type_Custom* t = &base->_7;
            break;
        }
        case 8: {
            Type_Unknown* t = &base->_8;
            break;
        }
        }
        return 0;
    }
Type* analyze_access_selector(State* s, Expression* sel, Type* cur_type)
    {
        switch(sel->_tag) {
        case 2: {
            Variable_Node* e = &sel->_2;
            return lookup_field_type(s, cur_type, e->symbol);
            break;
        }
        case 5: {
            Unary_Node* e = &sel->_5;
            if ((e->op == OP_ARRAY_INDEX))
            {
                Type* field_type = analyze_access_selector(s, e->base, cur_type);
                match_expression(s, e->expr);
                return index_result_type(field_type);
            }
            match_expression(s, sel);
            return 0;
            break;
        }
        case 0: {
            Binary_Node* e = &sel->_0;
            match_expression(s, sel);
            return 0;
            break;
        }
        case 1: {
            Number_Node* e = &sel->_1;
            return 0;
            break;
        }
        case 3: {
            Call_Node* e = &sel->_3;
            return match_expression(s, sel);
            break;
        }
        case 4: {
            String_Literal* e = &sel->_4;
            return 0;
            break;
        }
        case 6: {
            Struct_Init_Node* e = &sel->_6;
            match_expression(s, sel);
            return 0;
            break;
        }
        case 7: {
            Array_Literal* e = &sel->_7;
            match_expression(s, sel);
            return 0;
            break;
        }
        }
        return 0;
    }
Type* analyze_access_rhs(State* s, Expression* rhs, Type* cur_type)
    {
        switch(rhs->_tag) {
        case 2: {
            Variable_Node* r = &rhs->_2;
            return lookup_field_type(s, cur_type, r->symbol);
            break;
        }
        case 5: {
            Unary_Node* r = &rhs->_5;
            if ((r->op == OP_ARRAY_INDEX))
            {
                return analyze_access_selector(s, rhs, cur_type);
            }
            match_expression(s, rhs);
            return 0;
            break;
        }
        case 0: {
            Binary_Node* r = &rhs->_0;
            if ((r->op == OP_ACCESS))
            {
                Type* next_type = analyze_access_selector(s, r->lhs, cur_type);
                if ((next_type == 0))
                {
                    match_expression(s, r->rhs);
                    return 0;
                }
                switch(next_type->_tag) {
                case 1: {
                    Type_Pointer* nt = &next_type->_1;
                    (r->needs_ptr_deref = true);
                    return analyze_access_rhs(s, r->rhs, nt->inner);
                    break;
                }
                case 0: {
                    Type_Builtin* nt = &next_type->_0;
                    return analyze_access_rhs(s, r->rhs, next_type);
                    break;
                }
                case 2: {
                    Type_Proc* nt = &next_type->_2;
                    return analyze_access_rhs(s, r->rhs, next_type);
                    break;
                }
                case 3: {
                    Type_Array* nt = &next_type->_3;
                    return analyze_access_rhs(s, r->rhs, next_type);
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* nt = &next_type->_4;
                    return analyze_access_rhs(s, r->rhs, next_type);
                    break;
                }
                case 5: {
                    Type_Choice* nt = &next_type->_5;
                    return analyze_access_rhs(s, r->rhs, next_type);
                    break;
                }
                case 6: {
                    Type_Custom_Decl* nt = &next_type->_6;
                    return analyze_access_rhs(s, r->rhs, next_type);
                    break;
                }
                case 7: {
                    Type_Custom* nt = &next_type->_7;
                    return analyze_access_rhs(s, r->rhs, next_type);
                    break;
                }
                case 8: {
                    Type_Unknown* nt = &next_type->_8;
                    return analyze_access_rhs(s, r->rhs, next_type);
                    break;
                }
                }
            }
            match_expression(s, rhs);
            return 0;
            break;
        }
        case 1: {
            Number_Node* r = &rhs->_1;
            return 0;
            break;
        }
        case 3: {
            Call_Node* r = &rhs->_3;
            return match_expression(s, rhs);
            break;
        }
        case 4: {
            String_Literal* r = &rhs->_4;
            return 0;
            break;
        }
        case 6: {
            Struct_Init_Node* r = &rhs->_6;
            match_expression(s, rhs);
            return 0;
            break;
        }
        case 7: {
            Array_Literal* r = &rhs->_7;
            match_expression(s, rhs);
            return 0;
            break;
        }
        }
        return 0;
    }
Variable_Decl_Node* find_proc_decl_by_name(Ast* ast, string proc_name)
    {
        Block_Node* rb = &ast->root_block;
        for(int i = 0;
(i < array_size(rb->statements));(i = (i + 1)))
        {
            Statement* stmt = &rb->statements[i];
            switch(stmt->_tag) {
            case 1: {
                Decl_Node* st = &stmt->_1;
                Decl_Node* d_choice = st;
                switch(d_choice->_tag) {
                case 0: {
                    Variable_Decl_Node* d = &d_choice->_0;
                    Type* vt = &d->var_type;
                    switch(vt->_tag) {
                    case 2: {
                        Type_Proc* p = &vt->_2;
                        Token* dsym = d->symbol;
                        if (strcmp(dsym->tok, proc_name))
                        {
                            return d;
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* p = &vt->_0;
                        break;
                    }
                    case 1: {
                        Type_Pointer* p = &vt->_1;
                        break;
                    }
                    case 3: {
                        Type_Array* p = &vt->_3;
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* p = &vt->_4;
                        break;
                    }
                    case 5: {
                        Type_Choice* p = &vt->_5;
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* p = &vt->_6;
                        break;
                    }
                    case 7: {
                        Type_Custom* p = &vt->_7;
                        break;
                    }
                    case 8: {
                        Type_Unknown* p = &vt->_8;
                        break;
                    }
                    }
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = &stmt->_0;
                break;
            }
            case 2: {
                Return_Node* st = &stmt->_2;
                break;
            }
            case 3: {
                Continue_Node* st = &stmt->_3;
                break;
            }
            case 4: {
                Break_Node* st = &stmt->_4;
                break;
            }
            case 5: {
                Reserve_Statement* st = &stmt->_5;
                break;
            }
            }
        }
        return 0;
    }
Type* match_expression(State* s, Expression* _expr)
    {
        Expression* expr = _expr;
        Ast* ast = s->ast;
        switch(expr->_tag) {
        case 0: {
            Binary_Node* e = &expr->_0;
            Type* lhs_type = match_expression(s, e->lhs);
            if ((e->op == OP_ACCESS))
            {
                Type* base_type = lhs_type;
                if ((lhs_type != 0))
                {
                    switch(lhs_type->_tag) {
                    case 1: {
                        Type_Pointer* bt = &lhs_type->_1;
                        (e->needs_ptr_deref = true);
                        (base_type = bt->inner);
                        break;
                    }
                    case 0: {
                        Type_Builtin* bt = &lhs_type->_0;
                        break;
                    }
                    case 2: {
                        Type_Proc* bt = &lhs_type->_2;
                        break;
                    }
                    case 3: {
                        Type_Array* bt = &lhs_type->_3;
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* bt = &lhs_type->_4;
                        break;
                    }
                    case 5: {
                        Type_Choice* bt = &lhs_type->_5;
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* bt = &lhs_type->_6;
                        break;
                    }
                    case 7: {
                        Type_Custom* bt = &lhs_type->_7;
                        break;
                    }
                    case 8: {
                        Type_Unknown* bt = &lhs_type->_8;
                        break;
                    }
                    }
                }
                return analyze_access_rhs(s, e->rhs, base_type);
            }
            Type* rhs_type = match_expression(s, e->rhs);
            if (((e->op == OP_EQUAL) || ((e->op == OP_NOT_EQUAL) || ((e->op == OP_LT) || ((e->op == OP_LTE) || ((e->op == OP_GT) || ((e->op == OP_GTE) || ((e->op == OP_LOGICAL_AND) || (e->op == OP_LOGICAL_OR)))))))))
            {
                return create_type_builtin(TYPE_BOOL);
            }
            if ((lhs_type != 0))
            {
                return lhs_type;
            }
            return rhs_type;
            break;
        }
        case 1: {
            Number_Node* e = &expr->_1;
            return create_type_builtin(TYPE_I64);
            break;
        }
        case 2: {
            Variable_Node* e = &expr->_2;
            Token* name_tok = e->symbol;
            string name = name_tok->tok;
            Variable_Decl_Node* var_decl = lookup_name(ast->scopes, ast->current_scope, name);
            if ((var_decl == 0))
            {
                if (strcmp(name, s657))
                {
                    return create_type_builtin(TYPE_BOOL);
                }
                if (strcmp(name, s658))
                {
                    return create_type_builtin(TYPE_BOOL);
                }
                return 0;
            }
            return &var_decl->var_type;
            break;
        }
        case 3: {
            Call_Node* e = &expr->_3;
            Token* name_tok = e->name;
            string name = name_tok->tok;
            Variable_Decl_Node* var_decl = lookup_name(ast->scopes, ast->current_scope, name);
            Type* builtin = get_builtin_proc_type(name);
            if ((builtin != 0))
            {
                for(int i = 0;
(i < array_size(e->args));(i = (i + 1)))
                {
                    Expression* expr = &e->args[i];
                    match_expression(s, expr);
                }
                return builtin;
            }
            if ((var_decl == 0))
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = name}}, 1);
                panic(s659, s660, 1711);
            }
            bool proc_is_variadic = false;
            switch(var_decl->var_type._tag) {
            case 2: {
                Type_Proc* vt = &var_decl->var_type._2;
                (proc_is_variadic = vt->is_variadic);
                break;
            }
            case 0: {
                Type_Builtin* vt = &var_decl->var_type._0;
                break;
            }
            case 1: {
                Type_Pointer* vt = &var_decl->var_type._1;
                break;
            }
            case 3: {
                Type_Array* vt = &var_decl->var_type._3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* vt = &var_decl->var_type._4;
                break;
            }
            case 5: {
                Type_Choice* vt = &var_decl->var_type._5;
                break;
            }
            case 6: {
                Type_Custom_Decl* vt = &var_decl->var_type._6;
                break;
            }
            case 7: {
                Type_Custom* vt = &var_decl->var_type._7;
                break;
            }
            case 8: {
                Type_Unknown* vt = &var_decl->var_type._8;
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
                if ((e->new_name != 0))
                {
                    string mono_name = e->new_name[0];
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
            int call_args_len = array_size(e->args);
            Expression* default_vals = get_proc_default_values(var_decl);
            int default_vals_len = array_size(default_vals);
            int provided_args = (proc_args_len - call_args_len);
            if ((provided_args > 0))
            {
                if (((default_vals_len + call_args_len) < proc_args_len))
                {
                    compile_error(name_tok, s661, s662, 1752);
                }
                else
                {
                    for(int i = 0;
(i < default_vals_len);(i = (i + 1)))
                    {
                        array_append((e->args), (default_vals[i]));
                    }
                }
            }
            else
if ((provided_args < 0))
            {
                compile_error(name_tok, s663, s664, 1759);
            }
            for(int i = 0;
(i < array_size(default_vals));(i = (i + 1)))
            {
                Expression* d = &default_vals[i];
            }
            for(int i = 0;
(i < array_size(e->args));(i = (i + 1)))
            {
                Expression* expr = &e->args[i];
                match_expression(s, expr);
            }
            return ret_type;
            break;
        }
        case 4: {
            String_Literal* e = &expr->_4;
            return create_type_builtin(TYPE_STRING);
            break;
        }
        case 5: {
            Unary_Node* e = &expr->_5;
            if ((e->op == OP_REFERENCE))
            {
                Type* inner_type = match_expression(s, e->base);
                return create_type_pointer(inner_type);
            }
            else
if ((e->op == OP_NOT))
            {
                match_expression(s, e->base);
                return create_type_builtin(TYPE_BOOL);
            }
            else
if ((e->op == OP_CAST))
            {
            }
            else
if ((e->op == OP_ARRAY_INDEX))
            {
                Type* base_type = match_expression(s, e->base);
                match_expression(s, e->expr);
                return index_result_type(base_type);
            }
            return match_expression(s, e->base);
            break;
        }
        case 6: {
            Struct_Init_Node* e = &expr->_6;
            Type* type_def = lookup_type(s, e->name);
            if ((type_def == 0))
            {
                unknown_type_name_error(e->name);
            }
            switch(type_def->_tag) {
            case 0: {
                Type_Builtin* t = &type_def->_0;
                break;
            }
            case 1: {
                Type_Pointer* t = &type_def->_1;
                break;
            }
            case 2: {
                Type_Proc* t = &type_def->_2;
                break;
            }
            case 3: {
                Type_Array* t = &type_def->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &type_def->_4;
                break;
            }
            case 5: {
                Type_Choice* t = &type_def->_5;
                (e->is_choice = true);
                determine_choice_tags(s, e, t);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &type_def->_6;
                if (t->is_generic)
                {
                    compile_error(e->name, s665, s666, 1813);
                }
                assert((array_size(e->exprs) <= array_size(t->fields)), s667, s668, 1824);
                break;
            }
            case 7: {
                Type_Custom* t = &type_def->_7;
                break;
            }
            case 8: {
                Type_Unknown* t = &type_def->_8;
                break;
            }
            }
            for(int i = 0;
(i < array_size(e->exprs));(i = (i + 1)))
            {
                Expression* expr = &e->exprs[i];
                match_expression(s, expr);
            }
            Type* ret = construct_type_custom(e->name);
            return ret;
            break;
        }
        case 7: {
            Array_Literal* e = &expr->_7;
            Expression* elements = e->elements;
            for(int i = 0;
(i < array_size(elements));(i = (i + 1)))
            {
                Expression* expr = &elements[i];
                match_expression(s, expr);
            }
            break;
        }
        }
    }
Type* sa_find_custom_type_def(State* s, Token* name)
    {
        Ast* ast = s->ast;
        Type* types = ast->types;
        for(int i = 0;
(i < array_size(types));(i = (i + 1)))
        {
            Type* t_ = &types[i];
            switch(t_->_tag) {
            case 0: {
                Type_Builtin* t = &t_->_0;
                break;
            }
            case 1: {
                Type_Pointer* t = &t_->_1;
                todo(s669, s670, 1858);
                break;
            }
            case 2: {
                Type_Proc* t = &t_->_2;
                todo(s671, s672, 1861);
                break;
            }
            case 3: {
                Type_Array* t = &t_->_3;
                todo(s673, s674, 1864);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &t_->_4;
                todo(s675, s676, 1867);
                break;
            }
            case 5: {
                Type_Choice* t = &t_->_5;
                todo(s677, s678, 1870);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &t_->_6;
                panic(s679, s680, 1873);
                break;
            }
            case 7: {
                Type_Custom* t = &t_->_7;
                todo(s681, s682, 1876);
                break;
            }
            case 8: {
                Type_Unknown* t = &t_->_8;
                panic(s683, s684, 1879);
                break;
            }
            }
        }
    }
void sa_walk_var_decl(State* s, Variable_Decl_Node* v)
    {
        Type* var_type = &v->var_type;
        bool skip = false;
        switch(var_type->_tag) {
        case 0: {
            Type_Builtin* t = &var_type->_0;
            break;
        }
        case 1: {
            Type_Pointer* t = &var_type->_1;
            break;
        }
        case 2: {
            Type_Proc* t = &var_type->_2;
            if (((t->block != 0) && (!t->is_generic && !t->is_variadic)))
            {
                sa_walk_block(s, t->block);
            }
            break;
        }
        case 3: {
            Type_Array* t = &var_type->_3;
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &var_type->_4;
            break;
        }
        case 5: {
            Type_Choice* t = &var_type->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &var_type->_6;
            unreachable(s685, s686, 1908);
            break;
        }
        case 7: {
            Type_Custom* t = &var_type->_7;
            Type* type_declaration = lookup_type(s, t->name);
            if ((type_declaration == 0))
            {
                unknown_type_name_error(t->name);
            }
            switch(type_declaration->_tag) {
            case 6: {
                Type_Custom_Decl* td = &type_declaration->_6;
                if (td->is_generic)
                {
                    compile_error(t->name, s687, s688, 1919);
                }
                break;
            }
            case 0: {
                Type_Builtin* td = &type_declaration->_0;
                break;
            }
            case 1: {
                Type_Pointer* td = &type_declaration->_1;
                break;
            }
            case 2: {
                Type_Proc* td = &type_declaration->_2;
                break;
            }
            case 3: {
                Type_Array* td = &type_declaration->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* td = &type_declaration->_4;
                break;
            }
            case 5: {
                Type_Choice* td = &type_declaration->_5;
                break;
            }
            case 7: {
                Type_Custom* td = &type_declaration->_7;
                break;
            }
            case 8: {
                Type_Unknown* td = &type_declaration->_8;
                break;
            }
            }
            break;
        }
        case 8: {
            Type_Unknown* t = &var_type->_8;
            Type* resolved_type = match_expression(s, v->rhs);
            if ((resolved_type == 0))
            {
                compile_error(v->symbol, s689, s690, 1936);
            }
            (t->resolved = true);
            (t->type_ = resolved_type);
            (skip = true);
            Ast* ast = s->ast;
            Token* name = v->symbol;
            string name_str = name->tok;
            Variable_Decl_Node* map_var_decl = lookup_name(ast->scopes, ast->current_scope, name->tok);
            Type* map_var_decl_var_type = &map_var_decl->var_type;
            if ((map_var_decl != 0))
            {
                switch(map_var_decl_var_type->_tag) {
                case 8: {
                    Type_Unknown* mt = &map_var_decl_var_type->_8;
                    (mt->resolved = true);
                    (mt->type_ = resolved_type);
                    break;
                }
                case 0: {
                    Type_Builtin* mt = &map_var_decl_var_type->_0;
                    break;
                }
                case 1: {
                    Type_Pointer* mt = &map_var_decl_var_type->_1;
                    break;
                }
                case 2: {
                    Type_Proc* mt = &map_var_decl_var_type->_2;
                    break;
                }
                case 3: {
                    Type_Array* mt = &map_var_decl_var_type->_3;
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* mt = &map_var_decl_var_type->_4;
                    break;
                }
                case 5: {
                    Type_Choice* mt = &map_var_decl_var_type->_5;
                    break;
                }
                case 6: {
                    Type_Custom_Decl* mt = &map_var_decl_var_type->_6;
                    break;
                }
                case 7: {
                    Type_Custom* mt = &map_var_decl_var_type->_7;
                    break;
                }
                }
            }
            break;
        }
        }
        if (((v->rhs != 0) && !skip))
        {
            match_expression(s, v->rhs);
        }
    }
void sa_walk_decl(State* s, Decl_Node* _decl)
    {
        Decl_Node* decl = _decl;
        switch(decl->_tag) {
        case 0: {
            Variable_Decl_Node* d = &decl->_0;
            sa_walk_var_decl(s, d);
            break;
        }
        }
    }
void sa_match_subject_inference(State* s, Variable_Decl_Node* v)
    {
        Type subject_type_container = v->var_type;
        switch(subject_type_container._tag) {
        case 0: {
            Type_Builtin* subject_type = &subject_type_container._0;
            panic(s691, s692, 1990);
            break;
        }
        case 1: {
            Type_Pointer* subject_type = &subject_type_container._1;
            panic(s693, s694, 1991);
            break;
        }
        case 2: {
            Type_Proc* subject_type = &subject_type_container._2;
            panic(s695, s696, 1992);
            break;
        }
        case 3: {
            Type_Array* subject_type = &subject_type_container._3;
            panic(s697, s698, 1993);
            break;
        }
        case 4: {
            Type_Dynamic_Array* subject_type = &subject_type_container._4;
            panic(s699, s700, 1994);
            break;
        }
        case 5: {
            Type_Choice* subject_type = &subject_type_container._5;
            panic(s701, s702, 1995);
            break;
        }
        case 6: {
            Type_Custom_Decl* subject_type = &subject_type_container._6;
            panic(s703, s704, 1996);
            break;
        }
        case 7: {
            Type_Custom* subject_type = &subject_type_container._7;
            panic(s705, s706, 1997);
            break;
        }
        case 8: {
            Type_Unknown* subject_type = &subject_type_container._8;
            sa_walk_var_decl(s, v);
            break;
        }
        }
    }
Scope* get_scope_from_id(Scope* scopes, unsigned int id)
    {
        for(int i = 0;
(i < array_size(scopes));(i = (i + 1)))
        {
            Scope* scope = &scopes[i];
            if ((scope->id == id))
            {
                return scope;
            }
        }
        return 0;
    }
Type* get_type_unknown_inner(Type* type_unknown)
    {
        switch(type_unknown->_tag) {
        case 0: {
            Type_Builtin* t = &type_unknown->_0;
            unreachable(s707, s708, 2018);
            break;
        }
        case 1: {
            Type_Pointer* t = &type_unknown->_1;
            unreachable(s709, s710, 2019);
            break;
        }
        case 2: {
            Type_Proc* t = &type_unknown->_2;
            unreachable(s711, s712, 2020);
            break;
        }
        case 3: {
            Type_Array* t = &type_unknown->_3;
            unreachable(s713, s714, 2021);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &type_unknown->_4;
            unreachable(s715, s716, 2022);
            break;
        }
        case 5: {
            Type_Choice* t = &type_unknown->_5;
            unreachable(s717, s718, 2023);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_unknown->_6;
            unreachable(s719, s720, 2024);
            break;
        }
        case 7: {
            Type_Custom* t = &type_unknown->_7;
            unreachable(s721, s722, 2025);
            break;
        }
        case 8: {
            Type_Unknown* t = &type_unknown->_8;
            assert(t->resolved, s723, s724, 2027);
            return t->type_;
            break;
        }
        }
    }
Type_Choice* get_type_choice_inner(Type* type_choice)
    {
        switch(type_choice->_tag) {
        case 0: {
            Type_Builtin* t = &type_choice->_0;
            panic(s725, s726, 2036);
            break;
        }
        case 1: {
            Type_Pointer* t = &type_choice->_1;
            panic(s727, s728, 2037);
            break;
        }
        case 2: {
            Type_Proc* t = &type_choice->_2;
            panic(s729, s730, 2038);
            break;
        }
        case 3: {
            Type_Array* t = &type_choice->_3;
            panic(s731, s732, 2039);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &type_choice->_4;
            panic(s733, s734, 2040);
            break;
        }
        case 5: {
            Type_Choice* t = &type_choice->_5;
            return t;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_choice->_6;
            panic(s735, s736, 2045);
            break;
        }
        case 7: {
            Type_Custom* t = &type_choice->_7;
            unreachable(s737, s738, 2047);
            break;
        }
        case 8: {
            Type_Unknown* t = &type_choice->_8;
            unreachable(s739, s740, 2048);
            break;
        }
        }
    }
Type_Custom* get_custom_type_from_pointer_inner(Type_Pointer* type_pointer)
    {
        Type* t_inner = type_pointer->inner;
        switch(t_inner->_tag) {
        case 0: {
            Type_Builtin* t = &t_inner->_0;
            panic(s741, s742, 2057);
            break;
        }
        case 1: {
            Type_Pointer* t = &t_inner->_1;
            panic(s743, s744, 2058);
            break;
        }
        case 2: {
            Type_Proc* t = &t_inner->_2;
            panic(s745, s746, 2059);
            break;
        }
        case 3: {
            Type_Array* t = &t_inner->_3;
            panic(s747, s748, 2060);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t_inner->_4;
            panic(s749, s750, 2061);
            break;
        }
        case 5: {
            Type_Choice* t = &t_inner->_5;
            panic(s751, s752, 2063);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_inner->_6;
            panic(s753, s754, 2066);
            break;
        }
        case 7: {
            Type_Custom* t = &t_inner->_7;
            return t;
            break;
        }
        case 8: {
            Type_Unknown* t = &t_inner->_8;
            unreachable(s755, s756, 2071);
            break;
        }
        }
    }
Type_Choice* get_choice_type_from_pointer_inner(Type_Pointer* type_pointer)
    {
        Type* t_inner = type_pointer->inner;
        switch(t_inner->_tag) {
        case 0: {
            Type_Builtin* t = &t_inner->_0;
            panic(s757, s758, 2080);
            break;
        }
        case 1: {
            Type_Pointer* t = &t_inner->_1;
            panic(s759, s760, 2081);
            break;
        }
        case 2: {
            Type_Proc* t = &t_inner->_2;
            panic(s761, s762, 2082);
            break;
        }
        case 3: {
            Type_Array* t = &t_inner->_3;
            panic(s763, s764, 2083);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t_inner->_4;
            panic(s765, s766, 2084);
            break;
        }
        case 5: {
            Type_Choice* t = &t_inner->_5;
            return t;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_inner->_6;
            panic(s767, s768, 2089);
            break;
        }
        case 7: {
            Type_Custom* t = &t_inner->_7;
            unreachable(s769, s770, 2091);
            break;
        }
        case 8: {
            Type_Unknown* t = &t_inner->_8;
            unreachable(s771, s772, 2092);
            break;
        }
        }
    }
bool sa_check_custom_type_exists(Ast* ast, Token* type_name)
    {
        Type* types = ast->types;
        for(int i = 0;
(i < array_size(types));(i = (i + 1)))
        {
            Type* type_declaration = &types[i];
            switch(type_declaration->_tag) {
            case 0: {
                Type_Builtin* t_inner = &type_declaration->_0;
                panic(s773, s774, 2103);
                break;
            }
            case 1: {
                Type_Pointer* t_inner = &type_declaration->_1;
                panic(s775, s776, 2106);
                break;
            }
            case 2: {
                Type_Proc* t_inner = &type_declaration->_2;
                panic(s777, s778, 2109);
                break;
            }
            case 3: {
                Type_Array* t_inner = &type_declaration->_3;
                panic(s779, s780, 2112);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t_inner = &type_declaration->_4;
                panic(s781, s782, 2115);
                break;
            }
            case 5: {
                Type_Choice* t_inner = &type_declaration->_5;
                string type_name_str = type_name->tok;
                Token* t_inner_name = t_inner->name;
                string t_inner_name_str = t_inner_name->tok;
                if (strcmp(type_name_str, t_inner_name_str))
                {
                    return true;
                }
                break;
            }
            case 6: {
                Type_Custom_Decl* t_inner = &type_declaration->_6;
                string type_name_str = type_name->tok;
                Token* t_inner_name = t_inner->name;
                string t_inner_name_str = t_inner_name->tok;
                if (strcmp(type_name_str, t_inner_name_str))
                {
                    return true;
                }
                break;
            }
            case 7: {
                Type_Custom* t_inner = &type_declaration->_7;
                panic(s783, s784, 2134);
                break;
            }
            case 8: {
                Type_Unknown* t_inner = &type_declaration->_8;
                panic(s785, s786, 2137);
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
        memcpy(lhs, &lhs_tmp, sizeof(Expression));
        String_Builder sb = {0};
        sb_push(&sb, 95);
        sb_push_int(&sb, field->tag);
        string tag_name = sb_to_string(&sb);
        sb_free(&sb);
        Token tag_token_tmp = create_token((0 - 1), (0 - 1), tag_name, s787);
        Token* tag_token = calloc(1, sizeof(Token));
        memcpy(tag_token, &tag_token_tmp, sizeof(Token));
        Variable_Node tag = (Variable_Node){tag_token,true};
        Expression rhs_tmp = (Expression){._tag = 2,._2=tag};
        Expression* rhs = calloc(1, sizeof(Expression));
        memcpy(rhs, &rhs_tmp, sizeof(Expression));
        Binary_Node bin = (Binary_Node){OP_ACCESS,lhs,rhs,needs_deref};
        Expression bin_expr_tmp = (Expression){._tag = 0,._0=bin};
        Expression* bin_expr = calloc(1, sizeof(Expression));
        memcpy(bin_expr, &bin_expr_tmp, sizeof(Expression));
        if (by_value)
        {
            (var_decl->rhs = bin_expr);
        }
        else
        {
            Unary_Node unary = (Unary_Node){OP_REFERENCE,bin_expr,0};
            Expression* final_expr = calloc(1, sizeof(Expression));
            Expression final_expr_tmp = (Expression){._tag = 5,._5=unary};
            memcpy(final_expr, &final_expr_tmp, sizeof(Expression));
            (var_decl->rhs = final_expr);
        }
    }
void sa_add_statement_to_match_blocks(Ast* ast, Match_Node* m, Type_Choice* choice_type)
    {
        Variable_Decl_Node* subject = m->subject;
        for(int i = 0;
(i < array_size(m->fields));(i = (i + 1)))
        {
            Field field = m->fields[i];
            Block_Node* current_block = &m->blocks[i];
            unsigned int current_scope_id = current_block->scope;
            Type var_type = {0};
            bool by_value = false;
            if (choice_type->is_variadic)
            {
                (by_value = true);
                Token* field_name_tok = field.name;
                Type* payload_type = 0;
                for(int j = 0;
(j < array_size(choice_type->fields));(j = (j + 1)))
                {
                    Field* cf = &choice_type->fields[j];
                    Token* cf_name = cf->name;
                    if (strcmp(cf_name->tok, field_name_tok->tok))
                    {
                        (payload_type = &cf->type_name);
                    }
                }
                if ((payload_type == 0))
                {
                    compile_error(field.name, s788, s789, 2219);
                }
                (var_type = payload_type[0]);
            }
            else
            {
                bool exists = sa_check_custom_type_exists(ast, field.name);
                if (!exists)
                {
                    compile_error(field.name, s790, s791, 2226);
                }
                Type_Custom var_type_custom = (Type_Custom){field.name,0};
                Type* inner = calloc(1, sizeof(Type));
                Type inner_tmp = (Type){._tag = 7,._7=var_type_custom};
                memcpy(inner, &inner_tmp, sizeof(Type));
                Type_Pointer var_type_pointer = (Type_Pointer){inner};
                Type tmp = (Type){._tag = 1,._1=var_type_pointer};
                (var_type = tmp);
            }
            Variable_Decl_Node var_decl = (Variable_Decl_Node){subject->symbol,0,var_type,false};
            sa_create_match_statement_rhs(&var_decl, &field, subject->rhs, m->needs_deref, by_value);
            Decl_Node decl = (Decl_Node){._tag = 0,._0=var_decl};
            Statement stmt_tmp = (Statement){._tag = 1,._1=decl};
            Statement* stmt = calloc(1, sizeof(Statement));
            memcpy(stmt, &stmt_tmp, sizeof(Statement));
            (current_block->statements[0] = stmt[0]);
            Scope* scope = get_scope_from_id(ast->scopes, current_scope_id);
            array_append((scope->map), (var_decl));
        }
    }
void sa_walk_statement(State* s, Statement* statement_)
    {
        Statement* statement = statement_;
        switch(statement->_tag) {
        case 0: {
            Expression_Statement* st = &statement->_0;
            Expression_Statement* stmt = st;
            switch(stmt->_tag) {
            case 0: {
                Expression* e = &stmt->_0;
                match_expression(s, e);
                break;
            }
            case 1: {
                Expression_Statement_With_Block* e = &stmt->_1;
                sa_walk_expression_statement_with_block(s, e);
                break;
            }
            }
            break;
        }
        case 1: {
            Decl_Node* st = &statement->_1;
            sa_walk_decl(s, st);
            break;
        }
        case 2: {
            Return_Node* st = &statement->_2;
            if ((st->expr != 0))
            {
                match_expression(s, st->expr);
            }
            break;
        }
        case 3: {
            Continue_Node* st = &statement->_3;
            break;
        }
        case 4: {
            Break_Node* st = &statement->_4;
            break;
        }
        case 5: {
            Reserve_Statement* st = &statement->_5;
            panic(s792, s793, 2280);
            break;
        }
        }
    }
void sa_walk_if_node(State* s, If_Node* if_node)
    {
        Ast* ast = s->ast;
        if ((if_node->condition != 0))
        {
            match_expression(s, if_node->condition);
        }
        unsigned int save_scope = ast->current_scope;
        sa_walk_block(s, &if_node->block);
        (ast->current_scope = save_scope);
        if ((if_node->next != 0))
        {
            sa_walk_if_node(s, if_node->next);
        }
    }
void sa_walk_expression_statement_with_block(State* s, Expression_Statement_With_Block* es)
    {
        Ast* ast = s->ast;
        Scope* scopes = ast->scopes;
        switch(es->_tag) {
        case 0: {
            If_Node* eswb = &es->_0;
            sa_walk_if_node(s, eswb);
            break;
        }
        case 1: {
            For_Node* eswb = &es->_1;
            Ast* ast = s->ast;
            if ((eswb->init != 0))
            {
                sa_walk_statement(s, eswb->init);
            }
            if ((eswb->condition != 0))
            {
                match_expression(s, eswb->condition);
            }
            if ((eswb->post != 0))
            {
                match_expression(s, eswb->post);
            }
            unsigned int save_scope = ast->current_scope;
            sa_walk_block(s, &eswb->block);
            (ast->current_scope = save_scope);
            break;
        }
        case 2: {
            Match_Node* eswb = &es->_2;
            Block_Node* local_block = &eswb->blocks[0];
            Scope* local_block_scope = get_scope_from_id(scopes, local_block->scope);
            unsigned int match_node_scope_id = local_block_scope->parent_scope;
            Variable_Decl_Node* subject = eswb->subject;
            sa_match_subject_inference(s, subject);
            Type* subject_type_def = 0;
            Type* subject_type_container = get_type_unknown_inner(&subject->var_type);
            Type_Choice* choice_type = 0;
            switch(subject_type_container->_tag) {
            case 0: {
                Type_Builtin* subject_type = &subject_type_container->_0;
                panic(s794, s795, 2347);
                break;
            }
            case 1: {
                Type_Pointer* subject_type = &subject_type_container->_1;
                Type_Custom* t = get_custom_type_from_pointer_inner(subject_type);
                (subject_type_def = lookup_type(s, t->name));
                (choice_type = get_type_choice_inner(subject_type_def));
                (eswb->needs_deref = true);
                break;
            }
            case 2: {
                Type_Proc* subject_type = &subject_type_container->_2;
                panic(s796, s797, 2354);
                break;
            }
            case 3: {
                Type_Array* subject_type = &subject_type_container->_3;
                panic(s798, s799, 2355);
                break;
            }
            case 4: {
                Type_Dynamic_Array* subject_type = &subject_type_container->_4;
                panic(s800, s801, 2356);
                break;
            }
            case 5: {
                Type_Choice* subject_type = &subject_type_container->_5;
                panic(s802, s803, 2357);
                break;
            }
            case 6: {
                Type_Custom_Decl* subject_type = &subject_type_container->_6;
                panic(s804, s805, 2358);
                break;
            }
            case 7: {
                Type_Custom* subject_type = &subject_type_container->_7;
                (subject_type_def = lookup_type(s, subject_type->name));
                (choice_type = get_type_choice_inner(subject_type_def));
                break;
            }
            case 8: {
                Type_Unknown* subject_type = &subject_type_container->_8;
                unreachable(s806, s807, 2364);
                break;
            }
            }
            assert(((choice_type != 0) && (subject_type_def != 0)), s808, s809, 2369);
            if (choice_type->is_variadic)
            {
                for(int i = 0;
(i < array_size(eswb->fields));(i = (i + 1)))
                {
                    Field* arm_field = &eswb->fields[i];
                    Token* arm_name = arm_field->name;
                    bool found_arm = false;
                    for(int j = 0;
(j < array_size(choice_type->fields));(j = (j + 1)))
                    {
                        Field* cf = &choice_type->fields[j];
                        Token* cf_name = cf->name;
                        if (strcmp(cf_name->tok, arm_name->tok))
                        {
                            (found_arm = true);
                        }
                    }
                    if (!found_arm)
                    {
                        Type* arm_type = variant_type_from_label(s, arm_name);
                        if ((arm_type == 0))
                        {
                            compile_error(arm_name, s810, s811, 2385);
                        }
                        int new_tag = array_size(choice_type->fields);
                        Field new_field = (Field){arm_name,arm_type[0],new_tag};
                        array_append((choice_type->fields), (new_field));
                    }
                }
            }
            if ((array_size(eswb->blocks) != array_size(choice_type->fields)))
            {
                if (choice_type->is_variadic)
                {
                    compile_error(eswb->token, s812, s813, 2395);
                }
                compile_error(eswb->token, s814, s815, 2397);
            }
            if ((array_size(eswb->fields) != array_size(choice_type->fields)))
            {
                compile_error(eswb->token, s816, s817, 2403);
            }
            for(int i = 0;
(i < array_size(eswb->fields));(i = (i + 1)))
            {
                Field* field = &eswb->fields[i];
                Token* field_name = field->name;
                bool found = false;
                for(int j = 0;
(j < array_size(choice_type->fields));(j = (j + 1)))
                {
                    Field* field_j = &choice_type->fields[j];
                    Token* field_j_name = field_j->name;
                    if (strcmp(field_j_name->tok, field_name->tok))
                    {
                        (field->tag = field_j->tag);
                        (found = true);
                    }
                }
                if (!found)
                {
                    compile_error(field_name, s818, s819, 2419);
                }
            }
            sa_add_statement_to_match_blocks(ast, eswb, choice_type);
            for(int i = 0;
(i < array_size(eswb->blocks));(i = (i + 1)))
            {
                sa_walk_block(s, &eswb->blocks[i]);
            }
            break;
        }
        }
    }
void sa_check_call_result_is_used(State* s, Expression* expr)
    {
        Ast* ast = s->ast;
        switch(expr->_tag) {
        case 0: {
            Binary_Node* e = &expr->_0;
            break;
        }
        case 1: {
            Number_Node* e = &expr->_1;
            break;
        }
        case 2: {
            Variable_Node* e = &expr->_2;
            break;
        }
        case 3: {
            Call_Node* e = &expr->_3;
            Token* name_tok = e->name;
            string name = name_tok->tok;
            bool is_void = false;
            Variable_Decl_Node* var_decl = lookup_name(ast->scopes, ast->current_scope, name);
            Type* builtin = get_builtin_proc_type(name);
            if (((var_decl == 0) && (builtin == 0)))
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = name}}, 1);
                panic(s820, s821, 2448);
            }
            else
if (((var_decl == 0) && (builtin != 0)))
            {
                switch(builtin->_tag) {
                case 0: {
                    Type_Builtin* b = &builtin->_0;
                    if ((b->kind == TYPE_VOID))
                    {
                        (is_void = true);
                    }
                    break;
                }
                case 1: {
                    Type_Pointer* b = &builtin->_1;
                    break;
                }
                case 2: {
                    Type_Proc* b = &builtin->_2;
                    break;
                }
                case 3: {
                    Type_Array* b = &builtin->_3;
                    break;
                }
                case 4: {
                    Type_Dynamic_Array* b = &builtin->_4;
                    break;
                }
                case 5: {
                    Type_Choice* b = &builtin->_5;
                    break;
                }
                case 6: {
                    Type_Custom_Decl* b = &builtin->_6;
                    break;
                }
                case 7: {
                    Type_Custom* b = &builtin->_7;
                    break;
                }
                case 8: {
                    Type_Unknown* b = &builtin->_8;
                    break;
                }
                }
            }
            else
            {
            }
            Type* ret_type;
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
                string filename = name_tok->filename;
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s822}, (__lace_variadic_println){._tag = 0, ._0 = filename}, (__lace_variadic_println){._tag = 0, ._0 = s823}, (__lace_variadic_println){._tag = 3, ._3 = name_tok->y}, (__lace_variadic_println){._tag = 0, ._0 = s824}, (__lace_variadic_println){._tag = 3, ._3 = name_tok->x}, (__lace_variadic_println){._tag = 0, ._0 = s825}, (__lace_variadic_println){._tag = 0, ._0 = name}, (__lace_variadic_println){._tag = 0, ._0 = s826}}, 9);
            }
            break;
        }
        case 4: {
            String_Literal* e = &expr->_4;
            break;
        }
        case 5: {
            Unary_Node* e = &expr->_5;
            break;
        }
        case 6: {
            Struct_Init_Node* e = &expr->_6;
            break;
        }
        case 7: {
            Array_Literal* e = &expr->_7;
            break;
        }
        }
    }
void sa_walk_block(State* s, Block_Node* block)
    {
        bool isRoot = (block->scope == 0);
        Ast* ast = s->ast;
        (ast->current_scope = block->scope);
        for(int i = 0;
(i < array_size(block->statements));(i = (i + 1)))
        {
            Statement* statement = &block->statements[i];
            switch(statement->_tag) {
            case 0: {
                Expression_Statement* st = &statement->_0;
                Expression_Statement* stmt = st;
                switch(stmt->_tag) {
                case 0: {
                    Expression* es = &stmt->_0;
                    sa_check_call_result_is_used(s, es);
                    match_expression(s, es);
                    break;
                }
                case 1: {
                    Expression_Statement_With_Block* es = &stmt->_1;
                    sa_walk_expression_statement_with_block(s, es);
                    break;
                }
                }
                break;
            }
            case 1: {
                Decl_Node* st = &statement->_1;
                sa_walk_decl(s, st);
                break;
            }
            case 2: {
                Return_Node* st = &statement->_2;
                if ((st->expr != 0))
                {
                    match_expression(s, st->expr);
                }
                break;
            }
            case 3: {
                Continue_Node* st = &statement->_3;
                break;
            }
            case 4: {
                Break_Node* st = &statement->_4;
                break;
            }
            case 5: {
                Reserve_Statement* st = &statement->_5;
                panic(s827, s828, 2526);
                break;
            }
            }
        }
        for(int i = 0;
(i < array_size(block->defers));(i = (i + 1)))
        {
            Expression* defer_expr = &block->defers[i];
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
        switch(t->_tag) {
        case 8: {
            Type_Unknown* tt = &t->_8;
            if (tt->resolved)
            {
                (resolved_ret = normalize_variadic_type(tt->type_));
            }
            break;
        }
        case 0: {
            Type_Builtin* tt = &t->_0;
            break;
        }
        case 1: {
            Type_Pointer* tt = &t->_1;
            break;
        }
        case 2: {
            Type_Proc* tt = &t->_2;
            break;
        }
        case 3: {
            Type_Array* tt = &t->_3;
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = &t->_4;
            break;
        }
        case 5: {
            Type_Choice* tt = &t->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = &t->_6;
            break;
        }
        case 7: {
            Type_Custom* tt = &t->_7;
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
            return s829;
        }
        string label = s830;
        switch(nt->_tag) {
        case 0: {
            Type_Builtin* tt = &nt->_0;
            unsigned char kind = tt->kind;
            if ((kind == TYPE_U8))
            {
                (label = s831);
            }
            else
if ((kind == TYPE_U16))
            {
                (label = s832);
            }
            else
if ((kind == TYPE_U32))
            {
                (label = s833);
            }
            else
if ((kind == TYPE_U64))
            {
                (label = s834);
            }
            else
if ((kind == TYPE_I8))
            {
                (label = s835);
            }
            else
if ((kind == TYPE_I16))
            {
                (label = s836);
            }
            else
if ((kind == TYPE_I32))
            {
                (label = s837);
            }
            else
if ((kind == TYPE_I64))
            {
                (label = s838);
            }
            else
if ((kind == TYPE_BOOL))
            {
                (label = s839);
            }
            else
if ((kind == TYPE_STRING))
            {
                (label = s840);
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                (label = s841);
            }
            break;
        }
        case 7: {
            Type_Custom* tt = &nt->_7;
            Token* name_tok = tt->name;
            (label = name_tok->tok);
            break;
        }
        case 1: {
            Type_Pointer* tt = &nt->_1;
            break;
        }
        case 2: {
            Type_Proc* tt = &nt->_2;
            break;
        }
        case 3: {
            Type_Array* tt = &nt->_3;
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = &nt->_4;
            break;
        }
        case 5: {
            Type_Choice* tt = &nt->_5;
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = &nt->_6;
            break;
        }
        case 8: {
            Type_Unknown* tt = &nt->_8;
            break;
        }
        }
        return label;
    }
Type* variant_type_from_label(State* s, Token* label)
    {
        string name = label->tok;
        if (strcmp(name, s842))
        {
            return create_type_builtin(TYPE_U8);
        }
        else
if (strcmp(name, s843))
        {
            return create_type_builtin(TYPE_U16);
        }
        else
if (strcmp(name, s844))
        {
            return create_type_builtin(TYPE_U32);
        }
        else
if (strcmp(name, s845))
        {
            return create_type_builtin(TYPE_U64);
        }
        else
if (strcmp(name, s846))
        {
            return create_type_builtin(TYPE_I8);
        }
        else
if (strcmp(name, s847))
        {
            return create_type_builtin(TYPE_I16);
        }
        else
if (strcmp(name, s848))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s849))
        {
            return create_type_builtin(TYPE_I64);
        }
        else
if (strcmp(name, s850))
        {
            return create_type_builtin(TYPE_BOOL);
        }
        else
if (strcmp(name, s851))
        {
            return create_type_builtin(TYPE_STRING);
        }
        else
if (strcmp(name, s852))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        Type* decl = lookup_type(s, label);
        if ((decl != 0))
        {
            bool good = false;
            switch(decl->_tag) {
            case 6: {
                Type_Custom_Decl* d = &decl->_6;
                (good = true);
                break;
            }
            case 5: {
                Type_Choice* d = &decl->_5;
                (good = true);
                break;
            }
            case 0: {
                Type_Builtin* d = &decl->_0;
                break;
            }
            case 1: {
                Type_Pointer* d = &decl->_1;
                break;
            }
            case 2: {
                Type_Proc* d = &decl->_2;
                break;
            }
            case 3: {
                Type_Array* d = &decl->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* d = &decl->_4;
                break;
            }
            case 7: {
                Type_Custom* d = &decl->_7;
                break;
            }
            case 8: {
                Type_Unknown* d = &decl->_8;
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
        if ((label.length == 0))
        {
            compile_error(err_tok, s853, s854, 2661);
            return (0 - 1);
        }
        for(int i = 0;
(i < array_size(ct->fields));(i = (i + 1)))
        {
            Field* f = &ct->fields[i];
            Token* fname = f->name;
            if (strcmp(fname->tok, label))
            {
                return f->tag;
            }
        }
        Token tok_tmp = create_token((0 - 1), (0 - 1), label, s855);
        Token* label_tok = calloc(1, sizeof(Token));
        memcpy(label_tok, &tok_tmp, sizeof(Token));
        int new_tag = array_size(ct->fields);
        Type* norm_type = normalize_variadic_type(arg_type);
        Field new_field = (Field){label_tok,norm_type[0],new_tag};
        array_append((ct->fields), (new_field));
        return new_tag;
    }
Type* sa_handle_variadic_call(State* s, Call_Node* e, Variable_Decl_Node* proc_decl, Token* name_tok)
    {
        Type_Proc* proc_type = 0;
        switch(proc_decl->var_type._tag) {
        case 2: {
            Type_Proc* pt = &proc_decl->var_type._2;
            (proc_type = pt);
            break;
        }
        case 0: {
            Type_Builtin* pt = &proc_decl->var_type._0;
            break;
        }
        case 1: {
            Type_Pointer* pt = &proc_decl->var_type._1;
            break;
        }
        case 3: {
            Type_Array* pt = &proc_decl->var_type._3;
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = &proc_decl->var_type._4;
            break;
        }
        case 5: {
            Type_Choice* pt = &proc_decl->var_type._5;
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = &proc_decl->var_type._6;
            break;
        }
        case 7: {
            Type_Custom* pt = &proc_decl->var_type._7;
            break;
        }
        case 8: {
            Type_Unknown* pt = &proc_decl->var_type._8;
            break;
        }
        }
        if ((proc_type == 0))
        {
            panic(s856, s857, 2695);
        }
        Variable_Decl_Node* proc_args = proc_type->args;
        int fixed_count = array_size(proc_args);
        int call_count = array_size(e->args);
        if ((call_count < fixed_count))
        {
            compile_error(name_tok, s858, s859, 2701);
        }
        Token* choice_tok = proc_type->variadic_choice_name;
        Type* choice_def = lookup_type(s, choice_tok);
        if ((choice_def == 0))
        {
            panic(s860, s861, 2706);
        }
        Type_Choice* ct = get_type_choice_inner(choice_def);
        (e->variadic_choice_name = choice_tok);
        (e->variadic_fixed_count = fixed_count);
        (e->variadic_tags = array_new(int));
        for(int i = 0;
(i < fixed_count);(i = (i + 1)))
        {
            Expression* fixed_arg = &e->args[i];
            match_expression(s, fixed_arg);
        }
        for(int i = fixed_count;
(i < call_count);(i = (i + 1)))
        {
            Expression* varg = &e->args[i];
            Type* arg_type = match_expression(s, varg);
            if ((arg_type == 0))
            {
                compile_error(name_tok, s862, s863, 2720);
            }
            int tag = get_or_add_variadic_variant(s, ct, arg_type, name_tok);
            array_append((e->variadic_tags), (tag));
        }
        return get_proc_return_type(proc_decl);
    }
void register_variadic_proc_types(State* s)
    {
        Ast* ast = s->ast;
        Block_Node* rb = &ast->root_block;
        for(int i = 0;
(i < array_size(rb->statements));(i = (i + 1)))
        {
            Statement* stmt = &rb->statements[i];
            switch(stmt->_tag) {
            case 1: {
                Decl_Node* st = &stmt->_1;
                Decl_Node* decl = st;
                switch(decl->_tag) {
                case 0: {
                    Variable_Decl_Node* d = &decl->_0;
                    Type* vtype = &d->var_type;
                    switch(vtype->_tag) {
                    case 2: {
                        Type_Proc* vt = &vtype->_2;
                        if (vt->is_variadic)
                        {
                            Token* choice_tok = vt->variadic_choice_name;
                            Type* existing = lookup_type(s, choice_tok);
                            if ((existing == 0))
                            {
                                Field* fields = array_new(Field);
                                Attribute* attrs = array_new(Attribute);
                                Type_Choice choice_decl = (Type_Choice){choice_tok,fields,attrs,true};
                                Type choice_wrapped = (Type){._tag = 5,._5=choice_decl};
                                array_append((ast->types), (choice_wrapped));
                            }
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* vt = &vtype->_0;
                        break;
                    }
                    case 1: {
                        Type_Pointer* vt = &vtype->_1;
                        break;
                    }
                    case 3: {
                        Type_Array* vt = &vtype->_3;
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* vt = &vtype->_4;
                        break;
                    }
                    case 5: {
                        Type_Choice* vt = &vtype->_5;
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* vt = &vtype->_6;
                        break;
                    }
                    case 7: {
                        Type_Custom* vt = &vtype->_7;
                        break;
                    }
                    case 8: {
                        Type_Unknown* vt = &vtype->_8;
                        break;
                    }
                    }
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = &stmt->_0;
                break;
            }
            case 2: {
                Return_Node* st = &stmt->_2;
                break;
            }
            case 3: {
                Continue_Node* st = &stmt->_3;
                break;
            }
            case 4: {
                Break_Node* st = &stmt->_4;
                break;
            }
            case 5: {
                Reserve_Statement* st = &stmt->_5;
                break;
            }
            }
        }
    }
void walk_variadic_bodies(State* s)
    {
        Ast* ast = s->ast;
        Block_Node* rb = &ast->root_block;
        for(int i = 0;
(i < array_size(rb->statements));(i = (i + 1)))
        {
            Statement* stmt = &rb->statements[i];
            switch(stmt->_tag) {
            case 1: {
                Decl_Node* st = &stmt->_1;
                Decl_Node* decl = st;
                switch(decl->_tag) {
                case 0: {
                    Variable_Decl_Node* d = &decl->_0;
                    Type* vtype = &d->var_type;
                    switch(vtype->_tag) {
                    case 2: {
                        Type_Proc* vt = &vtype->_2;
                        if ((vt->is_variadic && (vt->block != 0)))
                        {
                            sa_walk_block(s, vt->block);
                        }
                        break;
                    }
                    case 0: {
                        Type_Builtin* vt = &vtype->_0;
                        break;
                    }
                    case 1: {
                        Type_Pointer* vt = &vtype->_1;
                        break;
                    }
                    case 3: {
                        Type_Array* vt = &vtype->_3;
                        break;
                    }
                    case 4: {
                        Type_Dynamic_Array* vt = &vtype->_4;
                        break;
                    }
                    case 5: {
                        Type_Choice* vt = &vtype->_5;
                        break;
                    }
                    case 6: {
                        Type_Custom_Decl* vt = &vtype->_6;
                        break;
                    }
                    case 7: {
                        Type_Custom* vt = &vtype->_7;
                        break;
                    }
                    case 8: {
                        Type_Unknown* vt = &vtype->_8;
                        break;
                    }
                    }
                    break;
                }
                }
                break;
            }
            case 0: {
                Expression_Statement* st = &stmt->_0;
                break;
            }
            case 2: {
                Return_Node* st = &stmt->_2;
                break;
            }
            case 3: {
                Continue_Node* st = &stmt->_3;
                break;
            }
            case 4: {
                Break_Node* st = &stmt->_4;
                break;
            }
            case 5: {
                Reserve_Statement* st = &stmt->_5;
                break;
            }
            }
        }
    }
Generic_Type_Request* find_generic_request(Ast* ast, Token* concrete)
    {
        Generic_Type_Request* reqs = ast->generic_requests;
        for(int i = 0;
(i < array_size(reqs));(i = (i + 1)))
        {
            Generic_Type_Request* r = &reqs[i];
            Token* rn = r->concrete_name;
            if (strcmp(rn->tok, concrete->tok))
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
        switch(t->_tag) {
        case 0: {
            Type_Builtin* tt = &t->_0;
            (ret = deep_copy_type(t));
            break;
        }
        case 7: {
            Type_Custom* tt = &t->_7;
            Token* name_tok = tt->name;
            bool is_symbol = false;
            for(int j = 0;
(j < array_size(symbols));(j = (j + 1)))
            {
                Token* sym = symbols[j];
                if (strcmp(name_tok->tok, sym->tok))
                {
                    (is_symbol = true);
                    Type* arg_t = &args[j];
                    (ret = deep_copy_type(arg_t));
                }
            }
            if (!is_symbol)
            {
                Generic_Type_Request* req = find_generic_request(ast, name_tok);
                if ((req != 0))
                {
                    Generic_Type_Request old_req = req[0];
                    Token* base_tok = old_req.base_name;
                    Type* old_args = old_req.args;
                    Type* new_args = array_new(Type);
                    for(int k = 0;
(k < array_size(old_args));(k = (k + 1)))
                    {
                        Type* old_arg_t = &old_args[k];
                        Type* new_arg_t = substitute_generic_field_type(ast, old_arg_t, symbols, args);
                        array_append((new_args), (new_arg_t[0]));
                    }
                    Token* new_concrete = make_generic_type_name(base_tok, new_args);
                    if (strcmp(new_concrete->tok, name_tok->tok))
                    {
                        (ret = deep_copy_type(t));
                    }
                    else
                    {
                        Generic_Type_Request new_req = (Generic_Type_Request){base_tok,new_concrete,new_args,false};
                        array_append((ast->generic_requests), (new_req));
                        Type_Custom inner = (Type_Custom){new_concrete,array_new(Attribute)};
                        Type wrapped = (Type){._tag = 7,._7=inner};
                        Type* ret_alloc = calloc(1, sizeof(Type));
                        memcpy(ret_alloc, &wrapped, sizeof(Type));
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
            Type_Pointer* tt = &t->_1;
            Type* inner = tt->inner;
            Type* new_inner = substitute_generic_field_type(ast, inner, symbols, args);
            Type* copy = deep_copy_type(t);
            switch(copy->_tag) {
            case 1: {
                Type_Pointer* c = &copy->_1;
                (c->inner = new_inner);
                break;
            }
            case 0: {
                Type_Builtin* c = &copy->_0;
                break;
            }
            case 2: {
                Type_Proc* c = &copy->_2;
                break;
            }
            case 3: {
                Type_Array* c = &copy->_3;
                break;
            }
            case 4: {
                Type_Dynamic_Array* c = &copy->_4;
                break;
            }
            case 5: {
                Type_Choice* c = &copy->_5;
                break;
            }
            case 6: {
                Type_Custom_Decl* c = &copy->_6;
                break;
            }
            case 7: {
                Type_Custom* c = &copy->_7;
                break;
            }
            case 8: {
                Type_Unknown* c = &copy->_8;
                break;
            }
            }
            (ret = copy);
            break;
        }
        case 3: {
            Type_Array* tt = &t->_3;
            Type* elem = tt->array_type;
            Type* new_elem = substitute_generic_field_type(ast, elem, symbols, args);
            Type* copy_a = deep_copy_type(t);
            switch(copy_a->_tag) {
            case 3: {
                Type_Array* c = &copy_a->_3;
                (c->array_type = new_elem);
                break;
            }
            case 0: {
                Type_Builtin* c = &copy_a->_0;
                break;
            }
            case 1: {
                Type_Pointer* c = &copy_a->_1;
                break;
            }
            case 2: {
                Type_Proc* c = &copy_a->_2;
                break;
            }
            case 4: {
                Type_Dynamic_Array* c = &copy_a->_4;
                break;
            }
            case 5: {
                Type_Choice* c = &copy_a->_5;
                break;
            }
            case 6: {
                Type_Custom_Decl* c = &copy_a->_6;
                break;
            }
            case 7: {
                Type_Custom* c = &copy_a->_7;
                break;
            }
            case 8: {
                Type_Unknown* c = &copy_a->_8;
                break;
            }
            }
            (ret = copy_a);
            break;
        }
        case 4: {
            Type_Dynamic_Array* tt = &t->_4;
            Type* elem_d = tt->array_type;
            Type* new_elem_d = substitute_generic_field_type(ast, elem_d, symbols, args);
            Type* copy_d = deep_copy_type(t);
            switch(copy_d->_tag) {
            case 4: {
                Type_Dynamic_Array* c = &copy_d->_4;
                (c->array_type = new_elem_d);
                break;
            }
            case 0: {
                Type_Builtin* c = &copy_d->_0;
                break;
            }
            case 1: {
                Type_Pointer* c = &copy_d->_1;
                break;
            }
            case 2: {
                Type_Proc* c = &copy_d->_2;
                break;
            }
            case 3: {
                Type_Array* c = &copy_d->_3;
                break;
            }
            case 5: {
                Type_Choice* c = &copy_d->_5;
                break;
            }
            case 6: {
                Type_Custom_Decl* c = &copy_d->_6;
                break;
            }
            case 7: {
                Type_Custom* c = &copy_d->_7;
                break;
            }
            case 8: {
                Type_Unknown* c = &copy_d->_8;
                break;
            }
            }
            (ret = copy_d);
            break;
        }
        case 2: {
            Type_Proc* tt = &t->_2;
            (ret = deep_copy_type(t));
            break;
        }
        case 5: {
            Type_Choice* tt = &t->_5;
            (ret = deep_copy_type(t));
            break;
        }
        case 6: {
            Type_Custom_Decl* tt = &t->_6;
            (ret = deep_copy_type(t));
            break;
        }
        case 8: {
            Type_Unknown* tt = &t->_8;
            (ret = deep_copy_type(t));
            break;
        }
        }
        return ret;
    }
bool generic_name_in_progress(State* s, Token* name)
    {
        Token* names = s->generic_in_progress;
        for(int i = 0;
(i < array_size(names));(i = (i + 1)))
        {
            Token t = names[i];
            if (strcmp(t.tok, name->tok))
            {
                return true;
            }
        }
        return false;
    }
void process_one_generic_request(State* s, Generic_Type_Request req)
    {
        if (req.deferred)
        {
            return;        }
        Ast* ast = s->ast;
        Token* base_tok = req.base_name;
        Token* concrete_tok = req.concrete_name;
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
            compile_error(base_tok, s864, s865, 2961);
        }
        switch(decl->_tag) {
        case 6: {
            Type_Custom_Decl* d = &decl->_6;
            if (!d->is_generic)
            {
                compile_error(base_tok, s866, s867, 2966);
            }
            Token** syms = d->generic_type_symbols;
            Type* req_args = req.args;
            if ((array_size(syms) != array_size(req_args)))
            {
                compile_error(base_tok, s868, s869, 2971);
            }
            Token in_prog_tok = concrete_tok[0];
            array_append((s->generic_in_progress), (in_prog_tok));
            int start_new = array_size(ast->generic_requests);
            Field* new_fields = array_new(Field);
            Field* orig_fields = d->fields;
            for(int i = 0;
(i < array_size(orig_fields));(i = (i + 1)))
            {
                Field* f = &orig_fields[i];
                Type* f_type = &f->type_name;
                Type* sub_t = substitute_generic_field_type(ast, f_type, syms, req_args);
                Token* f_name = f->name;
                Field nf = (Field){f_name,sub_t[0],f->tag};
                array_append((new_fields), (nf));
            }
            int ni = start_new;
            while((ni < array_size(ast->generic_requests)))
            {
                Generic_Type_Request nested = ast->generic_requests[ni];
                (ni = (ni + 1));
                process_one_generic_request(s, nested);
            }
            Attribute* new_attrs = array_new(Attribute);
            Type_Custom_Decl concrete_decl = (Type_Custom_Decl){concrete_tok,new_fields,new_attrs,false,0,0};
            Type wrapped = (Type){._tag = 6,._6=concrete_decl};
            array_append((ast->types), (wrapped));
            break;
        }
        case 0: {
            Type_Builtin* d = &decl->_0;
            compile_error(base_tok, s870, s871, 2997);
            break;
        }
        case 1: {
            Type_Pointer* d = &decl->_1;
            compile_error(base_tok, s872, s873, 2998);
            break;
        }
        case 2: {
            Type_Proc* d = &decl->_2;
            compile_error(base_tok, s874, s875, 2999);
            break;
        }
        case 3: {
            Type_Array* d = &decl->_3;
            compile_error(base_tok, s876, s877, 3000);
            break;
        }
        case 4: {
            Type_Dynamic_Array* d = &decl->_4;
            compile_error(base_tok, s878, s879, 3001);
            break;
        }
        case 5: {
            Type_Choice* d = &decl->_5;
            compile_error(base_tok, s880, s881, 3002);
            break;
        }
        case 7: {
            Type_Custom* d = &decl->_7;
            compile_error(base_tok, s882, s883, 3003);
            break;
        }
        case 8: {
            Type_Unknown* d = &decl->_8;
            compile_error(base_tok, s884, s885, 3004);
            break;
        }
        }
    }
void process_generic_type_requests(State* s)
    {
        Ast* ast = s->ast;
        int idx = 0;
        while((idx < array_size(ast->generic_requests)))
        {
            Generic_Type_Request req_copy = ast->generic_requests[idx];
            (idx = (idx + 1));
            process_one_generic_request(s, req_copy);
        }
    }
void start_analysis(Ast* ast)
    {
        State s = (State){0,ast,array_new(Token),array_new(int),array_new(int)};
        process_generic_type_requests(&s);
        register_variadic_proc_types(&s);
        sa_walk_block(&s, &ast->root_block);
        walk_variadic_bodies(&s);
    }
void generate_types(Generator* g)
    {
        for(int i = 0;
(i < array_size(g->types));(i = (i + 1)))
        {
            Type new_type = g->types[i];
            switch(new_type._tag) {
            case 0: {
                Type_Builtin* t = &new_type._0;
                unreachable(s886, s887, 37);
                break;
            }
            case 1: {
                Type_Pointer* t = &new_type._1;
                unreachable(s888, s889, 40);
                break;
            }
            case 2: {
                Type_Proc* t = &new_type._2;
                unreachable(s890, s891, 43);
                break;
            }
            case 3: {
                Type_Array* t = &new_type._3;
                unreachable(s892, s893, 46);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &new_type._4;
                unreachable(s894, s895, 49);
                break;
            }
            case 5: {
                Type_Choice* t = &new_type._5;
                if ((array_size(t->attributes) > 0))
                {
                    todo(s896, s897, 53);
                }
                sb_push_str(g->output, s898);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push(g->output, 32);
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s899);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &new_type._6;
                if (t->is_generic)
                {
                    continue;
                }
                if ((array_size(t->attributes) > 0))
                {
                    todo(s900, s901, 69);
                }
                sb_push_str(g->output, s902);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push(g->output, 32);
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s903);
                break;
            }
            case 7: {
                Type_Custom* t = &new_type._7;
                unreachable(s904, s905, 80);
                break;
            }
            case 8: {
                Type_Unknown* t = &new_type._8;
                unreachable(s906, s907, 83);
                break;
            }
            }
        }
        for(int i = 0;
(i < array_size(g->types));(i = (i + 1)))
        {
            Type new_type = g->types[i];
            switch(new_type._tag) {
            case 0: {
                Type_Builtin* t = &new_type._0;
                unreachable(s908, s909, 92);
                break;
            }
            case 1: {
                Type_Pointer* t = &new_type._1;
                unreachable(s910, s911, 95);
                break;
            }
            case 2: {
                Type_Proc* t = &new_type._2;
                unreachable(s912, s913, 98);
                break;
            }
            case 3: {
                Type_Array* t = &new_type._3;
                unreachable(s914, s915, 101);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &new_type._4;
                unreachable(s916, s917, 104);
                break;
            }
            case 5: {
                Type_Choice* t = &new_type._5;
                if ((array_size(t->attributes) > 0))
                {
                    todo(s918, s919, 108);
                }
                sb_push_str(g->output, s920);
                Token* choice_name = t->name;
                string choice_name_str = choice_name->tok;
                sb_push_str(g->output, choice_name_str);
                sb_push_str(g->output, s921);
                (g->indentation_level = (g->indentation_level + 1));
                output_indentations(g);
                sb_push_str(g->output, s922);
                output_indentations(g);
                sb_push_str(g->output, s923);
                (g->indentation_level = (g->indentation_level + 1));
                for(int i = 0;
(i < array_size(t->fields));(i = (i + 1)))
                {
                    output_indentations(g);
                    Field field = t->fields[i];
                    string c_type = get_c_type(field.type_name, false);
                    Token* field_name = field.name;
                    sb_push_str(g->output, c_type);
                    sb_push_str(g->output, s924);
                    sb_push_int(g->output, i);
                    sb_push_str(g->output, s925);
                }
                (g->indentation_level = (g->indentation_level - 1));
                output_indentations(g);
                sb_push_str(g->output, s926);
                (g->indentation_level = (g->indentation_level - 1));
                sb_push_str(g->output, s927);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &new_type._6;
                if (t->is_generic)
                {
                    continue;
                }
                if ((array_size(t->attributes) > 0))
                {
                    todo(s928, s929, 143);
                }
                sb_push_str(g->output, s930);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s931);
                (g->indentation_level = (g->indentation_level + 1));
                for(int i = 0;
(i < array_size(t->fields));(i = (i + 1)))
                {
                    output_indentations(g);
                    Field field = t->fields[i];
                    string c_type = get_c_type(field.type_name, false);
                    Token* field_name = field.name;
                    sb_push_str(g->output, c_type);
                    sb_push(g->output, 32);
                    sb_push_str(g->output, field_name->tok);
                    sb_push_str(g->output, s932);
                }
                (g->indentation_level = (g->indentation_level - 1));
                sb_push_str(g->output, s933);
                break;
            }
            case 7: {
                Type_Custom* t = &new_type._7;
                unreachable(s934, s935, 165);
                break;
            }
            case 8: {
                Type_Unknown* t = &new_type._8;
                unreachable(s936, s937, 168);
                break;
            }
            }
        }
    }
void write_start(Generator* g)
    {
        sb_push_str(g->output, s938);
        sb_push_str(g->output, s939);
        sb_push_str(g->output, s940);
        sb_push_str(g->output, s941);
        sb_push_str(g->output, s942);
        sb_push_str(g->output, s943);
        sb_push_str(g->output, s944);
        sb_push_str(g->output, s945);
        sb_push_str(g->output, s946);
        sb_push_str(g->output, s947);
        sb_push_str(g->output, s948);
        string cel_main_call;
        generate_types(g);
        for(int i = 0;
(i < array_size(g->procs));(i = (i + 1)))
        {
            Proc_Header_Node* procedure = &g->procs[i];
            if (procedure->is_generic)
            {
                continue;
            }
            Token* procedure_name = procedure->name;
            if (strcmp(procedure_name->tok, s949))
            {
                String_Builder sb_sig = {0};
                String_Builder sb_call = {0};
                int arg_count = array_size(procedure->args);
                sb_push_str(&sb_sig, s950);
                sb_push_str(&sb_call, s951);
                for(int j = 0;
(j < arg_count);(j = (j + 1)))
                {
                    Variable_Decl_Node* main_arg = &procedure->args[j];
                    Token* main_arg_sym = main_arg->symbol;
                    string main_arg_type = get_c_type(main_arg->var_type, false);
                    if (strcmp(main_arg_sym->tok, s952))
                    {
                        (main_arg_type = s953);
                    }
                    sb_push_str(&sb_sig, main_arg_type);
                    sb_push(&sb_sig, 32);
                    sb_push_str(&sb_sig, main_arg_sym->tok);
                    sb_push_str(&sb_call, main_arg_sym->tok);
                    if ((j != (arg_count - 1)))
                    {
                        sb_push_str(&sb_sig, s954);
                        sb_push_str(&sb_call, s955);
                    }
                }
                sb_push(&sb_sig, 41);
                sb_push_str(&sb_call, s956);
                (g->main_declaration = sb_to_string(&sb_sig));
                sb_push_str(g->output, g->main_declaration);
                sb_push_str(g->output, s957);
                (cel_main_call = sb_to_string(&sb_call));
                continue;
            }
            string attr_string = attributes_to_string(procedure->attributes);
            sb_push_str(g->output, attr_string);
            if ((procedure->return_type == 0))
            {
                sb_push_str(g->output, s958);
            }
            else
            {
                Type return_type = procedure->return_type[0];
                string c_type_str = get_c_type(return_type, false);
                sb_push_str(g->output, c_type_str);
                sb_push(g->output, 32);
            }
            sb_push_str(g->output, procedure_name->tok);
            sb_push(g->output, 40);
            for(int i = 0;
(i < array_size(procedure->args));(i = (i + 1)))
            {
                Variable_Decl_Node* arg = &procedure->args[i];
                walk_variable_decl(g, arg);
                if ((i != (array_size(procedure->args) - 1)))
                {
                    sb_push_str(g->output, s959);
                }
            }
            if (procedure->is_variadic)
            {
                if ((array_size(procedure->args) > 0))
                {
                    sb_push_str(g->output, s960);
                }
                Token* v_choice = procedure->variadic_choice_name;
                Token* v_param = procedure->variadic_param;
                sb_push_str(g->output, v_choice->tok);
                sb_push_str(g->output, s961);
                sb_push_str(g->output, v_param->tok);
                sb_push_str(g->output, s962);
                sb_push_str(g->output, v_param->tok);
            }
            sb_push_str(g->output, s963);
        }
        for(int i = 0;
(i < array_size(g->strings));(i = (i + 1)))
        {
            sb_push_str(g->output, s964);
            string index = itostr(i);
            sb_push(g->output, 115);
            sb_push_str(g->output, index);
            String_Literal string_literal = g->strings[i];
            string str = string_literal.str;
            sb_push_str(g->output, s965);
            string length_str = itostr(str.length);
            sb_push_str(g->output, length_str);
            sb_push_str(g->output, s966);
            sb_push_str(g->output, length_str);
            sb_push_str(g->output, s967);
            for(int j = 0;
(j < str.length);(j = (j + 1)))
            {
                unsigned char ch = str.ptr[j];
                sb_push_int(g->output, ch);
                if ((j < (str.length - 1)))
                {
                    sb_push_str(g->output, s968);
                }
            }
            sb_push_str(g->output, s969);
        }
        sb_push_str(g->output, s970);
        sb_push_str(g->output, cel_main_call);
        sb_push_str(g->output, s971);
        write_runtime(g);
    }
void compile(string out_c, string out_bin)
    {
        int args_len = 7;
        unsigned char* args[8] = {s972.ptr,s973.ptr,s974.ptr,s975.ptr,out_c.ptr,s976.ptr,out_bin.ptr,0};
        int res = run_process(s977, args);
    }
void output_indentations(Generator* g)
    {
        for(int i = 0;
(i < g->indentation_level);(i = (i + 1)))
        {
            sb_push_str(g->output, s978);
        }
    }
string get_attribute_string(Attribute* attribute)
    {
        if ((attribute->kind == ATTRIBUTE_EXTERN))
        {
            return s979;
        }
        else
if ((attribute->kind == ATTRIBUTE_STATIC))
        {
            return s980;
        }
        else
if ((attribute->kind == ATTRIBUTE_CONST))
        {
            return s981;
        }
        else
        {
            unreachable(s982, s983, 325);
        }
    }
string attributes_to_string(Attribute* attributes)
    {
        String_Builder sb = {0};
        if ((attributes != 0))
        {
            for(int i = 0;
(i < array_size(attributes));(i = (i + 1)))
            {
                Attribute attribute = attributes[i];
                string attribute_string = get_attribute_string(&attribute);
                sb_push_str(&sb, attribute_string);
                sb_push(&sb, 32);
            }
        }
        string ret = sb_to_string(&sb);
        sb_free(&sb);
        return ret;
    }
void write_runtime(Generator* g)
    {
        sb_push_str(g->output, s984);
        sb_push_str(g->output, s985);
        sb_push_str(g->output, s986);
        sb_push_str(g->output, s987);
        sb_push_str(g->output, s988);
        sb_push_str(g->output, s989);
        sb_push_str(g->output, s990);
        sb_push_str(g->output, s991);
        sb_push_str(g->output, s992);
        sb_push_str(g->output, s993);
        sb_push_str(g->output, s994);
        sb_push_str(g->output, s995);
        sb_push_str(g->output, s996);
        sb_push_str(g->output, s997);
        sb_push_str(g->output, s998);
        sb_push_str(g->output, s999);
        sb_push_str(g->output, s1000);
        sb_push_str(g->output, s1001);
        sb_push_str(g->output, s1002);
        sb_push_str(g->output, s1003);
        sb_push_str(g->output, s1004);
        sb_push_str(g->output, s1005);
        sb_push_str(g->output, s1006);
        sb_push_str(g->output, s1007);
        sb_push_str(g->output, s1008);
        sb_push_str(g->output, s1009);
        sb_push_str(g->output, s1010);
        sb_push_str(g->output, s1011);
        sb_push_str(g->output, s1012);
        sb_push_str(g->output, s1013);
        sb_push_str(g->output, s1014);
        sb_push_str(g->output, s1015);
        sb_push_str(g->output, s1016);
        sb_push_str(g->output, s1017);
        sb_push_str(g->output, s1018);
        sb_push_str(g->output, s1019);
        sb_push_str(g->output, s1020);
    }
void walk_proc(Generator* g, Type_Proc* proc_)
    {
        Token* name = proc_->name;
        if ((proc_->is_generic && (proc_->new_name == 0)))
        {
            return;        }
        if ((proc_->new_name != 0))
        {
            (name = proc_->new_name);
        }
        bool prev_in_variadic = g->in_variadic_proc;
        string prev_variadic_param = g->variadic_param_name;
        if (proc_->is_variadic)
        {
            Token* vp_tok = proc_->variadic_param;
            (g->in_variadic_proc = true);
            (g->variadic_param_name = vp_tok->tok);
        }
        else
        {
            (g->in_variadic_proc = false);
        }
        if (strcmp(name->tok, s1021))
        {
            sb_push_str(g->output, g->main_declaration);
        }
        else
        {
            string attr_string = attributes_to_string(proc_->attributes);
            sb_push_str(g->output, attr_string);
            if ((proc_->return_type != 0))
            {
                string c_type_string = get_c_type(proc_->return_type[0], false);
                sb_push_str(g->output, c_type_string);
                sb_push(g->output, 32);
            }
            else
            {
                sb_push_str(g->output, s1022);
            }
            sb_push_str(g->output, name->tok);
            sb_push_str(g->output, s1023);
            for(int i = 0;
(i < array_size(proc_->args));(i = (i + 1)))
            {
                Variable_Decl_Node* arg = &proc_->args[i];
                walk_variable_decl(g, arg);
                if ((i != (array_size(proc_->args) - 1)))
                {
                    sb_push_str(g->output, s1024);
                }
            }
            if (proc_->is_variadic)
            {
                if ((array_size(proc_->args) > 0))
                {
                    sb_push_str(g->output, s1025);
                }
                Token* v_choice = proc_->variadic_choice_name;
                Token* v_param = proc_->variadic_param;
                sb_push_str(g->output, v_choice->tok);
                sb_push_str(g->output, s1026);
                sb_push_str(g->output, v_param->tok);
                sb_push_str(g->output, s1027);
                sb_push_str(g->output, v_param->tok);
            }
            if ((proc_->block != 0))
            {
                sb_push_str(g->output, s1028);
            }
            else
            {
                sb_push_str(g->output, s1029);
            }
        }
        if ((proc_->block != 0))
        {
            walk_block(g, proc_->block, false);
        }
        else
        {
            sb_push_str(g->output, s1030);
        }
        (g->in_variadic_proc = prev_in_variadic);
        (g->variadic_param_name = prev_variadic_param);
    }
string itostr(long i)
    {
        unsigned char buffer[20] = {0};
        long remainder = 0;
        int index = 0;
        if ((i == 0))
        {
            return s1031;
        }
        while((i != 0))
        {
            (remainder = (i % 10));
            (buffer[index] = (remainder + 48));
            (index = (index + 1));
            (i = (i / 10));
        }
        unsigned char* ptr = calloc(index, sizeof(char));
        int j = 0;
        for(int i = (index - 1);
(i >= 0);(i = (i - 1)))
        {
            (ptr[j] = buffer[i]);
            (j = (j + 1));
        }
        string ret = (string){index,ptr};
        return ret;
    }
void walk_member_rhs(Generator* g, Expression* expr_)
    {
        Expression* expr = expr_;
        switch(expr->_tag) {
        case 0: {
            Binary_Node* e = &expr->_0;
            if ((e->op == OP_ACCESS))
            {
                walk_expression(g, e->lhs);
                if (e->needs_ptr_deref)
                {
                    sb_push_str(g->output, s1032);
                }
                else
                {
                    sb_push_str(g->output, s1033);
                }
                walk_member_rhs(g, e->rhs);
            }
            else
            {
                walk_expression(g, expr);
            }
            break;
        }
        case 1: {
            Number_Node* e = &expr->_1;
            walk_expression(g, expr);
            break;
        }
        case 2: {
            Variable_Node* e = &expr->_2;
            walk_expression(g, expr);
            break;
        }
        case 3: {
            Call_Node* e = &expr->_3;
            walk_expression(g, expr);
            break;
        }
        case 4: {
            String_Literal* e = &expr->_4;
            walk_expression(g, expr);
            break;
        }
        case 5: {
            Unary_Node* e = &expr->_5;
            walk_expression(g, expr);
            break;
        }
        case 6: {
            Struct_Init_Node* e = &expr->_6;
            walk_expression(g, expr);
            break;
        }
        case 7: {
            Array_Literal* e = &expr->_7;
            walk_expression(g, expr);
            break;
        }
        }
    }
void walk_expression(Generator* g, Expression* expr_)
    {
        Expression* expr = expr_;
        switch(expr->_tag) {
        case 0: {
            Binary_Node* e = &expr->_0;
            if ((e->op == OP_ACCESS))
            {
                walk_expression(g, e->lhs);
                if (e->needs_ptr_deref)
                {
                    sb_push_str(g->output, s1034);
                }
                else
                {
                    sb_push_str(g->output, s1035);
                }
                walk_member_rhs(g, e->rhs);
                return;            }
            sb_push_str(g->output, s1036);
            walk_expression(g, e->lhs);
            if ((e->op == OP_ADD))
            {
                sb_push_str(g->output, s1037);
            }
            else
if ((e->op == OP_SUB))
            {
                sb_push_str(g->output, s1038);
            }
            else
if ((e->op == OP_MUL))
            {
                sb_push_str(g->output, s1039);
            }
            else
if ((e->op == OP_DIV))
            {
                sb_push_str(g->output, s1040);
            }
            else
if ((e->op == OP_OR))
            {
                sb_push_str(g->output, s1041);
            }
            else
if ((e->op == OP_LOGICAL_OR))
            {
                sb_push_str(g->output, s1042);
            }
            else
if ((e->op == OP_LOGICAL_AND))
            {
                sb_push_str(g->output, s1043);
            }
            else
if ((e->op == OP_GT))
            {
                sb_push_str(g->output, s1044);
            }
            else
if ((e->op == OP_GTE))
            {
                sb_push_str(g->output, s1045);
            }
            else
if ((e->op == OP_LT))
            {
                sb_push_str(g->output, s1046);
            }
            else
if ((e->op == OP_LTE))
            {
                sb_push_str(g->output, s1047);
            }
            else
if ((e->op == OP_EQUAL))
            {
                sb_push_str(g->output, s1048);
            }
            else
if ((e->op == OP_NOT_EQUAL))
            {
                sb_push_str(g->output, s1049);
            }
            else
if ((e->op == OP_REFERENCE))
            {
                sb_push_str(g->output, s1050);
            }
            else
if ((e->op == OP_ASSIGN))
            {
                sb_push_str(g->output, s1051);
            }
            else
if ((e->op == OP_ACCESS))
            {
                if (e->needs_ptr_deref)
                {
                    sb_push_str(g->output, s1052);
                }
                else
                {
                    sb_push_str(g->output, s1053);
                }
            }
            else
if ((e->op == OP_ARRAY_INDEX))
            {
                unreachable(s1054, s1055, 565);
            }
            else
if ((e->op == OP_NOT))
            {
                unreachable(s1056, s1057, 567);
            }
            else
if ((e->op == OP_AND))
            {
                unreachable(s1058, s1059, 569);
            }
            else
if ((e->op == OP_LEFT_SHIFT))
            {
                sb_push_str(g->output, s1060);
            }
            else
if ((e->op == OP_RIGHT_SHIFT))
            {
                sb_push_str(g->output, s1061);
            }
            else
if ((e->op == OP_BITWISE_XOR))
            {
                sb_push_str(g->output, s1062);
            }
            else
if ((e->op == OP_ADD_ASSIGN))
            {
                sb_push_str(g->output, s1063);
            }
            else
if ((e->op == OP_SUB_ASSIGN))
            {
                sb_push_str(g->output, s1064);
            }
            else
if ((e->op == OP_MOD))
            {
                sb_push_str(g->output, s1065);
            }
            else
            {
                panic(s1066, s1067, 583);
            }
            walk_expression(g, e->rhs);
            sb_push_str(g->output, s1068);
            break;
        }
        case 1: {
            Number_Node* e = &expr->_1;
            sb_push_str(g->output, itostr(e->val));
            break;
        }
        case 2: {
            Variable_Node* e = &expr->_2;
            Token* token = e->symbol;
            string str = token->tok;
            sb_push_str(g->output, str);
            break;
        }
        case 3: {
            Call_Node* e = &expr->_3;
            Token* token = e->name;
            string str = token->tok;
            if ((e->new_name != 0))
            {
                (str = e->new_name[0]);
            }
            if ((g->in_variadic_proc && (strcmp(str, s1069) && (array_size(e->args) == 1))))
            {
                Expression* first_arg = &e->args[0];
                switch(first_arg->_tag) {
                case 2: {
                    Variable_Node* fa = &first_arg->_2;
                    Token* sym_tok = fa->symbol;
                    if (strcmp(sym_tok->tok, g->variadic_param_name))
                    {
                        sb_push_str(g->output, s1070);
                        sb_push_str(g->output, g->variadic_param_name);
                        return;                    }
                    break;
                }
                case 0: {
                    Binary_Node* fa = &first_arg->_0;
                    break;
                }
                case 1: {
                    Number_Node* fa = &first_arg->_1;
                    break;
                }
                case 3: {
                    Call_Node* fa = &first_arg->_3;
                    break;
                }
                case 4: {
                    String_Literal* fa = &first_arg->_4;
                    break;
                }
                case 5: {
                    Unary_Node* fa = &first_arg->_5;
                    break;
                }
                case 6: {
                    Struct_Init_Node* fa = &first_arg->_6;
                    break;
                }
                case 7: {
                    Array_Literal* fa = &first_arg->_7;
                    break;
                }
                }
            }
            bool wrap_macro_args = false;
            if ((strcmp(str, s1071) || strcmp(str, s1072)))
            {
                (wrap_macro_args = true);
            }
            sb_push_str(g->output, str);
            sb_push_str(g->output, s1073);
            if ((e->variadic_choice_name != 0))
            {
                Token* choice_tok = e->variadic_choice_name;
                string choice_name = choice_tok->tok;
                int fixed_count = e->variadic_fixed_count;
                int total_count = array_size(e->args);
                for(int i = 0;
(i < fixed_count);(i = (i + 1)))
                {
                    walk_expression(g, &e->args[i]);
                    sb_push_str(g->output, s1074);
                }
                if ((total_count > fixed_count))
                {
                    sb_push_str(g->output, s1075);
                    sb_push_str(g->output, choice_name);
                    sb_push_str(g->output, s1076);
                    for(int i = fixed_count;
(i < total_count);(i = (i + 1)))
                    {
                        int tag_i = e->variadic_tags[(i - fixed_count)];
                        sb_push_str(g->output, s1077);
                        sb_push_str(g->output, choice_name);
                        sb_push_str(g->output, s1078);
                        sb_push_int(g->output, tag_i);
                        sb_push_str(g->output, s1079);
                        sb_push_int(g->output, tag_i);
                        sb_push_str(g->output, s1080);
                        walk_expression(g, &e->args[i]);
                        sb_push_str(g->output, s1081);
                        if ((i != (total_count - 1)))
                        {
                            sb_push_str(g->output, s1082);
                        }
                    }
                    sb_push_str(g->output, s1083);
                    sb_push_int(g->output, (total_count - fixed_count));
                }
                else
                {
                    sb_push_str(g->output, s1084);
                    sb_push_str(g->output, choice_name);
                    sb_push_str(g->output, s1085);
                }
            }
            else
            {
                for(int i = 0;
(i < array_size(e->args));(i = (i + 1)))
                {
                    if (wrap_macro_args)
                    {
                        sb_push(g->output, 40);
                    }
                    walk_expression(g, &e->args[i]);
                    if (wrap_macro_args)
                    {
                        sb_push(g->output, 41);
                    }
                    if ((i != (array_size(e->args) - 1)))
                    {
                        sb_push_str(g->output, s1086);
                    }
                }
            }
            sb_push_str(g->output, s1087);
            break;
        }
        case 4: {
            String_Literal* e = &expr->_4;
            string string_literal = e->str;
            sb_push(g->output, 115);
            string index = itostr(e->index);
            sb_push_str(g->output, index);
            break;
        }
        case 5: {
            Unary_Node* e = &expr->_5;
            if ((e->op == OP_NEG))
            {
                sb_push(g->output, 45);
            }
            else
if ((e->op == OP_BITWISE_XOR))
            {
                sb_push_str(g->output, s1088);
            }
            else
if ((e->op == OP_AND))
            {
                sb_push_str(g->output, s1089);
            }
            else
if ((e->op == OP_NOT))
            {
                sb_push_str(g->output, s1090);
            }
            else
if ((e->op == OP_BITWISE_NOT))
            {
                sb_push_str(g->output, s1091);
            }
            else
if ((e->op == OP_REFERENCE))
            {
                sb_push_str(g->output, s1092);
            }
            else
if ((e->op == OP_ARRAY_INDEX))
            {
                walk_expression(g, e->base);
                sb_push_str(g->output, s1093);
                walk_expression(g, e->expr);
                sb_push_str(g->output, s1094);
                return;            }
            else
if ((e->op == OP_DEREF))
            {
                sb_push_str(g->output, s1095);
            }
            else
if ((e->op == OP_CAST))
            {
                string cast_to = get_c_type(e->cast_to[0], false);
                sb_push_str(g->output, s1096);
                sb_push_str(g->output, cast_to);
                sb_push_str(g->output, s1097);
            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 3, ._3 = e->op}}, 1);
                panic(s1098, s1099, 714);
            }
            walk_expression(g, e->base);
            break;
        }
        case 6: {
            Struct_Init_Node* e = &expr->_6;
            Token* init_name = e->name;
            sb_push(g->output, 40);
            sb_push_str(g->output, init_name->tok);
            sb_push(g->output, 41);
            if (e->is_choice)
            {
                sb_push(g->output, 123);
                assert((array_size(e->exprs) == 1), s1100, s1101, 725);
                sb_push_str(g->output, s1102);
                sb_push_int(g->output, e->tag);
                sb_push(g->output, 44);
                sb_push_str(g->output, s1103);
                sb_push_int(g->output, e->tag);
                sb_push(g->output, 61);
                walk_expression(g, &e->exprs[0]);
                sb_push(g->output, 125);
            }
            else
            {
                sb_push(g->output, 123);
                for(int i = 0;
(i < array_size(e->exprs));(i = (i + 1)))
                {
                    walk_expression(g, &e->exprs[i]);
                    if ((i != (array_size(e->exprs) - 1)))
                    {
                        sb_push(g->output, 44);
                    }
                }
                sb_push(g->output, 125);
            }
            break;
        }
        case 7: {
            Array_Literal* e = &expr->_7;
            sb_push(g->output, 123);
            for(int i = 0;
(i < array_size(e->elements));(i = (i + 1)))
            {
                walk_expression(g, &e->elements[i]);
                if ((i != (array_size(e->elements) - 1)))
                {
                    sb_push(g->output, 44);
                }
            }
            sb_push(g->output, 125);
            break;
        }
        }
    }
void walk_variable_decl(Generator* g, Variable_Decl_Node* variable_decl)
    {
        Type var_type = variable_decl->var_type;
        bool is_arg = variable_decl->is_arg;
        bool skip = false;
        bool is_arr = false;
        bool is_type_custom = false;
        bool is_dyn_arr = false;
        Type* dyn_inner_type = 0;
        Expression* size_expr = 0;
        switch(var_type._tag) {
        case 0: {
            Type_Builtin* t = &var_type._0;
            string c_type_str = get_c_type(var_type, false);
            sb_push_str(g->output, c_type_str);
            sb_push(g->output, 32);
            break;
        }
        case 1: {
            Type_Pointer* t = &var_type._1;
            string c_type_str = get_c_type(var_type, false);
            sb_push_str(g->output, c_type_str);
            sb_push(g->output, 32);
            break;
        }
        case 2: {
            Type_Proc* t = &var_type._2;
            walk_proc(g, t);
            (skip = true);
            break;
        }
        case 3: {
            Type_Array* t = &var_type._3;
            string c_type_str = get_c_type(var_type, false);
            sb_push_str(g->output, c_type_str);
            sb_push(g->output, 32);
            (is_arr = true);
            (size_expr = t->size);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &var_type._4;
            string c_type_str = get_c_type(var_type, false);
            sb_push_str(g->output, c_type_str);
            sb_push(g->output, 32);
            (is_dyn_arr = true);
            (dyn_inner_type = t->array_type);
            break;
        }
        case 5: {
            Type_Choice* t = &var_type._5;
            todo(s1104, s1105, 803);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &var_type._6;
            unreachable(s1106, s1107, 806);
            break;
        }
        case 7: {
            Type_Custom* t = &var_type._7;
            string type_str = get_c_type(var_type, false);
            sb_push_str(g->output, type_str);
            sb_push(g->output, 32);
            (is_type_custom = true);
            break;
        }
        case 8: {
            Type_Unknown* t = &var_type._8;
            assert(t->resolved, s1108, s1109, 815);
            string c_type_str = get_c_type(t->type_[0], false);
            sb_push_str(g->output, c_type_str);
            sb_push(g->output, 32);
            break;
        }
        }
        if (!skip)
        {
            Token* name = variable_decl->symbol;
            sb_push_str(g->output, name->tok);
            if (!is_arg)
            {
                if (is_arr)
                {
                    sb_push(g->output, 91);
                    walk_expression(g, size_expr);
                    sb_push(g->output, 93);
                }
                if ((variable_decl->rhs != 0))
                {
                    sb_push_str(g->output, s1110);
                    walk_expression(g, variable_decl->rhs);
                }
                else
                {
                    if (is_arr)
                    {
                        sb_push_str(g->output, s1111);
                    }
                    else
if (is_dyn_arr)
                    {
                        string inner_type_str = get_c_type(dyn_inner_type[0], false);
                        sb_push_str(g->output, s1112);
                        sb_push_str(g->output, inner_type_str);
                        sb_push(g->output, 41);
                    }
                    else
if (is_type_custom)
                    {
                        sb_push_str(g->output, s1113);
                    }
                }
            }
        }
    }
void walk_decl(Generator* g, Decl_Node* decl_)
    {
        Decl_Node* decl = decl_;
        switch(decl->_tag) {
        case 0: {
            Variable_Decl_Node* n = &decl->_0;
            walk_variable_decl(g, n);
            Type var_type = n->var_type;
            switch(var_type._tag) {
            case 0: {
                Type_Builtin* _n = &var_type._0;
                sb_push_str(g->output, s1114);
                break;
            }
            case 1: {
                Type_Pointer* _n = &var_type._1;
                sb_push_str(g->output, s1115);
                break;
            }
            case 2: {
                Type_Proc* _n = &var_type._2;
                break;
            }
            case 3: {
                Type_Array* _n = &var_type._3;
                sb_push_str(g->output, s1116);
                break;
            }
            case 4: {
                Type_Dynamic_Array* _n = &var_type._4;
                sb_push_str(g->output, s1117);
                break;
            }
            case 5: {
                Type_Choice* _n = &var_type._5;
                sb_push_str(g->output, s1118);
                break;
            }
            case 6: {
                Type_Custom_Decl* _n = &var_type._6;
                sb_push_str(g->output, s1119);
                break;
            }
            case 7: {
                Type_Custom* _n = &var_type._7;
                sb_push_str(g->output, s1120);
                break;
            }
            case 8: {
                Type_Unknown* _n = &var_type._8;
                sb_push_str(g->output, s1121);
                break;
            }
            }
            break;
        }
        }
    }
void walk_if_node(Generator* g, If_Node* if_node)
    {
        if (if_node->is_else)
        {
            output_indentations(g);
            sb_push_str(g->output, s1122);
        }
        if ((if_node->condition != 0))
        {
            sb_push_str(g->output, s1123);
            walk_expression(g, if_node->condition);
            sb_push_str(g->output, s1124);
            walk_block(g, &if_node->block, false);
        }
        else
        {
            assert(if_node->is_else, s1125, s1126, 901);
            walk_block(g, &if_node->block, false);
        }
        if ((if_node->next != 0))
        {
            walk_if_node(g, if_node->next);
        }
    }
void walk_for_node(Generator* g, For_Node* for_node)
    {
        if (for_node->is_classic_for)
        {
            sb_push_str(g->output, s1127);
            assert((for_node->init != 0), s1128, s1129, 912);
            assert((for_node->condition != 0), s1130, s1131, 913);
            assert((for_node->post != 0), s1132, s1133, 914);
            walk_statement(g, for_node->init);
            walk_expression(g, for_node->condition);
            sb_push_str(g->output, s1134);
            walk_expression(g, for_node->post);
            sb_push_str(g->output, s1135);
            (g->pending_loop_block = true);
            walk_block(g, &for_node->block, false);
        }
        else
        {
            sb_push_str(g->output, s1136);
            if ((for_node->condition == 0))
            {
                sb_push_str(g->output, s1137);
            }
            else
            {
                walk_expression(g, for_node->condition);
            }
            sb_push_str(g->output, s1138);
            (g->pending_loop_block = true);
            walk_block(g, &for_node->block, false);
        }
    }
void walk_match_node(Generator* g, Match_Node* m)
    {
        Variable_Decl_Node* subject = m->subject;
        Token* subject_symbol = subject->symbol;
        sb_push_str(g->output, s1139);
        walk_expression(g, subject->rhs);
        if (m->needs_deref)
        {
            sb_push_str(g->output, s1140);
        }
        else
        {
            sb_push_str(g->output, s1141);
        }
        for(int i = 0;
(i < array_size(m->blocks));(i = (i + 1)))
        {
            Field* field = &m->fields[i];
            Token* field_name = field->name;
            output_indentations(g);
            sb_push_str(g->output, s1142);
            sb_push_int(g->output, field->tag);
            sb_push_str(g->output, s1143);
            walk_block(g, &m->blocks[i], true);
            (g->indentation_level = (g->indentation_level + 1));
            output_indentations(g);
            sb_push_str(g->output, s1144);
            (g->indentation_level = (g->indentation_level - 1));
            output_indentations(g);
            sb_push_str(g->output, s1145);
        }
        output_indentations(g);
        sb_push_str(g->output, s1146);
    }
void walk_expression_with_block(Generator* g, Expression_Statement_With_Block* expr_block_)
    {
        Expression_Statement_With_Block* expr_block = expr_block_;
        switch(expr_block->_tag) {
        case 0: {
            If_Node* e_block = &expr_block->_0;
            walk_if_node(g, e_block);
            break;
        }
        case 1: {
            For_Node* e_block = &expr_block->_1;
            walk_for_node(g, e_block);
            break;
        }
        case 2: {
            Match_Node* e_block = &expr_block->_2;
            walk_match_node(g, e_block);
            break;
        }
        }
    }
bool has_active_defer_frame(Generator* g)
    {
        for(int i = 0;
(i < array_size(g->defer_stack));(i = (i + 1)))
        {
            Defer_Frame frame = g->defer_stack[i];
            if ((frame.block_id > 0))
            {
                return true;
            }
        }
        return false;
    }
void emit_defer_flag_sets_at(Generator* g, Block_Node* block, int pos, int block_id)
    {
        int* positions = block->defer_positions;
        for(int i = 0;
(i < array_size(positions));(i = (i + 1)))
        {
            int p_i = positions[i];
            if ((p_i == pos))
            {
                output_indentations(g);
                sb_push_str(g->output, s1147);
                sb_push_int(g->output, block_id);
                sb_push_str(g->output, s1148);
                sb_push_int(g->output, i);
                sb_push_str(g->output, s1149);
            }
        }
    }
void emit_defer_cleanup_block(Generator* g, Block_Node* block, int block_id, bool inline_style)
    {
        Expression* defers = block->defers;
        for(int i = (array_size(defers) - 1);
(i >= 0);(i = (i - 1)))
        {
            if (!inline_style)
            {
                output_indentations(g);
            }
            sb_push_str(g->output, s1150);
            sb_push_int(g->output, block_id);
            sb_push_str(g->output, s1151);
            sb_push_int(g->output, i);
            sb_push_str(g->output, s1152);
            Expression* defer_expr = &defers[i];
            walk_expression(g, defer_expr);
            sb_push_str(g->output, s1153);
            if (inline_style)
            {
                sb_push_str(g->output, s1154);
            }
            else
            {
                sb_push_str(g->output, s1155);
            }
        }
    }
void emit_defer_cleanup_all(Generator* g, bool inline_style)
    {
        for(int fi = (array_size(g->defer_stack) - 1);
(fi >= 0);(fi = (fi - 1)))
        {
            Defer_Frame frame = g->defer_stack[fi];
            if ((frame.block_id > 0))
            {
                emit_defer_cleanup_block(g, frame.block, frame.block_id, inline_style);
            }
        }
    }
void emit_defer_cleanup_loop_exit(Generator* g)
    {
        for(int fi = (array_size(g->defer_stack) - 1);
(fi >= 0);(fi = (fi - 1)))
        {
            Defer_Frame frame = g->defer_stack[fi];
            if ((frame.block_id > 0))
            {
                emit_defer_cleanup_block(g, frame.block, frame.block_id, true);
            }
            if (frame.is_loop)
            {
                break;
            }
        }
    }
void walk_statement(Generator* g, Statement* s)
    {
        Statement* statement = s;
        switch(statement->_tag) {
        case 0: {
            Expression_Statement* n = &statement->_0;
            Expression_Statement* es = n;
            switch(es->_tag) {
            case 0: {
                Expression* e = &es->_0;
                walk_expression(g, e);
                sb_push_str(g->output, s1156);
                break;
            }
            case 1: {
                Expression_Statement_With_Block* e = &es->_1;
                walk_expression_with_block(g, e);
                break;
            }
            }
            break;
        }
        case 1: {
            Decl_Node* n = &statement->_1;
            walk_decl(g, n);
            break;
        }
        case 2: {
            Return_Node* n = &statement->_2;
            if (has_active_defer_frame(g))
            {
                if ((n->expr == 0))
                {
                    sb_push_str(g->output, s1157);
                    emit_defer_cleanup_all(g, true);
                    sb_push_str(g->output, s1158);
                }
                else
                {
                    sb_push_str(g->output, s1159);
                    walk_expression(g, n->expr);
                    sb_push_str(g->output, s1160);
                    walk_expression(g, n->expr);
                    sb_push_str(g->output, s1161);
                    emit_defer_cleanup_all(g, true);
                    sb_push_str(g->output, s1162);
                }
            }
            else
            {
                if ((n->expr == 0))
                {
                    sb_push_str(g->output, s1163);
                }
                else
                {
                    sb_push_str(g->output, s1164);
                    walk_expression(g, n->expr);
                    sb_push_str(g->output, s1165);
                }
            }
            break;
        }
        case 3: {
            Continue_Node* n = &statement->_3;
            if (has_active_defer_frame(g))
            {
                emit_defer_cleanup_loop_exit(g);
            }
            sb_push_str(g->output, s1166);
            break;
        }
        case 4: {
            Break_Node* n = &statement->_4;
            if (has_active_defer_frame(g))
            {
                emit_defer_cleanup_loop_exit(g);
            }
            sb_push_str(g->output, s1167);
            break;
        }
        case 5: {
            Reserve_Statement* n = &statement->_5;
            break;
        }
        }
    }
void walk_block(Generator* g, Block_Node* block, bool skip_braces)
    {
        bool is_loop_block = g->pending_loop_block;
        (g->pending_loop_block = false);
        bool has_defers = (array_size(block->defers) > 0);
        int block_id = 0;
        bool pushed_frame = false;
        if ((has_defers || is_loop_block))
        {
            if (has_defers)
            {
                (g->next_defer_block_id = (g->next_defer_block_id + 1));
                (block_id = g->next_defer_block_id);
            }
            Defer_Frame frame = (Defer_Frame){block_id,block,is_loop_block};
            array_append((g->defer_stack), (frame));
            (pushed_frame = true);
        }
        if (((block->scope != 0) && !skip_braces))
        {
            output_indentations(g);
            sb_push_str(g->output, s1168);
        }
        unsigned int save = g->current_scope;
        (g->indentation_level = (g->indentation_level + 1));
        if (has_defers)
        {
            for(int i = 0;
(i < array_size(block->defers));(i = (i + 1)))
            {
                output_indentations(g);
                sb_push_str(g->output, s1169);
                sb_push_int(g->output, block_id);
                sb_push_str(g->output, s1170);
                sb_push_int(g->output, i);
                sb_push_str(g->output, s1171);
            }
        }
        for(int i = 0;
(i < array_size(block->statements));(i = (i + 1)))
        {
            Statement statement = block->statements[i];
            if (has_defers)
            {
                emit_defer_flag_sets_at(g, block, i, block_id);
            }
            if ((block->scope != 0))
            {
                output_indentations(g);
            }
            walk_statement(g, &statement);
        }
        if (has_defers)
        {
            emit_defer_flag_sets_at(g, block, array_size(block->statements), block_id);
            emit_defer_cleanup_block(g, block, block_id, false);
        }
        (g->indentation_level = (g->indentation_level - 1));
        if (((block->scope != 0) && !skip_braces))
        {
            output_indentations(g);
            sb_push_str(g->output, s1172);
        }
        if (pushed_frame)
        {
            array_resize(g->defer_stack, (array_size(g->defer_stack) - 1));
        }
    }
void codegen_start(Ast* ast, string out_name)
    {
        Generator* g = calloc(1, sizeof(Generator));
        String_Builder* sb = calloc(1, sizeof(String_Builder));
        (g->procs = ast->procs);
        (g->output = sb);
        (g->indentation_level = 0);
        (g->strings = ast->strings);
        (g->types = ast->types);
        (g->scopes = ast->scopes);
        (g->defer_stack = array_new(Defer_Frame));
        (g->next_defer_block_id = 0);
        (g->pending_loop_block = false);
        String_Builder c_sb = {0};
        sb_push_str(&c_sb, out_name);
        sb_push_str(&c_sb, s1173);
        string c_name = sb_to_string(&c_sb);
        sb_free(&c_sb);
        (g->out_c_name = c_name);
        (g->out_bin_name = out_name);
        write_start(g);
        walk_block(g, &ast->root_block, false);
        write_string_builder_to_file(sb, g->out_c_name);
        compile(g->out_c_name, g->out_bin_name);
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
        assert((source_files_count < MAX_SOURCE_FILES), s1174, s1175, 15);
        (source_filenames[source_files_count] = filename);
        (source_contents[source_files_count] = src);
        (source_files_count = (source_files_count + 1));
    }
string get_src(string filename)
    {
        for(int i = 0;
(i < source_files_count);(i = (i + 1)))
        {
            if (strcmp(source_filenames[i], filename))
            {
                return source_contents[i];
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
        unsigned char* env = getenv(s1176.ptr);
        if ((env != 0))
        {
            return false;
        }
        return true;
    }
void sb_push_range(String_Builder* sb, string src, int from, int to)
    {
        for(int i = from;
(i < to);(i = (i + 1)))
        {
            if ((i >= src.length))
            {
                break;
            }
            sb_push(sb, src.ptr[i]);
        }
    }
string get_line(string src, int line_number)
    {
        int current = 1;
        int start = 0;
        int src_len = src.length;
        for(int i = 0;
(i < src_len);(i = (i + 1)))
        {
            unsigned char c = src.ptr[i];
            if ((c == 10))
            {
                if ((current == line_number))
                {
                    int end = i;
                    if (((end > start) && (src.ptr[(end - 1)] == 13)))
                    {
                        (end = (end - 1));
                    }
                    string ret = (string){(end - start),(src.ptr + start)};
                    return ret;
                }
                (current = (current + 1));
                (start = (i + 1));
            }
        }
        if (((current == line_number) && (src_len > start)))
        {
            int end = src_len;
            if (((end > start) && (src.ptr[(end - 1)] == 13)))
            {
                (end = (end - 1));
            }
            string ret = (string){(end - start),(src.ptr + start)};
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
            (count = (count + 1));
            (m = (m / 10));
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
        int end = (col + length);
        String_Builder sb = {0};
        sb_push(&sb, 10);
        sb_push_str(&sb, file);
        sb_push(&sb, 58);
        sb_push_int(&sb, line_no);
        sb_push(&sb, 58);
        sb_push_int(&sb, (col + 1));
        sb_push(&sb, 58);
        sb_push(&sb, 10);
        if (on)
        {
            sb_push(&sb, 27);
            sb_push_str(&sb, s1177);
        }
        sb_push_str(&sb, s1178);
        sb_push_str(&sb, msg);
        if (on)
        {
            sb_push(&sb, 27);
            sb_push_str(&sb, s1179);
        }
        sb_push(&sb, 10);
        string error_line = get_line(src, line_no);
        if ((error_line.ptr == 0))
        {
            string out = sb_to_string(&sb);
            print((__lace_variadic_print[]){(__lace_variadic_print){._tag = 0, ._0 = out}}, 1);
            sb_free(&sb);
            return;        }
        int error_line_len = error_line.length;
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
        int first_line = (line_no - ERROR_CONTEXT);
        if ((first_line < 1))
        {
            (first_line = 1);
        }
        int last_line = (line_no + ERROR_CONTEXT);
        int gutter_width = count_digits(last_line);
        int n = first_line;
        while((n <= last_line))
        {
            string ctx_line = get_line(src, n);
            if ((ctx_line.ptr == 0))
            {
                break;
            }
            int digits = count_digits(n);
            int pad = (gutter_width - digits);
            int j = 0;
            while((j < pad))
            {
                sb_push(&sb, 32);
                (j = (j + 1));
            }
            if (on)
            {
                if ((n == line_no))
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1180);
                }
            }
            sb_push_int(&sb, n);
            if (on)
            {
                if ((n == line_no))
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1181);
                }
            }
            sb_push_str(&sb, s1182);
            if ((n == line_no))
            {
                int ctx_len = ctx_line.length;
                sb_push_range(&sb, ctx_line, 0, start);
                if (on)
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1183);
                }
                sb_push_range(&sb, ctx_line, start, end);
                if (on)
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1184);
                }
                sb_push_range(&sb, ctx_line, end, ctx_len);
            }
            else
            {
                int ctx_len2 = ctx_line.length;
                sb_push_range(&sb, ctx_line, 0, ctx_len2);
            }
            sb_push(&sb, 10);
            (n = (n + 1));
        }
        string out = sb_to_string(&sb);
        print((__lace_variadic_print[]){(__lace_variadic_print){._tag = 0, ._0 = out}}, 1);
        sb_free(&sb);
    }
void report_error(Token* token, string msg)
    {
        string token_str = token->tok;
        report_error_at(token->filename, token->y, token->x, token_str.length, msg);
    }
void compile_error(Token* token, string msg, string file, int line)
    {
        if (DEBUG_MODE)
        {
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s1185}, (__lace_variadic_println){._tag = 3, ._3 = line}, (__lace_variadic_println){._tag = 0, ._0 = s1186}, (__lace_variadic_println){._tag = 0, ._0 = msg}}, 5);
        }
        string token_str = token->tok;
        report_error_at(token->filename, token->y, token->x, token_str.length, msg);
        exit(1);
    }
void print_usage(int i)
    {
        string PROGRAM_NAME = s1187;
        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s1188}, (__lace_variadic_println){._tag = 0, ._0 = PROGRAM_NAME}, (__lace_variadic_println){._tag = 0, ._0 = s1189}}, 3);
    }
void _lace_main(int argc, char** argv)    {
        string out_name = s1190;
        string filename = s1191;
        string* search_dirs = array_new(string);
        int i = 1;
        while((i < argc))
        {
            string arg = (string){strlen(argv[i]),argv[i]};
            if (strcmp(arg, s1192))
            {
                (i = (i + 1));
                if ((i >= argc))
                {
                    print_usage(0);
                    exit(1);
                }
                (out_name = (string){strlen(argv[i]),argv[i]});
            }
            else
if (strcmp(arg, s1193))
            {
                (i = (i + 1));
                if ((i >= argc))
                {
                    print_usage(0);
                    exit(1);
                }
                string dir = (string){strlen(argv[i]),argv[i]};
                array_append((search_dirs), (dir));
            }
            else
if (((arg.length > 0) && (arg.ptr[0] == 45)))
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s1194}, (__lace_variadic_println){._tag = 0, ._0 = arg}}, 2);
                print_usage(0);
                exit(1);
            }
            else
            {
                if ((filename.length > 0))
                {
                    println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s1195}, (__lace_variadic_println){._tag = 0, ._0 = arg}}, 2);
                    print_usage(0);
                    exit(1);
                }
                (filename = arg);
            }
            (i = (i + 1));
        }
        unsigned char* env_ptr = getenv(s1196.ptr);
        if ((env_ptr != 0))
        {
            int env_len = strlen(env_ptr);
            string env_str = (string){env_len,env_ptr};
            int start = 0;
            for(int pos = 0;
(pos <= env_len);(pos = (pos + 1)))
            {
                if (((pos == env_len) || (env_str.ptr[pos] == 58)))
                {
                    if ((pos > start))
                    {
                        string env_dir = (string){(pos - start),(env_str.ptr + start)};
                        array_append((search_dirs), (env_dir));
                    }
                    (start = (pos + 1));
                }
            }
        }
        if ((filename.length == 0))
        {
            print_usage(0);
            exit(1);
        }
        Token* expanded = load_program_tokens(filename, search_dirs);
        Ast ast = ast_start(expanded);
        start_analysis(&ast);
        codegen_start(&ast, out_name);
        array_free(search_dirs);
        array_free(expanded);
    }
