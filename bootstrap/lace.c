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
typedef struct State State;
typedef struct Error Error;
typedef struct Concrete_Type Concrete_Type;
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
struct State {
    Token** call_stack;
    Ast* ast;
    Token* generic_in_progress;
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
void compile(int _x);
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
void walk_statement(Generator* g, Statement* s);
void walk_block(Generator* g, Block_Node* block, bool skip_braces);
void codegen_start(Ast* ast);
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
static string s358 = {27, (char[27]){109, 97, 108, 102, 111, 114, 109, 101, 100, 32, 105, 110, 99, 108, 117, 100, 101, 32, 100, 105, 114, 101, 99, 116, 105, 118, 101}};
static string s359 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s360 = {26, (char[26]){101, 120, 112, 101, 99, 116, 101, 100, 32, 39, 59, 39, 32, 97, 102, 116, 101, 114, 32, 105, 110, 99, 108, 117, 100, 101}};
static string s361 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s362 = {13, (char[13]){117, 110, 115, 105, 103, 110, 101, 100, 32, 99, 104, 97, 114}};
static string s363 = {14, (char[14]){117, 110, 115, 105, 103, 110, 101, 100, 32, 115, 104, 111, 114, 116}};
static string s364 = {12, (char[12]){117, 110, 115, 105, 103, 110, 101, 100, 32, 105, 110, 116}};
static string s365 = {13, (char[13]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103}};
static string s366 = {4, (char[4]){99, 104, 97, 114}};
static string s367 = {5, (char[5]){115, 104, 111, 114, 116}};
static string s368 = {3, (char[3]){105, 110, 116}};
static string s369 = {4, (char[4]){108, 111, 110, 103}};
static string s370 = {4, (char[4]){98, 111, 111, 108}};
static string s371 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s372 = {9, (char[9]){118, 111, 105, 100, 95, 112, 116, 114, 95}};
static string s373 = {5, (char[5]){118, 111, 105, 100, 42}};
static string s374 = {13, (char[13]){85, 78, 75, 78, 79, 87, 78, 32, 84, 89, 80, 69, 32}};
static string s375 = {14, (char[14]){85, 110, 104, 97, 110, 100, 108, 101, 100, 32, 84, 89, 80, 69}};
static string s376 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s377 = {5, (char[5]){95, 112, 116, 114, 95}};
static string s378 = {1, (char[1]){42}};
static string s379 = {4, (char[4]){118, 111, 105, 100}};
static string s380 = {6, (char[6]){95, 100, 97, 114, 114, 95}};
static string s381 = {24, (char[24]){103, 101, 116, 95, 99, 95, 116, 121, 112, 101, 32, 40, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 41}};
static string s382 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s383 = {29, (char[29]){103, 101, 116, 95, 99, 95, 116, 121, 112, 101, 32, 40, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 41}};
static string s384 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s385 = {45, (char[45]){97, 110, 32, 117, 110, 114, 101, 115, 111, 108, 118, 101, 100, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 114, 101, 97, 99, 104, 101, 100, 32, 103, 101, 116, 95, 99, 95, 116, 121, 112, 101}};
static string s386 = {8, (char[8]){97, 115, 116, 46, 108, 97, 99, 101}};
static string s387 = {19, (char[19]){85, 110, 107, 110, 111, 119, 110, 32, 116, 121, 112, 101, 32, 110, 97, 109, 101, 32, 39}};
static string s388 = {1, (char[1]){39}};
static string s389 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s390 = {6, (char[6]){112, 114, 105, 110, 116, 102}};
static string s391 = {6, (char[6]){99, 97, 108, 108, 111, 99}};
static string s392 = {6, (char[6]){109, 97, 108, 108, 111, 99}};
static string s393 = {6, (char[6]){115, 105, 122, 101, 111, 102}};
static string s394 = {7, (char[7]){115, 112, 114, 105, 110, 116, 102}};
static string s395 = {12, (char[12]){97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100}};
static string s396 = {10, (char[10]){97, 114, 114, 97, 121, 95, 102, 114, 101, 101}};
static string s397 = {12, (char[12]){97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101}};
static string s398 = {12, (char[12]){97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116}};
static string s399 = {9, (char[9]){97, 114, 114, 97, 121, 95, 110, 101, 119}};
static string s400 = {10, (char[10]){97, 114, 114, 97, 121, 95, 115, 105, 122, 101}};
static string s401 = {15, (char[15]){97, 114, 114, 97, 121, 95, 116, 121, 112, 101, 95, 115, 105, 122, 101}};
static string s402 = {56, (char[56]){72, 97, 110, 100, 108, 101, 32, 111, 116, 104, 101, 114, 32, 116, 121, 112, 101, 115, 32, 40, 109, 97, 121, 98, 101, 63, 41, 40, 116, 104, 105, 115, 32, 99, 111, 117, 108, 100, 32, 97, 108, 115, 111, 32, 98, 101, 32, 97, 110, 32, 101, 114, 114, 111, 114, 41}};
static string s403 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s404 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s405 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s406 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s407 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s408 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s409 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s410 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s411 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s412 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s413 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s414 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s415 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s416 = {46, (char[46]){67, 97, 110, 110, 111, 116, 32, 117, 115, 101, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 116, 105, 97, 108, 105, 122, 97, 116, 105, 111, 110}};
static string s417 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s418 = {68, (char[68]){84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 97, 115, 32, 97, 112, 112, 101, 97, 114, 101, 100, 32, 119, 105, 116, 104, 111, 117, 116, 32, 98, 101, 105, 110, 103, 32, 114, 101, 115, 111, 108, 118, 101, 100, 44, 32, 115, 111, 109, 101, 116, 104, 105, 110, 103, 32, 105, 115, 32, 119, 114, 111, 110, 103}};
static string s419 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s420 = {80, (char[80]){84, 104, 101, 32, 115, 116, 114, 117, 99, 116, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 98, 101, 32, 109, 97, 114, 107, 101, 100, 32, 97, 115, 32, 97, 32, 99, 104, 111, 105, 99, 101, 32, 98, 101, 102, 111, 114, 101, 32, 101, 110, 116, 101, 114, 105, 110, 103, 32, 116, 104, 105, 115, 32, 112, 114, 111, 99, 101, 100, 117, 114, 101}};
static string s421 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s422 = {48, (char[48]){67, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 104, 97, 118, 101, 32, 111, 110, 108, 121, 32, 111, 110, 101, 32, 118, 97, 108, 117, 101}};
static string s423 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s424 = {73, (char[73]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 116, 121, 112, 101, 32, 115, 112, 101, 99, 105, 102, 105, 101, 100, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110}};
static string s425 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s426 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s427 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s428 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s429 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s430 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s431 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s432 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s433 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s434 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s435 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s436 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s437 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s438 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s439 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s440 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s441 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s442 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s443 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s444 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s445 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s446 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s447 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s448 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s449 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s450 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s451 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s452 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s453 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s454 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s455 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s456 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s457 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s458 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110}};
static string s459 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s460 = {26, (char[26]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114}};
static string s461 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s462 = {24, (char[24]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121}};
static string s463 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s464 = {32, (char[32]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121}};
static string s465 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s466 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s467 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s468 = {30, (char[30]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s469 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s470 = {25, (char[25]){78, 111, 116, 32, 101, 120, 112, 101, 99, 116, 105, 110, 103, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109}};
static string s471 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s472 = {18, (char[18]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 85, 110, 107, 110, 111, 119, 110}};
static string s473 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s474 = {41, (char[41]){84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 105, 110, 32, 99, 104, 101, 99, 107, 95, 116, 121, 112, 101, 115}};
static string s475 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s476 = {29, (char[29]){117, 110, 104, 97, 110, 100, 108, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 104, 101, 99, 107, 95, 116, 121, 112, 101, 115}};
static string s477 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s478 = {40, (char[40]){67, 97, 110, 110, 111, 116, 32, 112, 114, 111, 118, 105, 100, 101, 32, 97, 32, 110, 117, 108, 108, 32, 97, 114, 114, 97, 121, 32, 116, 111, 32, 97, 114, 114, 97, 121, 95, 103, 101, 116}};
static string s479 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s480 = {27, (char[27]){105, 110, 118, 97, 108, 105, 100, 32, 105, 110, 100, 101, 120, 32, 102, 111, 114, 32, 97, 114, 114, 97, 121, 95, 103, 101, 116}};
static string s481 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s482 = {0, (char[0]){}};
static string s483 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s484 = {0, (char[0]){}};
static string s485 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s486 = {0, (char[0]){}};
static string s487 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s488 = {0, (char[0]){}};
static string s489 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s490 = {0, (char[0]){}};
static string s491 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s492 = {0, (char[0]){}};
static string s493 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s494 = {0, (char[0]){}};
static string s495 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s496 = {0, (char[0]){}};
static string s497 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s498 = {0, (char[0]){}};
static string s499 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s500 = {0, (char[0]){}};
static string s501 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s502 = {0, (char[0]){}};
static string s503 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s504 = {0, (char[0]){}};
static string s505 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s506 = {0, (char[0]){}};
static string s507 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s508 = {38, (char[38]){67, 97, 110, 32, 111, 110, 108, 121, 32, 115, 117, 112, 112, 108, 121, 32, 103, 101, 110, 101, 114, 105, 99, 32, 102, 117, 110, 99, 116, 105, 111, 110, 115, 32, 104, 101, 114, 101}};
static string s509 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s510 = {0, (char[0]){}};
static string s511 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s512 = {0, (char[0]){}};
static string s513 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s514 = {0, (char[0]){}};
static string s515 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s516 = {0, (char[0]){}};
static string s517 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s518 = {0, (char[0]){}};
static string s519 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s520 = {0, (char[0]){}};
static string s521 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s522 = {0, (char[0]){}};
static string s523 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s524 = {0, (char[0]){}};
static string s525 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s526 = {0, (char[0]){}};
static string s527 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s528 = {0, (char[0]){}};
static string s529 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s530 = {0, (char[0]){}};
static string s531 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s532 = {0, (char[0]){}};
static string s533 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s534 = {0, (char[0]){}};
static string s535 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s536 = {0, (char[0]){}};
static string s537 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s538 = {0, (char[0]){}};
static string s539 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s540 = {0, (char[0]){}};
static string s541 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s542 = {69, (char[69]){84, 79, 68, 79, 58, 32, 78, 101, 101, 100, 32, 116, 111, 32, 115, 111, 114, 116, 32, 111, 117, 116, 32, 103, 101, 110, 101, 114, 105, 99, 115, 32, 119, 104, 101, 110, 32, 116, 104, 101, 32, 112, 114, 111, 99, 32, 100, 101, 99, 108, 32, 104, 97, 115, 32, 100, 101, 102, 97, 117, 108, 116, 32, 118, 97, 108, 117, 101, 115}};
static string s543 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s544 = {0, (char[0]){}};
static string s545 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s546 = {37, (char[37]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 105, 110, 102, 101, 114, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116}};
static string s547 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s548 = {1, (char[1]){95}};
static string s549 = {1, (char[1]){95}};
static string s550 = {0, (char[0]){}};
static string s551 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s552 = {0, (char[0]){}};
static string s553 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s554 = {0, (char[0]){}};
static string s555 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s556 = {0, (char[0]){}};
static string s557 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s558 = {0, (char[0]){}};
static string s559 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s560 = {51, (char[51]){116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 32, 109, 117, 115, 116, 32, 97, 108, 114, 101, 97, 100, 121, 32, 98, 101, 32, 114, 101, 115, 111, 108, 118, 101, 100, 32, 98, 121, 32, 116, 104, 105, 115, 32, 112, 111, 105, 110, 116}};
static string s561 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s562 = {0, (char[0]){}};
static string s563 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s564 = {0, (char[0]){}};
static string s565 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s566 = {0, (char[0]){}};
static string s567 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s568 = {0, (char[0]){}};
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
static string s584 = {40, (char[40]){83, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 99, 97, 108, 108, 101, 100, 32, 119, 105, 116, 104, 32, 110, 111, 110, 32, 80, 114, 111, 99, 32, 116, 121, 112, 101, 115}};
static string s585 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s586 = {6, (char[6]){108, 101, 110, 103, 116, 104}};
static string s587 = {3, (char[3]){112, 116, 114}};
static string s588 = {4, (char[4]){116, 114, 117, 101}};
static string s589 = {5, (char[5]){102, 97, 108, 115, 101}};
static string s590 = {34, (char[34]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 112, 114, 111, 99, 32, 40, 108, 111, 111, 107, 117, 112, 95, 110, 97, 109, 101, 41, 10}};
static string s591 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s592 = {48, (char[48]){84, 111, 111, 32, 102, 101, 119, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s593 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s594 = {49, (char[49]){84, 111, 111, 32, 109, 97, 110, 121, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s595 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s596 = {36, (char[36]){71, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s597 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s598 = {42, (char[42]){116, 111, 111, 32, 109, 97, 110, 121, 32, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 115, 116, 114, 117, 99, 116, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114}};
static string s599 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s600 = {22, (char[22]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 112, 111, 105, 110, 116, 101, 114, 115}};
static string s601 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s602 = {18, (char[18]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 112, 114, 111, 99}};
static string s603 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s604 = {19, (char[19]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 97, 114, 114, 97, 121}};
static string s605 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s606 = {28, (char[28]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 100, 121, 110, 97, 109, 105, 99, 32, 97, 114, 114, 97, 121, 115}};
static string s607 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s608 = {20, (char[20]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 99, 104, 111, 105, 99, 101}};
static string s609 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s610 = {27, (char[27]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108}};
static string s611 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s612 = {20, (char[20]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 102, 111, 114, 32, 99, 117, 115, 116, 111, 109}};
static string s613 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s614 = {23, (char[23]){85, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110}};
static string s615 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s616 = {69, (char[69]){67, 117, 115, 116, 111, 109, 32, 84, 121, 112, 101, 32, 68, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 115, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 102, 111, 117, 110, 100, 32, 105, 110, 32, 118, 97, 114, 105, 97, 98, 108, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 115}};
static string s617 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s618 = {36, (char[36]){71, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101, 32, 114, 101, 113, 117, 105, 114, 101, 115, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s619 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s620 = {21, (char[21]){84, 121, 112, 101, 32, 105, 110, 102, 101, 114, 101, 110, 99, 101, 32, 102, 97, 105, 108, 101, 100}};
static string s621 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s622 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s623 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s624 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s625 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s626 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s627 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s628 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s629 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s630 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s631 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s632 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s633 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s634 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s635 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s636 = {16, (char[16]){117, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 104, 101, 114, 101}};
static string s637 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s638 = {73, (char[73]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32}};
static string s639 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s640 = {73, (char[73]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32}};
static string s641 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s642 = {70, (char[70]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32}};
static string s643 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s644 = {71, (char[71]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32}};
static string s645 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s646 = {79, (char[79]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32}};
static string s647 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s648 = {72, (char[72]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 32}};
static string s649 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s650 = {77, (char[77]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 32}};
static string s651 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s652 = {72, (char[72]){70, 85, 78, 67, 84, 73, 79, 78, 32, 39, 103, 101, 116, 95, 116, 121, 112, 101, 95, 117, 110, 107, 110, 111, 119, 110, 95, 105, 110, 110, 101, 114, 39, 32, 78, 79, 84, 32, 77, 69, 65, 78, 84, 32, 84, 79, 32, 66, 69, 32, 85, 83, 69, 68, 32, 87, 73, 84, 72, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 32}};
static string s653 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s654 = {56, (char[56]){116, 121, 112, 101, 32, 105, 110, 32, 109, 97, 116, 99, 104, 32, 115, 117, 98, 106, 101, 99, 116, 32, 104, 97, 115, 32, 110, 111, 116, 32, 98, 101, 101, 110, 32, 114, 101, 115, 111, 108, 118, 101, 100, 32, 115, 117, 99, 99, 101, 115, 115, 102, 117, 108, 108, 121}};
static string s655 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s656 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s657 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s658 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s659 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s660 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s661 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s662 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s663 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s664 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s665 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s666 = {21, (char[21]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 104, 111, 105, 99, 101}};
static string s667 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s668 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s669 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s670 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s671 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s672 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s673 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s674 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s675 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s676 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s677 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s678 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s679 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s680 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s681 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s682 = {51, (char[51]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 32, 40, 110, 111, 116, 32, 97, 32, 116, 121, 112, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 41}};
static string s683 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s684 = {51, (char[51]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 32, 40, 110, 111, 116, 32, 97, 32, 116, 121, 112, 101, 32, 100, 101, 99, 108, 97, 114, 97, 116, 105, 111, 110, 41}};
static string s685 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s686 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s687 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s688 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 104, 101, 114, 101}};
static string s689 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s690 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 111, 105, 110, 116, 101, 114, 32, 104, 101, 114, 101}};
static string s691 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s692 = {25, (char[25]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 104, 101, 114, 101}};
static string s693 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s694 = {26, (char[26]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s695 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s696 = {34, (char[34]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 104, 101, 114, 101}};
static string s697 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s698 = {21, (char[21]){84, 121, 112, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 97, 32, 99, 104, 111, 105, 99, 101}};
static string s699 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s700 = {27, (char[27]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 32, 104, 101, 114, 101}};
static string s701 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s702 = {28, (char[28]){67, 97, 110, 110, 111, 116, 32, 103, 101, 116, 32, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 32, 104, 101, 114, 101}};
static string s703 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s704 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s705 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s706 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s707 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s708 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s709 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s710 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s711 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s712 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s713 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s714 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s715 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s716 = {79, (char[79]){84, 121, 112, 101, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 115, 116, 111, 114, 101, 100, 32, 105, 110, 32, 116, 104, 101, 32, 97, 115, 116, 46, 116, 121, 112, 101, 115, 32, 97, 114, 114, 97, 121, 32, 97, 115, 32, 105, 116, 115, 32, 110, 111, 116, 32, 97, 32, 117, 115, 101, 114, 32, 100, 101, 102, 105, 110, 101, 100, 32, 116, 121, 112, 101}};
static string s717 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s718 = {11, (char[11]){95, 95, 66, 85, 73, 76, 84, 73, 78, 95, 95}};
static string s719 = {27, (char[27]){85, 110, 100, 101, 102, 105, 110, 101, 100, 32, 84, 121, 112, 101, 32, 105, 110, 32, 77, 97, 116, 99, 104, 32, 97, 114, 109}};
static string s720 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s721 = {27, (char[27]){85, 110, 100, 101, 102, 105, 110, 101, 100, 32, 84, 121, 112, 101, 32, 105, 110, 32, 77, 97, 116, 99, 104, 32, 97, 114, 109}};
static string s722 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s723 = {53, (char[53]){82, 101, 115, 101, 114, 118, 101, 95, 83, 116, 97, 116, 101, 109, 101, 110, 116, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 112, 114, 101, 115, 101, 110, 116, 32, 105, 110, 32, 97, 32, 102, 111, 114, 32, 105, 110, 105, 116}};
static string s724 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s725 = {44, (char[44]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 66, 117, 105, 108, 116, 105, 110, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s726 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s727 = {41, (char[41]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 80, 114, 111, 99, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s728 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s729 = {42, (char[42]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 65, 114, 114, 97, 121, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s730 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s731 = {50, (char[50]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 68, 121, 110, 97, 109, 105, 99, 95, 65, 114, 114, 97, 121, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s732 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s733 = {43, (char[43]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s734 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s735 = {48, (char[48]){67, 97, 110, 110, 111, 116, 32, 112, 117, 116, 32, 84, 121, 112, 101, 95, 67, 117, 115, 116, 111, 109, 95, 68, 101, 99, 108, 32, 105, 110, 32, 97, 32, 109, 97, 116, 99, 104, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116}};
static string s736 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s737 = {0, (char[0]){}};
static string s738 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s739 = {0, (char[0]){}};
static string s740 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s741 = {58, (char[58]){77, 97, 116, 99, 104, 32, 97, 114, 109, 32, 100, 111, 101, 115, 32, 110, 111, 116, 32, 110, 97, 109, 101, 32, 97, 32, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s742 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s743 = {52, (char[52]){77, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 101, 120, 104, 97, 117, 115, 116, 105, 118, 101, 32, 102, 111, 114, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115}};
static string s744 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s745 = {42, (char[42]){109, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 100, 111, 32, 110, 111, 116, 32, 109, 97, 116, 99, 104, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 102, 105, 101, 108, 100, 115}};
static string s746 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s747 = {84, (char[84]){77, 97, 116, 99, 104, 32, 97, 114, 109, 115, 32, 97, 114, 101, 32, 110, 111, 116, 32, 101, 120, 104, 97, 117, 115, 116, 105, 118, 101, 44, 32, 110, 101, 101, 100, 115, 32, 116, 111, 32, 99, 111, 118, 101, 114, 32, 97, 108, 108, 32, 97, 114, 109, 115, 32, 111, 102, 32, 116, 104, 101, 32, 117, 110, 100, 101, 114, 108, 121, 105, 110, 103, 32, 67, 104, 111, 105, 99, 101, 32, 84, 121, 112, 101}};
static string s748 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s749 = {39, (char[39]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 97, 114, 109, 32, 105, 110, 32, 99, 104, 111, 105, 99, 101, 32, 100, 101, 102, 105, 110, 105, 116, 105, 111, 110}};
static string s750 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s751 = {34, (char[34]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 102, 105, 110, 100, 32, 112, 114, 111, 99, 32, 40, 108, 111, 111, 107, 117, 112, 95, 110, 97, 109, 101, 41, 10}};
static string s752 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s753 = {2, (char[2]){46, 47}};
static string s754 = {1, (char[1]){58}};
static string s755 = {1, (char[1]){58}};
static string s756 = {28, (char[28]){58, 32, 87, 65, 82, 78, 73, 78, 71, 58, 32, 114, 101, 115, 117, 108, 116, 32, 102, 111, 114, 32, 99, 97, 108, 108, 32, 39}};
static string s757 = {13, (char[13]){39, 32, 105, 115, 32, 110, 111, 116, 32, 117, 115, 101, 100}};
static string s758 = {79, (char[79]){82, 101, 115, 101, 114, 118, 101, 95, 83, 116, 97, 116, 101, 109, 101, 110, 116, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 112, 114, 101, 115, 101, 110, 116, 32, 105, 110, 32, 116, 104, 101, 32, 98, 108, 111, 99, 107, 110, 111, 100, 101, 32, 100, 117, 114, 105, 110, 103, 32, 115, 116, 97, 116, 105, 99, 32, 97, 110, 97, 108, 121, 115, 105, 115}};
static string s759 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s760 = {0, (char[0]){}};
static string s761 = {0, (char[0]){}};
static string s762 = {2, (char[2]){117, 56}};
static string s763 = {3, (char[3]){117, 49, 54}};
static string s764 = {3, (char[3]){117, 51, 50}};
static string s765 = {3, (char[3]){117, 54, 52}};
static string s766 = {2, (char[2]){105, 56}};
static string s767 = {3, (char[3]){105, 49, 54}};
static string s768 = {3, (char[3]){105, 51, 50}};
static string s769 = {3, (char[3]){105, 54, 52}};
static string s770 = {4, (char[4]){98, 111, 111, 108}};
static string s771 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s772 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s773 = {2, (char[2]){117, 56}};
static string s774 = {3, (char[3]){117, 49, 54}};
static string s775 = {3, (char[3]){117, 51, 50}};
static string s776 = {3, (char[3]){117, 54, 52}};
static string s777 = {2, (char[2]){105, 56}};
static string s778 = {3, (char[3]){105, 49, 54}};
static string s779 = {3, (char[3]){105, 51, 50}};
static string s780 = {3, (char[3]){105, 54, 52}};
static string s781 = {4, (char[4]){98, 111, 111, 108}};
static string s782 = {6, (char[6]){115, 116, 114, 105, 110, 103}};
static string s783 = {8, (char[8]){118, 111, 105, 100, 95, 112, 116, 114}};
static string s784 = {34, (char[34]){85, 110, 115, 117, 112, 112, 111, 114, 116, 101, 100, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s785 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s786 = {9, (char[9]){103, 101, 110, 101, 114, 97, 116, 101, 100}};
static string s787 = {26, (char[26]){118, 97, 114, 105, 97, 100, 105, 99, 32, 112, 114, 111, 99, 32, 116, 121, 112, 101, 32, 109, 105, 115, 115, 105, 110, 103}};
static string s788 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s789 = {57, (char[57]){84, 111, 111, 32, 102, 101, 119, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 112, 114, 111, 118, 105, 100, 101, 100, 32, 105, 110, 32, 116, 104, 105, 115, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 102, 117, 110, 99, 116, 105, 111, 110, 32, 99, 97, 108, 108}};
static string s790 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s791 = {38, (char[38]){118, 97, 114, 105, 97, 100, 105, 99, 32, 103, 101, 110, 101, 114, 97, 116, 101, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 109, 105, 115, 115, 105, 110, 103}};
static string s792 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s793 = {38, (char[38]){67, 111, 117, 108, 100, 32, 110, 111, 116, 32, 105, 110, 102, 101, 114, 32, 118, 97, 114, 105, 97, 100, 105, 99, 32, 97, 114, 103, 117, 109, 101, 110, 116, 32, 116, 121, 112, 101}};
static string s794 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s795 = {20, (char[20]){85, 110, 107, 110, 111, 119, 110, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101}};
static string s796 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s797 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s798 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s799 = {47, (char[47]){87, 114, 111, 110, 103, 32, 110, 117, 109, 98, 101, 114, 32, 111, 102, 32, 116, 121, 112, 101, 32, 97, 114, 103, 117, 109, 101, 110, 116, 115, 32, 102, 111, 114, 32, 103, 101, 110, 101, 114, 105, 99, 32, 116, 121, 112, 101}};
static string s800 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s801 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s802 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s803 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s804 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s805 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s806 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s807 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s808 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s809 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s810 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s811 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s812 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s813 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s814 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s815 = {19, (char[19]){84, 121, 112, 101, 32, 105, 115, 32, 110, 111, 116, 32, 103, 101, 110, 101, 114, 105, 99}};
static string s816 = {20, (char[20]){115, 116, 97, 116, 105, 99, 95, 97, 110, 97, 108, 121, 115, 105, 115, 46, 108, 97, 99, 101}};
static string s817 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s818 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s819 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s820 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s821 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s822 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s823 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s824 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s825 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s826 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s827 = {61, (char[61]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115}};
static string s828 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s829 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32}};
static string s830 = {2, (char[2]){59, 10}};
static string s831 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s832 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s833 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32}};
static string s834 = {2, (char[2]){59, 10}};
static string s835 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s836 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s837 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s838 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s839 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s840 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s841 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s842 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s843 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s844 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s845 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s846 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s847 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s848 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s849 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s850 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s851 = {7, (char[7]){115, 116, 114, 117, 99, 116, 32}};
static string s852 = {3, (char[3]){32, 123, 10}};
static string s853 = {10, (char[10]){105, 110, 116, 32, 95, 116, 97, 103, 59, 10}};
static string s854 = {8, (char[8]){117, 110, 105, 111, 110, 32, 123, 10}};
static string s855 = {2, (char[2]){32, 95}};
static string s856 = {2, (char[2]){59, 10}};
static string s857 = {3, (char[3]){125, 59, 10}};
static string s858 = {3, (char[3]){125, 59, 10}};
static string s859 = {56, (char[56]){78, 101, 101, 100, 32, 116, 111, 32, 116, 104, 105, 110, 107, 32, 109, 111, 114, 101, 32, 97, 98, 111, 117, 116, 32, 104, 111, 119, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 115, 32, 119, 111, 114, 107, 32, 102, 111, 114, 32, 115, 116, 114, 117, 99, 116, 115}};
static string s860 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s861 = {7, (char[7]){115, 116, 114, 117, 99, 116, 32}};
static string s862 = {3, (char[3]){32, 123, 10}};
static string s863 = {2, (char[2]){59, 10}};
static string s864 = {3, (char[3]){125, 59, 10}};
static string s865 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s866 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s867 = {85, (char[85]){117, 110, 101, 120, 112, 101, 99, 116, 101, 100, 32, 116, 121, 112, 101, 32, 105, 110, 32, 99, 111, 100, 101, 32, 103, 101, 110, 101, 114, 97, 116, 105, 111, 110, 44, 32, 111, 110, 108, 121, 32, 99, 117, 115, 116, 111, 109, 32, 116, 121, 112, 101, 115, 32, 97, 110, 100, 32, 99, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 101, 114, 101}};
static string s868 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s869 = {15, (char[15]){116, 121, 112, 101, 100, 101, 102, 32, 101, 110, 117, 109, 32, 123, 10}};
static string s870 = {14, (char[14]){32, 32, 32, 102, 97, 108, 115, 101, 32, 61, 32, 48, 44, 10}};
static string s871 = {12, (char[12]){32, 32, 32, 116, 114, 117, 101, 32, 61, 32, 49, 10}};
static string s872 = {10, (char[10]){125, 32, 95, 95, 66, 111, 111, 108, 59, 10}};
static string s873 = {15, (char[15]){35, 100, 101, 102, 105, 110, 101, 32, 78, 85, 76, 76, 32, 48, 10}};
static string s874 = {20, (char[20]){35, 100, 101, 102, 105, 110, 101, 32, 98, 111, 111, 108, 32, 95, 95, 66, 111, 111, 108, 10}};
static string s875 = {20, (char[20]){35, 100, 101, 102, 105, 110, 101, 32, 102, 97, 108, 115, 101, 32, 102, 97, 108, 115, 101, 10}};
static string s876 = {18, (char[18]){35, 100, 101, 102, 105, 110, 101, 32, 116, 114, 117, 101, 32, 116, 114, 117, 101, 10}};
static string s877 = {41, (char[41]){101, 120, 116, 101, 114, 110, 32, 105, 110, 116, 32, 112, 114, 105, 110, 116, 102, 40, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 109, 116, 44, 32, 46, 46, 46, 41, 59, 10}};
static string s878 = {56, (char[56]){101, 120, 116, 101, 114, 110, 32, 105, 110, 116, 32, 115, 112, 114, 105, 110, 116, 102, 40, 99, 104, 97, 114, 42, 32, 115, 116, 114, 44, 32, 99, 111, 110, 115, 116, 32, 99, 104, 97, 114, 42, 32, 102, 111, 114, 109, 97, 116, 44, 32, 46, 46, 46, 41, 59, 10}};
static string s879 = {15, (char[15]){118, 111, 105, 100, 32, 95, 115, 116, 97, 114, 116, 40, 41, 59, 10}};
static string s880 = {4, (char[4]){109, 97, 105, 110}};
static string s881 = {16, (char[16]){118, 111, 105, 100, 32, 95, 108, 97, 99, 101, 95, 109, 97, 105, 110, 40}};
static string s882 = {12, (char[12]){9, 95, 108, 97, 99, 101, 95, 109, 97, 105, 110, 40}};
static string s883 = {4, (char[4]){97, 114, 103, 118}};
static string s884 = {6, (char[6]){99, 104, 97, 114, 42, 42}};
static string s885 = {2, (char[2]){44, 32}};
static string s886 = {2, (char[2]){44, 32}};
static string s887 = {3, (char[3]){41, 59, 10}};
static string s888 = {2, (char[2]){59, 10}};
static string s889 = {5, (char[5]){118, 111, 105, 100, 32}};
static string s890 = {2, (char[2]){44, 32}};
static string s891 = {2, (char[2]){44, 32}};
static string s892 = {2, (char[2]){42, 32}};
static string s893 = {19, (char[19]){44, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s894 = {3, (char[3]){41, 59, 10}};
static string s895 = {14, (char[14]){115, 116, 97, 116, 105, 99, 32, 115, 116, 114, 105, 110, 103, 32}};
static string s896 = {4, (char[4]){32, 61, 32, 123}};
static string s897 = {8, (char[8]){44, 32, 40, 99, 104, 97, 114, 91}};
static string s898 = {3, (char[3]){93, 41, 123}};
static string s899 = {2, (char[2]){44, 32}};
static string s900 = {4, (char[4]){125, 125, 59, 10}};
static string s901 = {34, (char[34]){105, 110, 116, 32, 109, 97, 105, 110, 40, 105, 110, 116, 32, 97, 114, 103, 99, 44, 32, 99, 104, 97, 114, 42, 42, 32, 97, 114, 103, 118, 41, 32, 123, 10}};
static string s902 = {3, (char[3]){125, 10, 10}};
static string s903 = {2, (char[2]){99, 99}};
static string s904 = {8, (char[8]){45, 115, 116, 100, 61, 99, 57, 57}};
static string s905 = {12, (char[12]){45, 102, 110, 111, 45, 98, 117, 105, 108, 116, 105, 110}};
static string s906 = {5, (char[5]){45, 103, 103, 100, 98}};
static string s907 = {5, (char[5]){111, 117, 116, 46, 99}};
static string s908 = {2, (char[2]){45, 111}};
static string s909 = {3, (char[3]){111, 117, 116}};
static string s910 = {2, (char[2]){99, 99}};
static string s911 = {4, (char[4]){32, 32, 32, 32}};
static string s912 = {6, (char[6]){101, 120, 116, 101, 114, 110}};
static string s913 = {6, (char[6]){115, 116, 97, 116, 105, 99}};
static string s914 = {5, (char[5]){99, 111, 110, 115, 116}};
static string s915 = {65, (char[65]){85, 110, 107, 110, 111, 119, 110, 32, 97, 116, 116, 114, 105, 98, 117, 116, 101, 32, 115, 117, 112, 112, 108, 105, 101, 100, 32, 104, 101, 114, 101, 32, 40, 116, 104, 105, 115, 32, 115, 104, 111, 117, 108, 100, 32, 104, 97, 118, 101, 32, 102, 97, 105, 108, 101, 100, 32, 101, 97, 114, 108, 105, 101, 114, 41}};
static string s916 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s917 = {34, (char[34]){35, 100, 101, 102, 105, 110, 101, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 49, 48, 10}};
static string s918 = {17, (char[17]){116, 121, 112, 101, 100, 101, 102, 32, 115, 116, 114, 117, 99, 116, 32, 123, 10}};
static string s919 = {29, (char[29]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 10}};
static string s920 = {24, (char[24]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 115, 105, 122, 101, 59, 10}};
static string s921 = {28, (char[28]){32, 32, 32, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 99, 97, 112, 97, 99, 105, 116, 121, 59, 10}};
static string s922 = {17, (char[17]){32, 32, 32, 32, 99, 104, 97, 114, 32, 100, 97, 116, 97, 91, 93, 59, 10}};
static string s923 = {18, (char[18]){125, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 59, 10}};
static string s924 = {612, (char[612]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100, 40, 68, 65, 44, 32, 73, 84, 69, 77, 41, 32, 100, 111, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 73, 84, 69, 77, 41, 32, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 32, 61, 32, 40, 73, 84, 69, 77, 41, 59, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 59, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 62, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 41, 32, 123, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 61, 32, 48, 41, 32, 63, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 58, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 50, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 114, 101, 97, 108, 108, 111, 99, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 59, 32, 118, 111, 105, 100, 42, 42, 32, 116, 109, 112, 32, 61, 32, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 59, 32, 42, 116, 109, 112, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 32, 125, 32, 109, 101, 109, 99, 112, 121, 40, 40, 99, 104, 97, 114, 42, 41, 68, 65, 32, 43, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 44, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 43, 43, 59, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s925 = {812, (char[812]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116, 40, 68, 65, 44, 32, 73, 84, 69, 77, 44, 32, 73, 78, 68, 69, 88, 41, 32, 100, 111, 32, 123, 32, 95, 95, 116, 121, 112, 101, 111, 102, 95, 95, 40, 73, 84, 69, 77, 41, 32, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 32, 61, 32, 40, 73, 84, 69, 77, 41, 59, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 59, 32, 105, 102, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 62, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 41, 32, 123, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 61, 32, 48, 41, 32, 63, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 58, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 50, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 114, 101, 97, 108, 108, 111, 99, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 110, 101, 119, 95, 99, 97, 112, 97, 99, 105, 116, 121, 59, 32, 118, 111, 105, 100, 42, 42, 32, 116, 109, 112, 32, 61, 32, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 59, 32, 42, 116, 109, 112, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 32, 125, 32, 99, 104, 97, 114, 42, 32, 100, 97, 116, 97, 32, 61, 32, 40, 99, 104, 97, 114, 42, 41, 68, 65, 59, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 32, 102, 111, 114, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 105, 32, 61, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 59, 32, 105, 32, 62, 32, 73, 78, 68, 69, 88, 59, 32, 105, 45, 45, 41, 32, 123, 32, 109, 101, 109, 109, 111, 118, 101, 40, 100, 97, 116, 97, 32, 43, 32, 105, 32, 42, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 44, 32, 100, 97, 116, 97, 32, 43, 32, 40, 105, 32, 45, 32, 49, 41, 32, 42, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 44, 32, 105, 116, 101, 109, 95, 115, 105, 122, 101, 41, 59, 32, 125, 32, 109, 101, 109, 99, 112, 121, 40, 40, 99, 104, 97, 114, 42, 41, 68, 65, 32, 43, 32, 73, 78, 68, 69, 88, 32, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 44, 32, 38, 95, 95, 108, 97, 99, 101, 95, 105, 116, 101, 109, 44, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 43, 43, 59, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s926 = {52, (char[52]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 116, 121, 112, 101, 95, 115, 105, 122, 101, 40, 68, 65, 41, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 10}};
static string s927 = {189, (char[189]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 102, 111, 114, 101, 97, 99, 104, 40, 84, 89, 80, 69, 44, 32, 73, 84, 69, 77, 44, 32, 68, 65, 41, 32, 102, 111, 114, 32, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 97, 114, 114, 97, 121, 95, 105, 32, 61, 32, 48, 44, 32, 110, 101, 120, 116, 32, 61, 32, 49, 59, 32, 97, 114, 114, 97, 121, 95, 105, 32, 60, 32, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 41, 59, 32, 110, 101, 120, 116, 32, 61, 32, 33, 110, 101, 120, 116, 44, 32, 97, 114, 114, 97, 121, 95, 105, 43, 43, 41, 32, 102, 111, 114, 40, 84, 89, 80, 69, 32, 73, 84, 69, 77, 32, 61, 32, 68, 65, 91, 97, 114, 114, 97, 121, 95, 105, 93, 59, 32, 110, 101, 120, 116, 59, 32, 110, 101, 120, 116, 32, 61, 32, 33, 110, 101, 120, 116, 41, 10}};
static string s928 = {58, (char[58]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 84, 89, 80, 69, 41, 32, 40, 84, 89, 80, 69, 42, 41, 40, 95, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 115, 105, 122, 101, 111, 102, 40, 84, 89, 80, 69, 41, 41, 41, 10}};
static string s929 = {48, (char[48]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 68, 65, 41, 32, 95, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 41, 10}};
static string s930 = {64, (char[64]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 68, 65, 44, 32, 83, 73, 90, 69, 41, 32, 95, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 40, 118, 111, 105, 100, 42, 42, 41, 38, 68, 65, 44, 32, 83, 73, 90, 69, 41, 10}};
static string s931 = {101, (char[101]){35, 100, 101, 102, 105, 110, 101, 32, 97, 114, 114, 97, 121, 95, 102, 114, 101, 101, 40, 68, 65, 41, 32, 100, 111, 32, 123, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 68, 65, 41, 59, 32, 102, 114, 101, 101, 40, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 41, 59, 32, 125, 32, 119, 104, 105, 108, 101, 40, 48, 41, 59, 10}};
static string s932 = {42, (char[42]){118, 111, 105, 100, 42, 32, 95, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40, 117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 10}};
static string s933 = {2, (char[2]){123, 10}};
static string s934 = {117, (char[117]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 109, 101, 116, 97, 32, 61, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 32, 99, 97, 108, 108, 111, 99, 40, 49, 44, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 32, 43, 32, 65, 82, 82, 65, 89, 95, 73, 78, 73, 84, 73, 65, 76, 95, 67, 65, 80, 65, 67, 73, 84, 89, 32, 42, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 41, 59, 10}};
static string s935 = {33, (char[33]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 116, 121, 112, 101, 95, 115, 105, 122, 101, 32, 61, 32, 116, 121, 112, 101, 95, 115, 105, 122, 101, 59, 10}};
static string s936 = {20, (char[20]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 61, 32, 48, 59, 10}};
static string s937 = {24, (char[24]){32, 32, 32, 32, 109, 101, 116, 97, 45, 62, 99, 97, 112, 97, 99, 105, 116, 121, 32, 61, 32, 48, 59, 10}};
static string s938 = {23, (char[23]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 109, 101, 116, 97, 45, 62, 100, 97, 116, 97, 59, 10}};
static string s939 = {2, (char[2]){125, 10}};
static string s940 = {35, (char[35]){65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 118, 111, 105, 100, 42, 32, 100, 97, 41, 10}};
static string s941 = {2, (char[2]){123, 10}};
static string s942 = {66, (char[66]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 41, 40, 40, 99, 104, 97, 114, 42, 41, 100, 97, 32, 45, 32, 115, 105, 122, 101, 111, 102, 40, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 41, 41, 59, 10}};
static string s943 = {2, (char[2]){125, 10}};
static string s944 = {37, (char[37]){117, 110, 115, 105, 103, 110, 101, 100, 32, 108, 111, 110, 103, 32, 95, 97, 114, 114, 97, 121, 95, 115, 105, 122, 101, 40, 118, 111, 105, 100, 42, 42, 32, 100, 97, 41, 10}};
static string s945 = {2, (char[2]){123, 10}};
static string s946 = {48, (char[48]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 42, 100, 97, 41, 59, 10}};
static string s947 = {29, (char[29]){32, 32, 32, 32, 114, 101, 116, 117, 114, 110, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 59, 10}};
static string s948 = {2, (char[2]){125, 10}};
static string s949 = {51, (char[51]){118, 111, 105, 100, 32, 95, 97, 114, 114, 97, 121, 95, 114, 101, 115, 105, 122, 101, 40, 118, 111, 105, 100, 42, 42, 32, 100, 97, 44, 32, 117, 110, 115, 105, 103, 110, 101, 100, 32, 105, 110, 116, 32, 108, 101, 110, 103, 116, 104, 41, 10}};
static string s950 = {2, (char[2]){123, 10}};
static string s951 = {48, (char[48]){32, 32, 32, 32, 65, 114, 114, 97, 121, 95, 77, 101, 116, 97, 100, 97, 116, 97, 42, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 32, 61, 32, 103, 101, 116, 95, 109, 101, 116, 97, 40, 42, 100, 97, 41, 59, 10}};
static string s952 = {31, (char[31]){32, 32, 32, 32, 97, 114, 114, 97, 121, 95, 109, 101, 116, 97, 45, 62, 115, 105, 122, 101, 32, 61, 32, 108, 101, 110, 103, 116, 104, 59, 10}};
static string s953 = {2, (char[2]){125, 10}};
static string s954 = {4, (char[4]){109, 97, 105, 110}};
static string s955 = {5, (char[5]){118, 111, 105, 100, 32}};
static string s956 = {1, (char[1]){40}};
static string s957 = {2, (char[2]){44, 32}};
static string s958 = {2, (char[2]){44, 32}};
static string s959 = {2, (char[2]){42, 32}};
static string s960 = {19, (char[19]){44, 32, 105, 110, 116, 32, 95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s961 = {2, (char[2]){41, 10}};
static string s962 = {1, (char[1]){41}};
static string s963 = {2, (char[2]){59, 10}};
static string s964 = {1, (char[1]){48}};
static string s965 = {2, (char[2]){45, 62}};
static string s966 = {1, (char[1]){46}};
static string s967 = {2, (char[2]){45, 62}};
static string s968 = {1, (char[1]){46}};
static string s969 = {1, (char[1]){40}};
static string s970 = {3, (char[3]){32, 43, 32}};
static string s971 = {3, (char[3]){32, 45, 32}};
static string s972 = {3, (char[3]){32, 42, 32}};
static string s973 = {3, (char[3]){32, 47, 32}};
static string s974 = {3, (char[3]){32, 124, 32}};
static string s975 = {4, (char[4]){32, 124, 124, 32}};
static string s976 = {4, (char[4]){32, 38, 38, 32}};
static string s977 = {3, (char[3]){32, 62, 32}};
static string s978 = {4, (char[4]){32, 62, 61, 32}};
static string s979 = {3, (char[3]){32, 60, 32}};
static string s980 = {4, (char[4]){32, 60, 61, 32}};
static string s981 = {4, (char[4]){32, 61, 61, 32}};
static string s982 = {4, (char[4]){32, 33, 61, 32}};
static string s983 = {3, (char[3]){32, 38, 32}};
static string s984 = {3, (char[3]){32, 61, 32}};
static string s985 = {2, (char[2]){45, 62}};
static string s986 = {1, (char[1]){46}};
static string s987 = {42, (char[42]){65, 114, 114, 97, 121, 32, 105, 110, 100, 101, 120, 105, 110, 103, 32, 115, 104, 111, 117, 108, 100, 32, 98, 101, 32, 104, 97, 110, 100, 108, 101, 100, 32, 101, 108, 115, 101, 119, 104, 101, 114, 101}};
static string s988 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s989 = {41, (char[41]){85, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 111, 114, 32, 39, 33, 39, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 97, 112, 112, 101, 97, 114, 32, 104, 101, 114, 101}};
static string s990 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s991 = {41, (char[41]){85, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 111, 114, 32, 39, 38, 39, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 97, 112, 112, 101, 97, 114, 32, 104, 101, 114, 101}};
static string s992 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s993 = {4, (char[4]){32, 60, 60, 32}};
static string s994 = {4, (char[4]){32, 62, 62, 32}};
static string s995 = {3, (char[3]){32, 94, 32}};
static string s996 = {4, (char[4]){32, 43, 61, 32}};
static string s997 = {4, (char[4]){32, 45, 61, 32}};
static string s998 = {3, (char[3]){32, 37, 32}};
static string s999 = {36, (char[36]){79, 112, 101, 114, 97, 116, 111, 114, 32, 99, 111, 100, 101, 103, 101, 110, 32, 110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 121, 101, 116}};
static string s1000 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1001 = {1, (char[1]){41}};
static string s1002 = {10, (char[10]){97, 114, 114, 97, 121, 95, 115, 105, 122, 101}};
static string s1003 = {13, (char[13]){95, 95, 108, 97, 99, 101, 95, 99, 111, 117, 110, 116, 95}};
static string s1004 = {12, (char[12]){97, 114, 114, 97, 121, 95, 97, 112, 112, 101, 110, 100}};
static string s1005 = {12, (char[12]){97, 114, 114, 97, 121, 95, 105, 110, 115, 101, 114, 116}};
static string s1006 = {1, (char[1]){40}};
static string s1007 = {2, (char[2]){44, 32}};
static string s1008 = {1, (char[1]){40}};
static string s1009 = {4, (char[4]){91, 93, 41, 123}};
static string s1010 = {1, (char[1]){40}};
static string s1011 = {10, (char[10]){41, 123, 46, 95, 116, 97, 103, 32, 61, 32}};
static string s1012 = {4, (char[4]){44, 32, 46, 95}};
static string s1013 = {3, (char[3]){32, 61, 32}};
static string s1014 = {1, (char[1]){125}};
static string s1015 = {2, (char[2]){44, 32}};
static string s1016 = {3, (char[3]){125, 44, 32}};
static string s1017 = {1, (char[1]){40}};
static string s1018 = {6, (char[6]){42, 41, 48, 44, 32, 48}};
static string s1019 = {2, (char[2]){44, 32}};
static string s1020 = {1, (char[1]){41}};
static string s1021 = {1, (char[1]){94}};
static string s1022 = {1, (char[1]){38}};
static string s1023 = {1, (char[1]){33}};
static string s1024 = {1, (char[1]){126}};
static string s1025 = {1, (char[1]){38}};
static string s1026 = {1, (char[1]){91}};
static string s1027 = {1, (char[1]){93}};
static string s1028 = {1, (char[1]){42}};
static string s1029 = {1, (char[1]){40}};
static string s1030 = {1, (char[1]){41}};
static string s1031 = {62, (char[62]){110, 111, 116, 32, 105, 109, 112, 108, 101, 109, 101, 110, 116, 101, 100, 32, 117, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 105, 111, 110, 32, 121, 101, 116, 32, 111, 114, 32, 105, 110, 118, 97, 108, 105, 100, 32, 117, 110, 97, 114, 121, 32, 111, 112, 101, 114, 97, 116, 105, 111, 110}};
static string s1032 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1033 = {48, (char[48]){67, 104, 111, 105, 99, 101, 32, 116, 121, 112, 101, 32, 105, 110, 105, 116, 105, 97, 108, 105, 122, 101, 114, 32, 77, 85, 83, 84, 32, 104, 97, 118, 101, 32, 111, 110, 108, 121, 32, 111, 110, 101, 32, 118, 97, 108, 117, 101}};
static string s1034 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1035 = {8, (char[8]){46, 95, 116, 97, 103, 32, 61, 32}};
static string s1036 = {2, (char[2]){46, 95}};
static string s1037 = {30, (char[30]){105, 109, 112, 108, 101, 109, 101, 110, 116, 32, 119, 97, 108, 107, 32, 102, 111, 114, 32, 84, 121, 112, 101, 95, 67, 104, 111, 105, 99, 101}};
static string s1038 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1039 = {59, (char[59]){116, 121, 112, 101, 115, 32, 115, 104, 111, 117, 108, 100, 32, 110, 111, 116, 32, 98, 101, 32, 105, 110, 32, 116, 104, 101, 32, 108, 105, 115, 116, 32, 111, 102, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116, 115, 32, 105, 110, 32, 97, 110, 121, 32, 98, 108, 111, 99, 107, 115}};
static string s1040 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1041 = {60, (char[60]){97, 110, 32, 117, 110, 114, 101, 115, 111, 108, 118, 101, 100, 32, 116, 121, 112, 101, 32, 111, 102, 32, 96, 84, 121, 112, 101, 95, 85, 110, 107, 110, 111, 119, 110, 96, 32, 104, 97, 115, 32, 97, 112, 112, 101, 97, 114, 101, 100, 32, 105, 110, 32, 99, 111, 100, 101, 103, 101, 110}};
static string s1042 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1043 = {3, (char[3]){32, 61, 32}};
static string s1044 = {6, (char[6]){32, 61, 32, 123, 48, 125}};
static string s1045 = {13, (char[13]){32, 61, 32, 97, 114, 114, 97, 121, 95, 110, 101, 119, 40}};
static string s1046 = {6, (char[6]){32, 61, 32, 123, 48, 125}};
static string s1047 = {2, (char[2]){59, 10}};
static string s1048 = {2, (char[2]){59, 10}};
static string s1049 = {2, (char[2]){59, 10}};
static string s1050 = {2, (char[2]){59, 10}};
static string s1051 = {2, (char[2]){59, 10}};
static string s1052 = {2, (char[2]){59, 10}};
static string s1053 = {2, (char[2]){59, 10}};
static string s1054 = {2, (char[2]){59, 10}};
static string s1055 = {5, (char[5]){101, 108, 115, 101, 10}};
static string s1056 = {4, (char[4]){105, 102, 32, 40}};
static string s1057 = {2, (char[2]){41, 10}};
static string s1058 = {57, (char[57]){110, 111, 110, 32, 101, 108, 115, 101, 32, 112, 97, 114, 116, 32, 111, 102, 32, 116, 104, 101, 32, 73, 102, 32, 78, 111, 100, 101, 32, 99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 97, 32, 110, 117, 108, 108, 32, 99, 111, 110, 100, 105, 116, 105, 111, 110}};
static string s1059 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1060 = {4, (char[4]){102, 111, 114, 40}};
static string s1061 = {41, (char[41]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 115, 116, 97, 116, 101, 109, 101, 110, 116, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1062 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1063 = {41, (char[41]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 99, 111, 110, 100, 105, 116, 105, 111, 110, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1064 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1065 = {47, (char[47]){99, 97, 110, 110, 111, 116, 32, 104, 97, 118, 101, 32, 101, 109, 112, 116, 121, 32, 112, 111, 115, 116, 45, 101, 120, 112, 114, 101, 115, 115, 105, 111, 110, 115, 32, 105, 110, 32, 102, 111, 114, 32, 108, 111, 111, 112, 115}};
static string s1066 = {12, (char[12]){99, 111, 100, 101, 103, 101, 110, 46, 108, 97, 99, 101}};
static string s1067 = {1, (char[1]){59}};
static string s1068 = {2, (char[2]){41, 10}};
static string s1069 = {6, (char[6]){119, 104, 105, 108, 101, 40}};
static string s1070 = {4, (char[4]){116, 114, 117, 101}};
static string s1071 = {2, (char[2]){41, 10}};
static string s1072 = {7, (char[7]){115, 119, 105, 116, 99, 104, 40}};
static string s1073 = {10, (char[10]){45, 62, 95, 116, 97, 103, 41, 32, 123, 10}};
static string s1074 = {9, (char[9]){46, 95, 116, 97, 103, 41, 32, 123, 10}};
static string s1075 = {5, (char[5]){99, 97, 115, 101, 32}};
static string s1076 = {4, (char[4]){58, 32, 123, 10}};
static string s1077 = {7, (char[7]){98, 114, 101, 97, 107, 59, 10}};
static string s1078 = {2, (char[2]){125, 10}};
static string s1079 = {2, (char[2]){125, 10}};
static string s1080 = {2, (char[2]){59, 10}};
static string s1081 = {7, (char[7]){114, 101, 116, 117, 114, 110, 59}};
static string s1082 = {7, (char[7]){114, 101, 116, 117, 114, 110, 32}};
static string s1083 = {2, (char[2]){59, 10}};
static string s1084 = {10, (char[10]){99, 111, 110, 116, 105, 110, 117, 101, 59, 10}};
static string s1085 = {7, (char[7]){98, 114, 101, 97, 107, 59, 10}};
static string s1086 = {2, (char[2]){123, 10}};
static string s1087 = {2, (char[2]){125, 10}};
static string s1088 = {5, (char[5]){111, 117, 116, 46, 99}};
static string s1089 = {21, (char[21]){116, 111, 111, 32, 109, 97, 110, 121, 32, 115, 111, 117, 114, 99, 101, 32, 102, 105, 108, 101, 115}};
static string s1090 = {10, (char[10]){101, 114, 114, 111, 114, 46, 108, 97, 99, 101}};
static string s1091 = {8, (char[8]){78, 79, 95, 67, 79, 76, 79, 82}};
static string s1092 = {7, (char[7]){91, 48, 49, 59, 51, 49, 109}};
static string s1093 = {7, (char[7]){69, 114, 114, 111, 114, 58, 32}};
static string s1094 = {3, (char[3]){91, 48, 109}};
static string s1095 = {7, (char[7]){91, 48, 49, 59, 51, 49, 109}};
static string s1096 = {3, (char[3]){91, 48, 109}};
static string s1097 = {3, (char[3]){32, 124, 32}};
static string s1098 = {4, (char[4]){91, 51, 49, 109}};
static string s1099 = {3, (char[3]){91, 48, 109}};
static string s1100 = {1, (char[1]){58}};
static string s1101 = {18, (char[18]){58, 32, 99, 111, 109, 112, 105, 108, 101, 114, 95, 101, 114, 114, 111, 114, 58, 32}};
static string s1102 = {4, (char[4]){108, 97, 99, 101}};
static string s1103 = {7, (char[7]){85, 115, 97, 103, 101, 58, 32}};
static string s1104 = {9, (char[9]){32, 70, 73, 76, 69, 78, 65, 77, 69}};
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
            compile_error(current_token, msg, s122, 408);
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
                todo(s134, s135, 451);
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
            todo(s136, s137, 465);
            break;
        }
        case 3: {
            Type_Array* x = &type_._3;
            todo(s138, s139, 468);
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
            todo(s140, s141, 481);
            break;
        }
        case 6: {
            Type_Custom_Decl* x = &type_._6;
            todo(s142, s143, 484);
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
            unreachable(s157, s158, 542);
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
                assert((current_token->tt == TK_WORD), s159, s160, 568);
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
                    compile_error(current_token, s164, s165, 579);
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
        ast_match(ast, TK_OPEN_SQUARE, s188, 671);
        advance(ast);
        Type* args = array_new(Type);
        while(true)
        {
            Token* current = get_current_token(ast);
            if ((current->tt == TK_CLOSE_SQUARE))
            {
                compile_error(current, s189, s190, 677);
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
                compile_error(current, s191, s192, 687);
            }
        }
        ast_match(ast, TK_CLOSE_SQUARE, s193, 690);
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
                todo(s194, s195, 754);
                break;
            }
            case 2: {
                Type_Proc* _x = &t._2;
                unreachable(s196, s197, 757);
                break;
            }
            case 3: {
                Type_Array* _x = &t._3;
                todo(s198, s199, 760);
                break;
            }
            case 4: {
                Type_Dynamic_Array* _x = &t._4;
                todo(s200, s201, 763);
                break;
            }
            case 5: {
                Type_Choice* _x = &t._5;
                todo(s202, s203, 766);
                break;
            }
            case 6: {
                Type_Custom_Decl* _x = &t._6;
                unreachable(s204, s205, 769);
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
                unreachable(s206, s207, 777);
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
                        compile_error(current_token, s208, s209, 793);
                    }
                    ast_match(ast, TK_WORD, s210, 795);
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
                        compile_error(current_token, s211, s212, 806);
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
                compile_error(current_token, s213, s214, 820);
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
                ast_match(ast, TK_COLON, s215, 838);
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
                        compile_error(current_token, s216, s217, 847);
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
            ast_match(ast, TK_CLOSE_PAREN, s218, 860);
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
                ast_match(ast, TK_CLOSE_CURLY, s219, 889);
            }
            else
if ((current_token->tt == TK_SEMICOLON))
            {
            }
            else
            {
                print_token(current_token);
                panic(s220, s221, 894);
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
                            compile_error(current_token, s222, s223, 935);
                        }
                        ast_match(ast, TK_WORD, s224, 937);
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
                            compile_error(current_token, s225, s226, 948);
                        }
                    }
                }
                ast_match(ast, TK_OPEN_CURLY, s227, 952);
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
                    ast_match(ast, TK_WORD, s228, 964);
                    Token* name = current_token;
                    advance(ast);
                    ast_match(ast, TK_COLON, s229, 967);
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
                        panic(s230, s231, 977);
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
                ast_match(ast, TK_OPEN_CURLY, s232, 991);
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
                    ast_match(ast, TK_WORD, s233, 1001);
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
                        panic(s234, s235, 1011);
                    }
                    Field field = (Field){name,t,tag};
                    array_append((fields), (field));
                    (tag = (tag + 1));
                }
                ast_match(ast, TK_CLOSE_CURLY, s236, 1017);
                Type_Choice choice_type = (Type_Choice){0,fields,array_new(Attribute),false};
                Type ret = (Type){._tag = 5,._5=choice_type};
                return ret;
            }
            else
            {
                panic(s237, s238, 1023);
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
                ast_match(ast, TK_CLOSE_SQUARE, s239, 1040);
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
                todo(s240, s241, 1049);
            }
            else
if (((current_token->tt == TK_WORD) || ((current_token->tt == TK_NUMBER) || is_operator(current_token))))
            {
                Expression size_tmp = ast_create_expr(ast, ast->current_scope, false);
                Expression* size = calloc(1, sizeof(Expression));
                memcpy(size, &size_tmp, sizeof(Expression));
                ast_match(ast, TK_CLOSE_SQUARE, s242, 1055);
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
                todo(s243, s244, 1086);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &type_._6;
                todo(s245, s246, 1087);
                break;
            }
            case 7: {
                Type_Custom* t = &type_._7;
                (t->attributes = attributes);
                break;
            }
            case 8: {
                Type_Unknown* t = &type_._8;
                todo(s247, s248, 1091);
                break;
            }
            }
            return type_;
        }
        else
        {
            string current_token_str = current_token->tok;
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = current_token_str}}, 1);
            todo(s249, s250, 1097);
        }
    }
long pow(long base, long exponent)
    {
        if ((exponent < 0))
        {
            panic(s251, s252, 1103);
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
                    unreachable(s253, s254, 1134);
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
                    panic(s255, s256, 1149);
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
        assert((char_str.length <= 2), s257, s258, 1163);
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
                    todo(s260, s261, 1185);
                }
            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s262}, (__lace_variadic_println){._tag = 0, ._0 = char_str}, (__lace_variadic_println){._tag = 0, ._0 = s263}}, 3);
                todo(s264, s265, 1189);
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
                ast_match(ast, TK_CLOSE_PAREN, s266, 1230);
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
                ast_match(ast, TK_OPEN_CURLY, s267, 1270);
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
                ast_match(ast, TK_OPEN_SQUARE, s268, 1293);
                advance(ast);
                Expression expr = ast_create_expr(ast, scope, in_if);
                ast_match(ast, TK_CLOSE_SQUARE, s269, 1296);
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
            ast_match(ast, TK_CLOSE_PAREN, s270, 1323);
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
            ast_match(ast, TK_OPEN_PAREN, s271, 1351);
            advance(ast);
            Type type_ = extract_type(ast);
            ast_match(ast, TK_CLOSE_PAREN, s272, 1354);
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
            ast_match(ast, TK_OPEN_SQUARE, s273, 1364);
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
            ast_match(ast, TK_CLOSE_SQUARE, s274, 1379);
            advance(ast);
            Expression ret = (Expression){._tag = 7,._7=array_lit};
            return ret;
        }
        else
        {
            compile_error(current_token, s275, s276, 1384);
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
            todo(s304, s305, 1444);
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
            panic(s306, s307, 1509);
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
            panic(s310, s311, 1557);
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
        ast_match(ast, TK_FOR, s312, 1654);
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
            ast_match(ast, TK_SEMICOLON, s313, 1679);
            advance(ast);
            Expression expr_tmp = ast_create_expr(ast, scope, true);
            (expr = calloc(1, sizeof(Expression)));
            memcpy(expr, &expr_tmp, sizeof(Expression));
            ast_match(ast, TK_SEMICOLON, s314, 1685);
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
        ast_match(ast, TK_OPEN_CURLY, s315, 1698);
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
        ast_match(ast, TK_OPEN_CURLY, s316, 1735);
        advance(ast);
        Block_Node if_block = create_block(ast, false, scope, 0);
        ast_match(ast, TK_CLOSE_CURLY, s317, 1738);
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
                            compile_error(name, s320, s321, 1892);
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
                    unreachable(s322, s323, 1944);
                    break;
                }
                }
                Token* ct = get_current_token(ast);
                if (((ct->tt == TK_ASSIGN) && rhs_check))
                {
                    ast_match(ast, TK_ASSIGN, s324, 1950);
                    advance(ast);
                    Expression r = ast_create_expr(ast, scope, false);
                    (rhs = calloc(1, sizeof(Expression)));
                    memcpy(rhs, &r, sizeof(Expression));
                    ast_match(ast, TK_SEMICOLON, s325, 1955);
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
                assert(!root, s326, s327, 1967);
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
                assert(!root, s328, s329, 1976);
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
                ast_match(ast, TK_SEMICOLON, s330, 1988);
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
                panic(s333, s334, 2001);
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
                ast_match(ast, TK_SEMICOLON, s335, 2012);
                Statement stmt = (Statement){._tag = 2,._2=return_node};
                (stmt_ret = copy_statement(stmt));
            }
            else
            {
                Return_Node return_node = (Return_Node){expr};
                ast_match(ast, TK_SEMICOLON, s336, 2017);
                Statement stmt = (Statement){._tag = 2,._2=return_node};
                (stmt_ret = copy_statement(stmt));
            }
        }
        else
if ((current_token->tt == TK_OPEN_PAREN))
        {
            assert(!root, s337, s338, 2022);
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
            ast_match(ast, TK_SEMICOLON, s339, 2043);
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
            ast_match(ast, TK_SEMICOLON, s340, 2062);
            Continue_Node cont = (Continue_Node){0};
            Statement stmt = (Statement){._tag = 3,._3=cont};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_BREAK))
        {
            advance(ast);
            ast_match(ast, TK_SEMICOLON, s341, 2068);
            Break_Node b = (Break_Node){0};
            Statement stmt = (Statement){._tag = 4,._4=b};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_MATCH))
        {
            Token* match_token = current_token;
            advance(ast);
            ast_match(ast, TK_WORD, s342, 2076);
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
                ast_match(ast, TK_OPEN_CURLY, s343, 2090);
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
                    ast_match(ast, TK_WORD, s344, 2109);
                    Token* name = current_token;
                    Field field = (Field){name,t,0};
                    array_append((fields), (field));
                    advance(ast);
                    ast_match(ast, TK_FAT_ARROW, s345, 2116);
                    advance(ast);
                    ast_match(ast, TK_OPEN_CURLY, s346, 2119);
                    advance(ast);
                    Block_Node block = create_block(ast, false, scope, 1);
                    array_append((blocks), (block));
                    Token* save = get_current_token(ast);
                    ast_match(ast, TK_CLOSE_CURLY, s347, 2125);
                    advance(ast);
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                    else
if ((current_token->tt == TK_WORD))
                    {
                        compile_error(save, s348, s349, 2131);
                    }
                }
            }
            else
            {
                (match_kind = MATCH_SWITCH);
                todo(s350, s351, 2136);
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
            panic(s354, s355, 2147);
        }
        return stmt_ret;
    }
Block_Node create_block(Ast* ast, bool root, unsigned int parent_scope, unsigned int reserve)
    {
        Block_Node block = {0};
        (block.statements = array_new(Statement));
        (block.scope = create_new_scope(ast, parent_scope));
        (ast->current_scope = block.scope);
        Statement* defers = array_new(Statement);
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
                    panic(s356, s357, 2171);
                }
                else
                {
                    break;
                }
            }
            Statement* stmt = create_statement(ast, block.scope);
            if ((stmt != 0))
            {
                array_append((block.statements), (stmt[0]));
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
                assert(((i + 2) < len), s358, s359, 2237);
                Token filepath_tok = tokens[(i + 1)];
                string filepath_str = filepath_tok.tok;
                Token semicolon_tok = tokens[(i + 2)];
                assert((semicolon_tok.tt == TK_SEMICOLON), s360, s361, 2241);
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
                (c_type = s362);
            }
            else
if ((t->kind == TYPE_U16))
            {
                (c_type = s363);
            }
            else
if ((t->kind == TYPE_U32))
            {
                (c_type = s364);
            }
            else
if ((t->kind == TYPE_U64))
            {
                (c_type = s365);
            }
            else
if ((t->kind == TYPE_I8))
            {
                (c_type = s366);
            }
            else
if ((t->kind == TYPE_I16))
            {
                (c_type = s367);
            }
            else
if ((t->kind == TYPE_I32))
            {
                (c_type = s368);
            }
            else
if ((t->kind == TYPE_I64))
            {
                (c_type = s369);
            }
            else
if ((t->kind == TYPE_BOOL))
            {
                (c_type = s370);
            }
            else
if ((t->kind == TYPE_STRING))
            {
                (c_type = s371);
            }
            else
if ((t->kind == TYPE_VOID_PTR))
            {
                if (safe)
                {
                    (c_type = s372);
                }
                else
                {
                    (c_type = s373);
                }
            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s374}, (__lace_variadic_println){._tag = 2, ._2 = t->kind}}, 2);
                assert(false, s375, s376, 2299);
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
                sb_push_str(&sb, s377);
            }
            else
            {
                sb_push_str(&sb, s378);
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
                sb_push_str(&sb, s379);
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
                sb_push_str(&sb, s380);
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
            todo(s381, s382, 2363);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_._6;
            todo(s383, s384, 2366);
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
            assert(t->resolved, s385, s386, 2378);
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
        sb_push_str(&sb, s387);
        sb_push_str(&sb, name_str);
        sb_push_str(&sb, s388);
        string msg = sb_to_string(&sb);
        compile_error(name, msg, s389, 38);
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
        if (strcmp(name, s390))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s391))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s392))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s393))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s394))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s395))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s396))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s397))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s398))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s399))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s400))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s401))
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
        todo(s402, s403, 155);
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
            todo(s404, s405, 194);
            break;
        }
        case 1: {
            Type_Pointer* et = &expr_type->_1;
            todo(s406, s407, 195);
            break;
        }
        case 2: {
            Type_Proc* et = &expr_type->_2;
            todo(s408, s409, 196);
            break;
        }
        case 3: {
            Type_Array* et = &expr_type->_3;
            todo(s410, s411, 197);
            break;
        }
        case 4: {
            Type_Dynamic_Array* et = &expr_type->_4;
            todo(s412, s413, 198);
            break;
        }
        case 5: {
            Type_Choice* et = &expr_type->_5;
            todo(s414, s415, 199);
            break;
        }
        case 6: {
            Type_Custom_Decl* et = &expr_type->_6;
            todo(s416, s417, 200);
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
            assert(et->resolved, s418, s419, 215);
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
        assert(init->is_choice, s420, s421, 227);
        assert((array_size(init->exprs) == 1), s422, s423, 228);
        Expression expr = init->exprs[0];
        Type* expr_type = match_expression(s, &expr);
        bool success = match_tags(init, choice_type, expr_type);
        if (!success)
        {
            panic(s424, s425, 234);
        }
    }
Type* get_proc_return_type(Variable_Decl_Node* p)
    {
        Variable_Decl_Node* proc_var = p;
        Type proc_var_type = proc_var->var_type;
        switch(proc_var_type._tag) {
        case 0: {
            Type_Builtin* p_ = &proc_var_type._0;
            panic(s426, s427, 247);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s428, s429, 248);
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
            panic(s430, s431, 253);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s432, s433, 254);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s434, s435, 255);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s436, s437, 256);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s438, s439, 257);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s440, s441, 259);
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
            panic(s442, s443, 273);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s444, s445, 274);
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
            panic(s446, s447, 279);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s448, s449, 280);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s450, s451, 281);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s452, s453, 282);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s454, s455, 283);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s456, s457, 285);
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
            panic(s458, s459, 299);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s460, s461, 300);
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
            panic(s462, s463, 305);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s464, s465, 306);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s466, s467, 307);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s468, s469, 308);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s470, s471, 309);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s472, s473, 311);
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
            panic(s474, s475, 382);
        }
        assert(((kind1 != 69) || (kind2 != 69)), s476, s477, 385);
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
        assert((arr != 0), s478, s479, 401);
        if (((index >= array_size(arr)) || (index < 0)))
        {
            panic(s480, s481, 403);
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
                    todo(s482, s483, 514);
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
                    todo(s484, s485, 559);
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
            todo(s486, s487, 589);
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
            unreachable(s488, s489, 616);
            break;
        }
        case 2: {
            Type_Proc* t = &t_outer->_2;
            unreachable(s490, s491, 617);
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
            unreachable(s492, s493, 620);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_outer->_6;
            unreachable(s494, s495, 621);
            break;
        }
        case 7: {
            Type_Custom* t = &t_outer->_7;
            unreachable(s496, s497, 622);
            break;
        }
        case 8: {
            Type_Unknown* t = &t_outer->_8;
            unreachable(s498, s499, 623);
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
            todo(s500, s501, 633);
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
            unreachable(s502, s503, 640);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &param_type->_6;
            unreachable(s504, s505, 641);
            break;
        }
        case 7: {
            Type_Custom* t = &param_type->_7;
            return deep_copy_type(arg_type);
            break;
        }
        case 8: {
            Type_Unknown* t = &param_type->_8;
            unreachable(s506, s507, 643);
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
Block_Node* substitute_generic_block_copy(State* s, Block_Node* block, Token** symbols, Type* args)
    {
        Block_Node* ret = calloc(1, sizeof(Block_Node));
        (ret->scope = block->scope);
        (ret->statements = array_new(Statement));
        for(int i = 0;
(i < array_size(block->statements));(i = (i + 1)))
        {
            Statement new_st = substitute_generic_statement_copy(s, &block->statements[i], symbols, args);
            array_append((ret->statements), (new_st));
        }
        return ret;
    }
string* create_new_typed_proc(State* s, Variable_Decl_Node* proc_decl, Type_Proc* proc_type, Call_Node* call)
    {
        Ast* ast = s->ast;
        assert(proc_type->is_generic, s508, s509, 1090);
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
            unreachable(s510, s511, 1100);
            break;
        }
        case 0: {
            Type_Builtin* pt = &proc_decl_type->_0;
            unreachable(s512, s513, 1101);
            break;
        }
        case 2: {
            Type_Proc* pt = &proc_decl_type->_2;
            switch(new_proc_decl_type->_tag) {
            case 1: {
                Type_Pointer* new_pt = &new_proc_decl_type->_1;
                unreachable(s514, s515, 1104);
                break;
            }
            case 0: {
                Type_Builtin* new_pt = &new_proc_decl_type->_0;
                unreachable(s516, s517, 1105);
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
                unreachable(s518, s519, 1147);
                break;
            }
            case 4: {
                Type_Dynamic_Array* new_pt = &new_proc_decl_type->_4;
                unreachable(s520, s521, 1148);
                break;
            }
            case 5: {
                Type_Choice* new_pt = &new_proc_decl_type->_5;
                unreachable(s522, s523, 1149);
                break;
            }
            case 6: {
                Type_Custom_Decl* new_pt = &new_proc_decl_type->_6;
                unreachable(s524, s525, 1150);
                break;
            }
            case 7: {
                Type_Custom* new_pt = &new_proc_decl_type->_7;
                unreachable(s526, s527, 1151);
                break;
            }
            case 8: {
                Type_Unknown* new_pt = &new_proc_decl_type->_8;
                unreachable(s528, s529, 1152);
                break;
            }
            }
            break;
        }
        case 3: {
            Type_Array* pt = &proc_decl_type->_3;
            unreachable(s530, s531, 1155);
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = &proc_decl_type->_4;
            unreachable(s532, s533, 1156);
            break;
        }
        case 5: {
            Type_Choice* pt = &proc_decl_type->_5;
            unreachable(s534, s535, 1157);
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = &proc_decl_type->_6;
            unreachable(s536, s537, 1158);
            break;
        }
        case 7: {
            Type_Custom* pt = &proc_decl_type->_7;
            unreachable(s538, s539, 1159);
            break;
        }
        case 8: {
            Type_Unknown* pt = &proc_decl_type->_8;
            unreachable(s540, s541, 1160);
            break;
        }
        }
        assert((array_size(new_proc_type->default_vals) == 0), s542, s543, 1167);
        assert((new_proc_type != 0), s544, s545, 1168);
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
                compile_error(call->name, s546, s547, 1189);
            }
        }
        String_Builder name_sb = {0};
        sb_push_str(&name_sb, new_name->tok);
        for(int j = 0;
(j < array_size(generic_type_symbols));(j = (j + 1)))
        {
            Token* sym = generic_type_symbols[j];
            sb_push_str(&name_sb, s548);
            sb_push_str(&name_sb, sym->tok);
            sb_push_str(&name_sb, s549);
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
            unreachable(s550, s551, 1262);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &big_type->_6;
            unreachable(s552, s553, 1263);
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
            unreachable(s554, s555, 1271);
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
            unreachable(s556, s557, 1289);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t2->_6;
            unreachable(s558, s559, 1290);
            break;
        }
        case 7: {
            Type_Custom* t = &t2->_7;
            break;
        }
        case 8: {
            Type_Unknown* t = &t2->_8;
            assert(t->resolved, s560, s561, 1293);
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
            unreachable(s562, s563, 1317);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t1->_6;
            unreachable(s564, s565, 1318);
            break;
        }
        case 7: {
            Type_Custom* t = &t1->_7;
            memcpy(t1, t2, sizeof(Type));
            break;
        }
        case 8: {
            Type_Unknown* t = &t1->_8;
            unreachable(s566, s567, 1323);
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
            unreachable(s568, s569, 1336);
            break;
        }
        case 0: {
            Type_Builtin* pt = &proc_type->_0;
            unreachable(s570, s571, 1337);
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
            unreachable(s572, s573, 1348);
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = &proc_type->_4;
            unreachable(s574, s575, 1349);
            break;
        }
        case 5: {
            Type_Choice* pt = &proc_type->_5;
            unreachable(s576, s577, 1350);
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = &proc_type->_6;
            unreachable(s578, s579, 1351);
            break;
        }
        case 7: {
            Type_Custom* pt = &proc_type->_7;
            unreachable(s580, s581, 1352);
            break;
        }
        case 8: {
            Type_Unknown* pt = &proc_type->_8;
            unreachable(s582, s583, 1353);
            break;
        }
        }
        unreachable(s584, s585, 1355);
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
                if (strcmp(fname->tok, s586))
                {
                    return create_type_builtin(TYPE_U32);
                }
                if (strcmp(fname->tok, s587))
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
                if (strcmp(name, s588))
                {
                    return create_type_builtin(TYPE_BOOL);
                }
                if (strcmp(name, s589))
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
                panic(s590, s591, 1636);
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
                    compile_error(name_tok, s592, s593, 1677);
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
                compile_error(name_tok, s594, s595, 1684);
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
                    compile_error(e->name, s596, s597, 1738);
                }
                assert((array_size(e->exprs) <= array_size(t->fields)), s598, s599, 1749);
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
                todo(s600, s601, 1783);
                break;
            }
            case 2: {
                Type_Proc* t = &t_->_2;
                todo(s602, s603, 1786);
                break;
            }
            case 3: {
                Type_Array* t = &t_->_3;
                todo(s604, s605, 1789);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &t_->_4;
                todo(s606, s607, 1792);
                break;
            }
            case 5: {
                Type_Choice* t = &t_->_5;
                todo(s608, s609, 1795);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &t_->_6;
                panic(s610, s611, 1798);
                break;
            }
            case 7: {
                Type_Custom* t = &t_->_7;
                todo(s612, s613, 1801);
                break;
            }
            case 8: {
                Type_Unknown* t = &t_->_8;
                panic(s614, s615, 1804);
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
            unreachable(s616, s617, 1833);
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
                    compile_error(t->name, s618, s619, 1844);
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
                compile_error(v->symbol, s620, s621, 1861);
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
            panic(s622, s623, 1915);
            break;
        }
        case 1: {
            Type_Pointer* subject_type = &subject_type_container._1;
            panic(s624, s625, 1916);
            break;
        }
        case 2: {
            Type_Proc* subject_type = &subject_type_container._2;
            panic(s626, s627, 1917);
            break;
        }
        case 3: {
            Type_Array* subject_type = &subject_type_container._3;
            panic(s628, s629, 1918);
            break;
        }
        case 4: {
            Type_Dynamic_Array* subject_type = &subject_type_container._4;
            panic(s630, s631, 1919);
            break;
        }
        case 5: {
            Type_Choice* subject_type = &subject_type_container._5;
            panic(s632, s633, 1920);
            break;
        }
        case 6: {
            Type_Custom_Decl* subject_type = &subject_type_container._6;
            panic(s634, s635, 1921);
            break;
        }
        case 7: {
            Type_Custom* subject_type = &subject_type_container._7;
            panic(s636, s637, 1922);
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
            unreachable(s638, s639, 1943);
            break;
        }
        case 1: {
            Type_Pointer* t = &type_unknown->_1;
            unreachable(s640, s641, 1944);
            break;
        }
        case 2: {
            Type_Proc* t = &type_unknown->_2;
            unreachable(s642, s643, 1945);
            break;
        }
        case 3: {
            Type_Array* t = &type_unknown->_3;
            unreachable(s644, s645, 1946);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &type_unknown->_4;
            unreachable(s646, s647, 1947);
            break;
        }
        case 5: {
            Type_Choice* t = &type_unknown->_5;
            unreachable(s648, s649, 1948);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_unknown->_6;
            unreachable(s650, s651, 1949);
            break;
        }
        case 7: {
            Type_Custom* t = &type_unknown->_7;
            unreachable(s652, s653, 1950);
            break;
        }
        case 8: {
            Type_Unknown* t = &type_unknown->_8;
            assert(t->resolved, s654, s655, 1952);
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
            panic(s656, s657, 1961);
            break;
        }
        case 1: {
            Type_Pointer* t = &type_choice->_1;
            panic(s658, s659, 1962);
            break;
        }
        case 2: {
            Type_Proc* t = &type_choice->_2;
            panic(s660, s661, 1963);
            break;
        }
        case 3: {
            Type_Array* t = &type_choice->_3;
            panic(s662, s663, 1964);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &type_choice->_4;
            panic(s664, s665, 1965);
            break;
        }
        case 5: {
            Type_Choice* t = &type_choice->_5;
            return t;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_choice->_6;
            panic(s666, s667, 1970);
            break;
        }
        case 7: {
            Type_Custom* t = &type_choice->_7;
            unreachable(s668, s669, 1972);
            break;
        }
        case 8: {
            Type_Unknown* t = &type_choice->_8;
            unreachable(s670, s671, 1973);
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
            panic(s672, s673, 1982);
            break;
        }
        case 1: {
            Type_Pointer* t = &t_inner->_1;
            panic(s674, s675, 1983);
            break;
        }
        case 2: {
            Type_Proc* t = &t_inner->_2;
            panic(s676, s677, 1984);
            break;
        }
        case 3: {
            Type_Array* t = &t_inner->_3;
            panic(s678, s679, 1985);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t_inner->_4;
            panic(s680, s681, 1986);
            break;
        }
        case 5: {
            Type_Choice* t = &t_inner->_5;
            panic(s682, s683, 1988);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_inner->_6;
            panic(s684, s685, 1991);
            break;
        }
        case 7: {
            Type_Custom* t = &t_inner->_7;
            return t;
            break;
        }
        case 8: {
            Type_Unknown* t = &t_inner->_8;
            unreachable(s686, s687, 1996);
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
            panic(s688, s689, 2005);
            break;
        }
        case 1: {
            Type_Pointer* t = &t_inner->_1;
            panic(s690, s691, 2006);
            break;
        }
        case 2: {
            Type_Proc* t = &t_inner->_2;
            panic(s692, s693, 2007);
            break;
        }
        case 3: {
            Type_Array* t = &t_inner->_3;
            panic(s694, s695, 2008);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t_inner->_4;
            panic(s696, s697, 2009);
            break;
        }
        case 5: {
            Type_Choice* t = &t_inner->_5;
            return t;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_inner->_6;
            panic(s698, s699, 2014);
            break;
        }
        case 7: {
            Type_Custom* t = &t_inner->_7;
            unreachable(s700, s701, 2016);
            break;
        }
        case 8: {
            Type_Unknown* t = &t_inner->_8;
            unreachable(s702, s703, 2017);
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
                panic(s704, s705, 2028);
                break;
            }
            case 1: {
                Type_Pointer* t_inner = &type_declaration->_1;
                panic(s706, s707, 2031);
                break;
            }
            case 2: {
                Type_Proc* t_inner = &type_declaration->_2;
                panic(s708, s709, 2034);
                break;
            }
            case 3: {
                Type_Array* t_inner = &type_declaration->_3;
                panic(s710, s711, 2037);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t_inner = &type_declaration->_4;
                panic(s712, s713, 2040);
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
                panic(s714, s715, 2059);
                break;
            }
            case 8: {
                Type_Unknown* t_inner = &type_declaration->_8;
                panic(s716, s717, 2062);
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
        Token tag_token_tmp = create_token((0 - 1), (0 - 1), tag_name, s718);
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
                    compile_error(field.name, s719, s720, 2144);
                }
                (var_type = payload_type[0]);
            }
            else
            {
                bool exists = sa_check_custom_type_exists(ast, field.name);
                if (!exists)
                {
                    compile_error(field.name, s721, s722, 2151);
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
            panic(s723, s724, 2205);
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
                panic(s725, s726, 2272);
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
                panic(s727, s728, 2279);
                break;
            }
            case 3: {
                Type_Array* subject_type = &subject_type_container->_3;
                panic(s729, s730, 2280);
                break;
            }
            case 4: {
                Type_Dynamic_Array* subject_type = &subject_type_container->_4;
                panic(s731, s732, 2281);
                break;
            }
            case 5: {
                Type_Choice* subject_type = &subject_type_container->_5;
                panic(s733, s734, 2282);
                break;
            }
            case 6: {
                Type_Custom_Decl* subject_type = &subject_type_container->_6;
                panic(s735, s736, 2283);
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
                unreachable(s737, s738, 2289);
                break;
            }
            }
            assert(((choice_type != 0) && (subject_type_def != 0)), s739, s740, 2294);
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
                            compile_error(arm_name, s741, s742, 2310);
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
                    compile_error(eswb->token, s743, s744, 2320);
                }
                compile_error(eswb->token, s745, s746, 2322);
            }
            if ((array_size(eswb->fields) != array_size(choice_type->fields)))
            {
                compile_error(eswb->token, s747, s748, 2328);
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
                    compile_error(field_name, s749, s750, 2344);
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
                panic(s751, s752, 2373);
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
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s753}, (__lace_variadic_println){._tag = 0, ._0 = filename}, (__lace_variadic_println){._tag = 0, ._0 = s754}, (__lace_variadic_println){._tag = 3, ._3 = name_tok->y}, (__lace_variadic_println){._tag = 0, ._0 = s755}, (__lace_variadic_println){._tag = 3, ._3 = name_tok->x}, (__lace_variadic_println){._tag = 0, ._0 = s756}, (__lace_variadic_println){._tag = 0, ._0 = name}, (__lace_variadic_println){._tag = 0, ._0 = s757}}, 9);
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
                panic(s758, s759, 2451);
                break;
            }
            }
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
            return s760;
        }
        string label = s761;
        switch(nt->_tag) {
        case 0: {
            Type_Builtin* tt = &nt->_0;
            unsigned char kind = tt->kind;
            if ((kind == TYPE_U8))
            {
                (label = s762);
            }
            else
if ((kind == TYPE_U16))
            {
                (label = s763);
            }
            else
if ((kind == TYPE_U32))
            {
                (label = s764);
            }
            else
if ((kind == TYPE_U64))
            {
                (label = s765);
            }
            else
if ((kind == TYPE_I8))
            {
                (label = s766);
            }
            else
if ((kind == TYPE_I16))
            {
                (label = s767);
            }
            else
if ((kind == TYPE_I32))
            {
                (label = s768);
            }
            else
if ((kind == TYPE_I64))
            {
                (label = s769);
            }
            else
if ((kind == TYPE_BOOL))
            {
                (label = s770);
            }
            else
if ((kind == TYPE_STRING))
            {
                (label = s771);
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                (label = s772);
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
        if (strcmp(name, s773))
        {
            return create_type_builtin(TYPE_U8);
        }
        else
if (strcmp(name, s774))
        {
            return create_type_builtin(TYPE_U16);
        }
        else
if (strcmp(name, s775))
        {
            return create_type_builtin(TYPE_U32);
        }
        else
if (strcmp(name, s776))
        {
            return create_type_builtin(TYPE_U64);
        }
        else
if (strcmp(name, s777))
        {
            return create_type_builtin(TYPE_I8);
        }
        else
if (strcmp(name, s778))
        {
            return create_type_builtin(TYPE_I16);
        }
        else
if (strcmp(name, s779))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s780))
        {
            return create_type_builtin(TYPE_I64);
        }
        else
if (strcmp(name, s781))
        {
            return create_type_builtin(TYPE_BOOL);
        }
        else
if (strcmp(name, s782))
        {
            return create_type_builtin(TYPE_STRING);
        }
        else
if (strcmp(name, s783))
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
            compile_error(err_tok, s784, s785, 2583);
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
        Token tok_tmp = create_token((0 - 1), (0 - 1), label, s786);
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
            panic(s787, s788, 2617);
        }
        Variable_Decl_Node* proc_args = proc_type->args;
        int fixed_count = array_size(proc_args);
        int call_count = array_size(e->args);
        if ((call_count < fixed_count))
        {
            compile_error(name_tok, s789, s790, 2623);
        }
        Token* choice_tok = proc_type->variadic_choice_name;
        Type* choice_def = lookup_type(s, choice_tok);
        if ((choice_def == 0))
        {
            panic(s791, s792, 2628);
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
                compile_error(name_tok, s793, s794, 2642);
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
            compile_error(base_tok, s795, s796, 2883);
        }
        switch(decl->_tag) {
        case 6: {
            Type_Custom_Decl* d = &decl->_6;
            if (!d->is_generic)
            {
                compile_error(base_tok, s797, s798, 2888);
            }
            Token** syms = d->generic_type_symbols;
            Type* req_args = req.args;
            if ((array_size(syms) != array_size(req_args)))
            {
                compile_error(base_tok, s799, s800, 2893);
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
            compile_error(base_tok, s801, s802, 2919);
            break;
        }
        case 1: {
            Type_Pointer* d = &decl->_1;
            compile_error(base_tok, s803, s804, 2920);
            break;
        }
        case 2: {
            Type_Proc* d = &decl->_2;
            compile_error(base_tok, s805, s806, 2921);
            break;
        }
        case 3: {
            Type_Array* d = &decl->_3;
            compile_error(base_tok, s807, s808, 2922);
            break;
        }
        case 4: {
            Type_Dynamic_Array* d = &decl->_4;
            compile_error(base_tok, s809, s810, 2923);
            break;
        }
        case 5: {
            Type_Choice* d = &decl->_5;
            compile_error(base_tok, s811, s812, 2924);
            break;
        }
        case 7: {
            Type_Custom* d = &decl->_7;
            compile_error(base_tok, s813, s814, 2925);
            break;
        }
        case 8: {
            Type_Unknown* d = &decl->_8;
            compile_error(base_tok, s815, s816, 2926);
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
        State s = (State){0,ast,array_new(Token)};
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
                unreachable(s817, s818, 26);
                break;
            }
            case 1: {
                Type_Pointer* t = &new_type._1;
                unreachable(s819, s820, 29);
                break;
            }
            case 2: {
                Type_Proc* t = &new_type._2;
                unreachable(s821, s822, 32);
                break;
            }
            case 3: {
                Type_Array* t = &new_type._3;
                unreachable(s823, s824, 35);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &new_type._4;
                unreachable(s825, s826, 38);
                break;
            }
            case 5: {
                Type_Choice* t = &new_type._5;
                if ((array_size(t->attributes) > 0))
                {
                    todo(s827, s828, 42);
                }
                sb_push_str(g->output, s829);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push(g->output, 32);
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s830);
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
                    todo(s831, s832, 58);
                }
                sb_push_str(g->output, s833);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push(g->output, 32);
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s834);
                break;
            }
            case 7: {
                Type_Custom* t = &new_type._7;
                unreachable(s835, s836, 69);
                break;
            }
            case 8: {
                Type_Unknown* t = &new_type._8;
                unreachable(s837, s838, 72);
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
                unreachable(s839, s840, 81);
                break;
            }
            case 1: {
                Type_Pointer* t = &new_type._1;
                unreachable(s841, s842, 84);
                break;
            }
            case 2: {
                Type_Proc* t = &new_type._2;
                unreachable(s843, s844, 87);
                break;
            }
            case 3: {
                Type_Array* t = &new_type._3;
                unreachable(s845, s846, 90);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &new_type._4;
                unreachable(s847, s848, 93);
                break;
            }
            case 5: {
                Type_Choice* t = &new_type._5;
                if ((array_size(t->attributes) > 0))
                {
                    todo(s849, s850, 97);
                }
                sb_push_str(g->output, s851);
                Token* choice_name = t->name;
                string choice_name_str = choice_name->tok;
                sb_push_str(g->output, choice_name_str);
                sb_push_str(g->output, s852);
                (g->indentation_level = (g->indentation_level + 1));
                output_indentations(g);
                sb_push_str(g->output, s853);
                output_indentations(g);
                sb_push_str(g->output, s854);
                (g->indentation_level = (g->indentation_level + 1));
                for(int i = 0;
(i < array_size(t->fields));(i = (i + 1)))
                {
                    output_indentations(g);
                    Field field = t->fields[i];
                    string c_type = get_c_type(field.type_name, false);
                    Token* field_name = field.name;
                    sb_push_str(g->output, c_type);
                    sb_push_str(g->output, s855);
                    sb_push_int(g->output, i);
                    sb_push_str(g->output, s856);
                }
                (g->indentation_level = (g->indentation_level - 1));
                output_indentations(g);
                sb_push_str(g->output, s857);
                (g->indentation_level = (g->indentation_level - 1));
                sb_push_str(g->output, s858);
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
                    todo(s859, s860, 132);
                }
                sb_push_str(g->output, s861);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s862);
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
                    sb_push_str(g->output, s863);
                }
                (g->indentation_level = (g->indentation_level - 1));
                sb_push_str(g->output, s864);
                break;
            }
            case 7: {
                Type_Custom* t = &new_type._7;
                unreachable(s865, s866, 154);
                break;
            }
            case 8: {
                Type_Unknown* t = &new_type._8;
                unreachable(s867, s868, 157);
                break;
            }
            }
        }
    }
void write_start(Generator* g)
    {
        sb_push_str(g->output, s869);
        sb_push_str(g->output, s870);
        sb_push_str(g->output, s871);
        sb_push_str(g->output, s872);
        sb_push_str(g->output, s873);
        sb_push_str(g->output, s874);
        sb_push_str(g->output, s875);
        sb_push_str(g->output, s876);
        sb_push_str(g->output, s877);
        sb_push_str(g->output, s878);
        sb_push_str(g->output, s879);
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
            if (strcmp(procedure_name->tok, s880))
            {
                String_Builder sb_sig = {0};
                String_Builder sb_call = {0};
                int arg_count = array_size(procedure->args);
                sb_push_str(&sb_sig, s881);
                sb_push_str(&sb_call, s882);
                for(int j = 0;
(j < arg_count);(j = (j + 1)))
                {
                    Variable_Decl_Node* main_arg = &procedure->args[j];
                    Token* main_arg_sym = main_arg->symbol;
                    string main_arg_type = get_c_type(main_arg->var_type, false);
                    if (strcmp(main_arg_sym->tok, s883))
                    {
                        (main_arg_type = s884);
                    }
                    sb_push_str(&sb_sig, main_arg_type);
                    sb_push(&sb_sig, 32);
                    sb_push_str(&sb_sig, main_arg_sym->tok);
                    sb_push_str(&sb_call, main_arg_sym->tok);
                    if ((j != (arg_count - 1)))
                    {
                        sb_push_str(&sb_sig, s885);
                        sb_push_str(&sb_call, s886);
                    }
                }
                sb_push(&sb_sig, 41);
                sb_push_str(&sb_call, s887);
                (g->main_declaration = sb_to_string(&sb_sig));
                sb_push_str(g->output, g->main_declaration);
                sb_push_str(g->output, s888);
                (cel_main_call = sb_to_string(&sb_call));
                continue;
            }
            string attr_string = attributes_to_string(procedure->attributes);
            sb_push_str(g->output, attr_string);
            if ((procedure->return_type == 0))
            {
                sb_push_str(g->output, s889);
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
                    sb_push_str(g->output, s890);
                }
            }
            if (procedure->is_variadic)
            {
                if ((array_size(procedure->args) > 0))
                {
                    sb_push_str(g->output, s891);
                }
                Token* v_choice = procedure->variadic_choice_name;
                Token* v_param = procedure->variadic_param;
                sb_push_str(g->output, v_choice->tok);
                sb_push_str(g->output, s892);
                sb_push_str(g->output, v_param->tok);
                sb_push_str(g->output, s893);
                sb_push_str(g->output, v_param->tok);
            }
            sb_push_str(g->output, s894);
        }
        for(int i = 0;
(i < array_size(g->strings));(i = (i + 1)))
        {
            sb_push_str(g->output, s895);
            string index = itostr(i);
            sb_push(g->output, 115);
            sb_push_str(g->output, index);
            String_Literal string_literal = g->strings[i];
            string str = string_literal.str;
            sb_push_str(g->output, s896);
            string length_str = itostr(str.length);
            sb_push_str(g->output, length_str);
            sb_push_str(g->output, s897);
            sb_push_str(g->output, length_str);
            sb_push_str(g->output, s898);
            for(int j = 0;
(j < str.length);(j = (j + 1)))
            {
                unsigned char ch = str.ptr[j];
                sb_push_int(g->output, ch);
                if ((j < (str.length - 1)))
                {
                    sb_push_str(g->output, s899);
                }
            }
            sb_push_str(g->output, s900);
        }
        sb_push_str(g->output, s901);
        sb_push_str(g->output, cel_main_call);
        sb_push_str(g->output, s902);
        write_runtime(g);
    }
void compile(int _x)
    {
        int args_len = 7;
        unsigned char* args[8] = {s903.ptr,s904.ptr,s905.ptr,s906.ptr,s907.ptr,s908.ptr,s909.ptr,0};
        int res = run_process(s910, args);
    }
void output_indentations(Generator* g)
    {
        for(int i = 0;
(i < g->indentation_level);(i = (i + 1)))
        {
            sb_push_str(g->output, s911);
        }
    }
string get_attribute_string(Attribute* attribute)
    {
        if ((attribute->kind == ATTRIBUTE_EXTERN))
        {
            return s912;
        }
        else
if ((attribute->kind == ATTRIBUTE_STATIC))
        {
            return s913;
        }
        else
if ((attribute->kind == ATTRIBUTE_CONST))
        {
            return s914;
        }
        else
        {
            unreachable(s915, s916, 314);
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
        sb_push_str(g->output, s917);
        sb_push_str(g->output, s918);
        sb_push_str(g->output, s919);
        sb_push_str(g->output, s920);
        sb_push_str(g->output, s921);
        sb_push_str(g->output, s922);
        sb_push_str(g->output, s923);
        sb_push_str(g->output, s924);
        sb_push_str(g->output, s925);
        sb_push_str(g->output, s926);
        sb_push_str(g->output, s927);
        sb_push_str(g->output, s928);
        sb_push_str(g->output, s929);
        sb_push_str(g->output, s930);
        sb_push_str(g->output, s931);
        sb_push_str(g->output, s932);
        sb_push_str(g->output, s933);
        sb_push_str(g->output, s934);
        sb_push_str(g->output, s935);
        sb_push_str(g->output, s936);
        sb_push_str(g->output, s937);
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
        sb_push_str(g->output, s949);
        sb_push_str(g->output, s950);
        sb_push_str(g->output, s951);
        sb_push_str(g->output, s952);
        sb_push_str(g->output, s953);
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
        if (strcmp(name->tok, s954))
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
                sb_push_str(g->output, s955);
            }
            sb_push_str(g->output, name->tok);
            sb_push_str(g->output, s956);
            for(int i = 0;
(i < array_size(proc_->args));(i = (i + 1)))
            {
                Variable_Decl_Node* arg = &proc_->args[i];
                walk_variable_decl(g, arg);
                if ((i != (array_size(proc_->args) - 1)))
                {
                    sb_push_str(g->output, s957);
                }
            }
            if (proc_->is_variadic)
            {
                if ((array_size(proc_->args) > 0))
                {
                    sb_push_str(g->output, s958);
                }
                Token* v_choice = proc_->variadic_choice_name;
                Token* v_param = proc_->variadic_param;
                sb_push_str(g->output, v_choice->tok);
                sb_push_str(g->output, s959);
                sb_push_str(g->output, v_param->tok);
                sb_push_str(g->output, s960);
                sb_push_str(g->output, v_param->tok);
            }
            if ((proc_->block != 0))
            {
                sb_push_str(g->output, s961);
            }
            else
            {
                sb_push_str(g->output, s962);
            }
        }
        if ((proc_->block != 0))
        {
            walk_block(g, proc_->block, false);
        }
        else
        {
            sb_push_str(g->output, s963);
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
            return s964;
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
                    sb_push_str(g->output, s965);
                }
                else
                {
                    sb_push_str(g->output, s966);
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
                    sb_push_str(g->output, s967);
                }
                else
                {
                    sb_push_str(g->output, s968);
                }
                walk_member_rhs(g, e->rhs);
                return;            }
            sb_push_str(g->output, s969);
            walk_expression(g, e->lhs);
            if ((e->op == OP_ADD))
            {
                sb_push_str(g->output, s970);
            }
            else
if ((e->op == OP_SUB))
            {
                sb_push_str(g->output, s971);
            }
            else
if ((e->op == OP_MUL))
            {
                sb_push_str(g->output, s972);
            }
            else
if ((e->op == OP_DIV))
            {
                sb_push_str(g->output, s973);
            }
            else
if ((e->op == OP_OR))
            {
                sb_push_str(g->output, s974);
            }
            else
if ((e->op == OP_LOGICAL_OR))
            {
                sb_push_str(g->output, s975);
            }
            else
if ((e->op == OP_LOGICAL_AND))
            {
                sb_push_str(g->output, s976);
            }
            else
if ((e->op == OP_GT))
            {
                sb_push_str(g->output, s977);
            }
            else
if ((e->op == OP_GTE))
            {
                sb_push_str(g->output, s978);
            }
            else
if ((e->op == OP_LT))
            {
                sb_push_str(g->output, s979);
            }
            else
if ((e->op == OP_LTE))
            {
                sb_push_str(g->output, s980);
            }
            else
if ((e->op == OP_EQUAL))
            {
                sb_push_str(g->output, s981);
            }
            else
if ((e->op == OP_NOT_EQUAL))
            {
                sb_push_str(g->output, s982);
            }
            else
if ((e->op == OP_REFERENCE))
            {
                sb_push_str(g->output, s983);
            }
            else
if ((e->op == OP_ASSIGN))
            {
                sb_push_str(g->output, s984);
            }
            else
if ((e->op == OP_ACCESS))
            {
                if (e->needs_ptr_deref)
                {
                    sb_push_str(g->output, s985);
                }
                else
                {
                    sb_push_str(g->output, s986);
                }
            }
            else
if ((e->op == OP_ARRAY_INDEX))
            {
                unreachable(s987, s988, 554);
            }
            else
if ((e->op == OP_NOT))
            {
                unreachable(s989, s990, 556);
            }
            else
if ((e->op == OP_AND))
            {
                unreachable(s991, s992, 558);
            }
            else
if ((e->op == OP_LEFT_SHIFT))
            {
                sb_push_str(g->output, s993);
            }
            else
if ((e->op == OP_RIGHT_SHIFT))
            {
                sb_push_str(g->output, s994);
            }
            else
if ((e->op == OP_BITWISE_XOR))
            {
                sb_push_str(g->output, s995);
            }
            else
if ((e->op == OP_ADD_ASSIGN))
            {
                sb_push_str(g->output, s996);
            }
            else
if ((e->op == OP_SUB_ASSIGN))
            {
                sb_push_str(g->output, s997);
            }
            else
if ((e->op == OP_MOD))
            {
                sb_push_str(g->output, s998);
            }
            else
            {
                panic(s999, s1000, 572);
            }
            walk_expression(g, e->rhs);
            sb_push_str(g->output, s1001);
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
            if ((g->in_variadic_proc && (strcmp(str, s1002) && (array_size(e->args) == 1))))
            {
                Expression* first_arg = &e->args[0];
                switch(first_arg->_tag) {
                case 2: {
                    Variable_Node* fa = &first_arg->_2;
                    Token* sym_tok = fa->symbol;
                    if (strcmp(sym_tok->tok, g->variadic_param_name))
                    {
                        sb_push_str(g->output, s1003);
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
            if ((strcmp(str, s1004) || strcmp(str, s1005)))
            {
                (wrap_macro_args = true);
            }
            sb_push_str(g->output, str);
            sb_push_str(g->output, s1006);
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
                    sb_push_str(g->output, s1007);
                }
                if ((total_count > fixed_count))
                {
                    sb_push_str(g->output, s1008);
                    sb_push_str(g->output, choice_name);
                    sb_push_str(g->output, s1009);
                    for(int i = fixed_count;
(i < total_count);(i = (i + 1)))
                    {
                        int tag_i = e->variadic_tags[(i - fixed_count)];
                        sb_push_str(g->output, s1010);
                        sb_push_str(g->output, choice_name);
                        sb_push_str(g->output, s1011);
                        sb_push_int(g->output, tag_i);
                        sb_push_str(g->output, s1012);
                        sb_push_int(g->output, tag_i);
                        sb_push_str(g->output, s1013);
                        walk_expression(g, &e->args[i]);
                        sb_push_str(g->output, s1014);
                        if ((i != (total_count - 1)))
                        {
                            sb_push_str(g->output, s1015);
                        }
                    }
                    sb_push_str(g->output, s1016);
                    sb_push_int(g->output, (total_count - fixed_count));
                }
                else
                {
                    sb_push_str(g->output, s1017);
                    sb_push_str(g->output, choice_name);
                    sb_push_str(g->output, s1018);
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
                        sb_push_str(g->output, s1019);
                    }
                }
            }
            sb_push_str(g->output, s1020);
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
                sb_push_str(g->output, s1021);
            }
            else
if ((e->op == OP_AND))
            {
                sb_push_str(g->output, s1022);
            }
            else
if ((e->op == OP_NOT))
            {
                sb_push_str(g->output, s1023);
            }
            else
if ((e->op == OP_BITWISE_NOT))
            {
                sb_push_str(g->output, s1024);
            }
            else
if ((e->op == OP_REFERENCE))
            {
                sb_push_str(g->output, s1025);
            }
            else
if ((e->op == OP_ARRAY_INDEX))
            {
                walk_expression(g, e->base);
                sb_push_str(g->output, s1026);
                walk_expression(g, e->expr);
                sb_push_str(g->output, s1027);
                return;            }
            else
if ((e->op == OP_DEREF))
            {
                sb_push_str(g->output, s1028);
            }
            else
if ((e->op == OP_CAST))
            {
                string cast_to = get_c_type(e->cast_to[0], false);
                sb_push_str(g->output, s1029);
                sb_push_str(g->output, cast_to);
                sb_push_str(g->output, s1030);
            }
            else
            {
                println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 3, ._3 = e->op}}, 1);
                panic(s1031, s1032, 703);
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
                assert((array_size(e->exprs) == 1), s1033, s1034, 714);
                sb_push_str(g->output, s1035);
                sb_push_int(g->output, e->tag);
                sb_push(g->output, 44);
                sb_push_str(g->output, s1036);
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
            todo(s1037, s1038, 792);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &var_type._6;
            unreachable(s1039, s1040, 795);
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
            assert(t->resolved, s1041, s1042, 804);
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
                    sb_push_str(g->output, s1043);
                    walk_expression(g, variable_decl->rhs);
                }
                else
                {
                    if (is_arr)
                    {
                        sb_push_str(g->output, s1044);
                    }
                    else
if (is_dyn_arr)
                    {
                        string inner_type_str = get_c_type(dyn_inner_type[0], false);
                        sb_push_str(g->output, s1045);
                        sb_push_str(g->output, inner_type_str);
                        sb_push(g->output, 41);
                    }
                    else
if (is_type_custom)
                    {
                        sb_push_str(g->output, s1046);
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
                sb_push_str(g->output, s1047);
                break;
            }
            case 1: {
                Type_Pointer* _n = &var_type._1;
                sb_push_str(g->output, s1048);
                break;
            }
            case 2: {
                Type_Proc* _n = &var_type._2;
                break;
            }
            case 3: {
                Type_Array* _n = &var_type._3;
                sb_push_str(g->output, s1049);
                break;
            }
            case 4: {
                Type_Dynamic_Array* _n = &var_type._4;
                sb_push_str(g->output, s1050);
                break;
            }
            case 5: {
                Type_Choice* _n = &var_type._5;
                sb_push_str(g->output, s1051);
                break;
            }
            case 6: {
                Type_Custom_Decl* _n = &var_type._6;
                sb_push_str(g->output, s1052);
                break;
            }
            case 7: {
                Type_Custom* _n = &var_type._7;
                sb_push_str(g->output, s1053);
                break;
            }
            case 8: {
                Type_Unknown* _n = &var_type._8;
                sb_push_str(g->output, s1054);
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
            sb_push_str(g->output, s1055);
        }
        if ((if_node->condition != 0))
        {
            sb_push_str(g->output, s1056);
            walk_expression(g, if_node->condition);
            sb_push_str(g->output, s1057);
            walk_block(g, &if_node->block, false);
        }
        else
        {
            assert(if_node->is_else, s1058, s1059, 890);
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
            sb_push_str(g->output, s1060);
            assert((for_node->init != 0), s1061, s1062, 901);
            assert((for_node->condition != 0), s1063, s1064, 902);
            assert((for_node->post != 0), s1065, s1066, 903);
            walk_statement(g, for_node->init);
            walk_expression(g, for_node->condition);
            sb_push_str(g->output, s1067);
            walk_expression(g, for_node->post);
            sb_push_str(g->output, s1068);
            walk_block(g, &for_node->block, false);
        }
        else
        {
            sb_push_str(g->output, s1069);
            if ((for_node->condition == 0))
            {
                sb_push_str(g->output, s1070);
            }
            else
            {
                walk_expression(g, for_node->condition);
            }
            sb_push_str(g->output, s1071);
            walk_block(g, &for_node->block, false);
        }
    }
void walk_match_node(Generator* g, Match_Node* m)
    {
        Variable_Decl_Node* subject = m->subject;
        Token* subject_symbol = subject->symbol;
        sb_push_str(g->output, s1072);
        walk_expression(g, subject->rhs);
        if (m->needs_deref)
        {
            sb_push_str(g->output, s1073);
        }
        else
        {
            sb_push_str(g->output, s1074);
        }
        for(int i = 0;
(i < array_size(m->blocks));(i = (i + 1)))
        {
            Field* field = &m->fields[i];
            Token* field_name = field->name;
            output_indentations(g);
            sb_push_str(g->output, s1075);
            sb_push_int(g->output, field->tag);
            sb_push_str(g->output, s1076);
            walk_block(g, &m->blocks[i], true);
            (g->indentation_level = (g->indentation_level + 1));
            output_indentations(g);
            sb_push_str(g->output, s1077);
            (g->indentation_level = (g->indentation_level - 1));
            output_indentations(g);
            sb_push_str(g->output, s1078);
        }
        output_indentations(g);
        sb_push_str(g->output, s1079);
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
                sb_push_str(g->output, s1080);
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
            if ((n->expr == 0))
            {
                sb_push_str(g->output, s1081);
            }
            else
            {
                sb_push_str(g->output, s1082);
                walk_expression(g, n->expr);
                sb_push_str(g->output, s1083);
            }
            break;
        }
        case 3: {
            Continue_Node* n = &statement->_3;
            sb_push_str(g->output, s1084);
            break;
        }
        case 4: {
            Break_Node* n = &statement->_4;
            sb_push_str(g->output, s1085);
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
        if (((block->scope != 0) && !skip_braces))
        {
            output_indentations(g);
            sb_push_str(g->output, s1086);
        }
        unsigned int save = g->current_scope;
        (g->indentation_level = (g->indentation_level + 1));
        for(int i = 0;
(i < array_size(block->statements));(i = (i + 1)))
        {
            Statement statement = block->statements[i];
            if ((block->scope != 0))
            {
                output_indentations(g);
            }
            walk_statement(g, &statement);
        }
        (g->indentation_level = (g->indentation_level - 1));
        if (((block->scope != 0) && !skip_braces))
        {
            output_indentations(g);
            sb_push_str(g->output, s1087);
        }
    }
void codegen_start(Ast* ast)
    {
        Generator* g = calloc(1, sizeof(Generator));
        String_Builder* sb = calloc(1, sizeof(String_Builder));
        (g->procs = ast->procs);
        (g->output = sb);
        (g->indentation_level = 0);
        (g->strings = ast->strings);
        (g->types = ast->types);
        (g->scopes = ast->scopes);
        write_start(g);
        walk_block(g, &ast->root_block, false);
        write_string_builder_to_file(sb, s1088);
        compile(0);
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
        assert((source_files_count < MAX_SOURCE_FILES), s1089, s1090, 15);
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
        unsigned char* env = getenv(s1091.ptr);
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
            sb_push_str(&sb, s1092);
        }
        sb_push_str(&sb, s1093);
        sb_push_str(&sb, msg);
        if (on)
        {
            sb_push(&sb, 27);
            sb_push_str(&sb, s1094);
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
                    sb_push_str(&sb, s1095);
                }
            }
            sb_push_int(&sb, n);
            if (on)
            {
                if ((n == line_no))
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1096);
                }
            }
            sb_push_str(&sb, s1097);
            if ((n == line_no))
            {
                int ctx_len = ctx_line.length;
                sb_push_range(&sb, ctx_line, 0, start);
                if (on)
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1098);
                }
                sb_push_range(&sb, ctx_line, start, end);
                if (on)
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1099);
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
            println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = file}, (__lace_variadic_println){._tag = 0, ._0 = s1100}, (__lace_variadic_println){._tag = 3, ._3 = line}, (__lace_variadic_println){._tag = 0, ._0 = s1101}, (__lace_variadic_println){._tag = 0, ._0 = msg}}, 5);
        }
        string token_str = token->tok;
        report_error_at(token->filename, token->y, token->x, token_str.length, msg);
        exit(1);
    }
void print_usage(int i)
    {
        string PROGRAM_NAME = s1102;
        println((__lace_variadic_println[]){(__lace_variadic_println){._tag = 0, ._0 = s1103}, (__lace_variadic_println){._tag = 0, ._0 = PROGRAM_NAME}, (__lace_variadic_println){._tag = 0, ._0 = s1104}}, 3);
    }
void _lace_main(int argc, char** argv)    {
        if ((argc != 2))
        {
            print_usage(0);
            exit(0);
        }
        string filename = (string){strlen(argv[1]),argv[1]};
        string src = read_file_to_string(filename);
        register_source(filename, src);
        Token* tokens = tokenize(&src, filename);
        Token* expanded = expand_includes(tokens, filename);
        Ast ast = ast_start(expanded);
        start_analysis(&ast);
        codegen_start(&ast);
        array_free(expanded);
        array_free(tokens);
    }
