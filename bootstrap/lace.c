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
};
struct State {
    Token** call_stack;
    Ast* ast;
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
        char _0;
        short _1;
        int _2;
        long _3;
        unsigned char _4;
        unsigned short _5;
        unsigned int _6;
        unsigned long _7;
        bool _8;
        string _9;
    };
};
struct __lace_variadic_println {
    int _tag;
    union {
        char _0;
        short _1;
        int _2;
        long _3;
        unsigned char _4;
        unsigned short _5;
        unsigned int _6;
        unsigned long _7;
        bool _8;
        string _9;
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
void __print_i64(long value);
void __print_u64(unsigned long value);
void __print_string(string value);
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
Type extract_type(Ast* ast);
void print_type(Type var_type);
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
void print_indentations(int n);
void print_expression(Expression* expr_, int indentations);
void print_decl(Decl_Node* decl, int indentations);
void print_if_statement(If_Node* if_node, int indentations);
void print_for(For_Node* for_node, int indentations);
void print_expression_with_block(Expression_Statement_With_Block* expr_block_, int indentations);
void print_block(Block_Node* block, int indentations);
void print_ast(Block_Node root);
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
string* create_new_typed_proc(State* s, Variable_Decl_Node* proc_decl, Type_Proc* proc_type, Call_Node* call);
Concrete_Type* find_underlying_type(Type* big_type);
void replace_underlying_type(Type* t1, Type* t2);
bool handle_generic_procs(State* s, Variable_Decl_Node* proc_decl, Call_Node* call);
Type* lookup_field_type(State* s, Type* base, Token* field_name);
Type* index_result_type(Type* base);
Type* analyze_access_selector(State* s, Expression* sel, Type* cur_type);
Type* analyze_access_rhs(State* s, Expression* rhs, Type* cur_type);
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
static string s0 = {24, (char[24]){'%', 's', ':', '%', 'd', ':', ' ', 'U', 'N', 'R', 'E', 'A', 'C', 'H', 'A', 'B', 'L', 'E', ':', ' ', '%', 's', '\n'}};
static string s1 = {17, (char[17]){'%', 's', ':', '%', 'd', ':', ' ', 'T', 'O', 'D', 'O', ':', ' ', '%', 's', '\n'}};
static string s2 = {18, (char[18]){'%', 's', ':', '%', 'd', ':', ' ', 'p', 'a', 'n', 'i', 'c', ':', ' ', '%', 's', '\n'}};
static string s3 = {29, (char[29]){'%', 's', ':', '%', 'd', ':', ' ', 'a', 's', 's', 'e', 'r', 't', 'i', 'o', 'n', ' ', 'f', 'a', 'i', 'l', 'e', 'd', ':', ' ', '%', 's', '\n'}};
static string s4 = {30, (char[30]){'C', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'o', 'p', 'e', 'n', ' ', 't', 'h', 'e', ' ', 'f', 'i', 'l', 'e', ' ', '\'', '%', 's', '\'', '\n'}};
static string s5 = {0, (char[0]){}};
static string s6 = {9, (char[9]){'c', 'o', 'r', 'e', '.', 'l', 'a', 'c', 'e'}};
static string s7 = {19, (char[19]){'A', 'l', 'l', 'o', 'c', 'a', 't', 'i', 'o', 'n', ' ', 'f', 'a', 'i', 'l', 'e', 'd', '\n'}};
static string s8 = {30, (char[30]){'b', 'u', 'f', 'f', 'e', 'r', ' ', 'o', 'v', 'e', 'r', 'f', 'l', 'o', 'w', ' ', 'i', 'n', ' ', 's', 'b', '_', 'p', 'u', 's', 'h', '_', 'i', 'n', 't'}};
static string s9 = {9, (char[9]){'c', 'o', 'r', 'e', '.', 'l', 'a', 'c', 'e'}};
static string s10 = {2, (char[2]){'c', 'c'}};
static string s11 = {4, (char[4]){'t', 'r', 'u', 'e'}};
static string s12 = {5, (char[5]){'f', 'a', 'l', 's', 'e'}};
static string s13 = {4, (char[4]){'t', 'r', 'u', 'e'}};
static string s14 = {5, (char[5]){'f', 'a', 'l', 's', 'e'}};
static string s15 = {3, (char[3]){'f', 'o', 'r'}};
static string s16 = {2, (char[2]){'i', 'f'}};
static string s17 = {4, (char[4]){'e', 'l', 's', 'e'}};
static string s18 = {4, (char[4]){'p', 'r', 'o', 'c'}};
static string s19 = {6, (char[6]){'r', 'e', 't', 'u', 'r', 'n'}};
static string s20 = {2, (char[2]){'i', 'n'}};
static string s21 = {7, (char[7]){'i', 'n', 'c', 'l', 'u', 'd', 'e'}};
static string s22 = {5, (char[5]){'d', 'e', 'f', 'e', 'r'}};
static string s23 = {4, (char[4]){'t', 'y', 'p', 'e'}};
static string s24 = {6, (char[6]){'s', 't', 'r', 'u', 'c', 't'}};
static string s25 = {6, (char[6]){'i', 'm', 'p', 'o', 'r', 't'}};
static string s26 = {5, (char[5]){'m', 'a', 't', 'c', 'h'}};
static string s27 = {6, (char[6]){'c', 'h', 'o', 'i', 'c', 'e'}};
static string s28 = {8, (char[8]){'c', 'o', 'n', 't', 'i', 'n', 'u', 'e'}};
static string s29 = {4, (char[4]){'c', 'a', 's', 't'}};
static string s30 = {5, (char[5]){'b', 'r', 'e', 'a', 'k'}};
static string s31 = {3, (char[3]){'.', '.', '.'}};
static string s32 = {31, (char[31]){'u', 'n', 'r', 'e', 'a', 'c', 'h', 'a', 'b', 'l', 'e', ' ', '(', 'i', 'n', ' ', 'd', 'i', 'r', 'e', 'c', 't', 'i', 'v', 'e', ' ', 'l', 'o', 'o', 'p', ')'}};
static string s33 = {13, (char[13]){'t', 'o', 'k', 'e', 'n', 'i', 'z', 'e', '.', 'l', 'a', 'c', 'e'}};
static string s34 = {4, (char[4]){'F', 'I', 'L', 'E'}};
static string s35 = {4, (char[4]){'L', 'I', 'N', 'E'}};
static string s36 = {2, (char[2]){'%', 'd'}};
static string s37 = {2, (char[2]){'%', 's'}};
static string s38 = {36, (char[36]){'N', 'o', 't', ' ', 'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', 'e', 'd', ' ', 'd', 'i', 'r', 'e', 'c', 't', 'i', 'v', 'e', ' ', 'f', 'o', 'r', ' ', 't', 'h', 'i', 's', ':', ' '}};
static string s39 = {13, (char[13]){'t', 'o', 'k', 'e', 'n', 'i', 'z', 'e', '.', 'l', 'a', 'c', 'e'}};
static string s40 = {10, (char[10]){'T', 'K', '_', 'U', 'N', 'K', 'N', 'O', 'W', 'N'}};
static string s41 = {5, (char[5]){'T', 'K', '_', 'A', 'T'}};
static string s42 = {7, (char[7]){'T', 'K', '_', 'P', 'L', 'U', 'S'}};
static string s43 = {6, (char[6]){'T', 'K', '_', 'S', 'U', 'B'}};
static string s44 = {7, (char[7]){'T', 'K', '_', 'S', 'T', 'A', 'R'}};
static string s45 = {8, (char[8]){'T', 'K', '_', 'S', 'L', 'A', 'S', 'H'}};
static string s46 = {10, (char[10]){'T', 'K', '_', 'P', 'E', 'R', 'C', 'E', 'N', 'T'}};
static string s47 = {12, (char[12]){'T', 'K', '_', 'S', 'E', 'M', 'I', 'C', 'O', 'L', 'O', 'N'}};
static string s48 = {8, (char[8]){'T', 'K', '_', 'A', 'R', 'R', 'O', 'W'}};
static string s49 = {8, (char[8]){'T', 'K', '_', 'C', 'O', 'L', 'O', 'N'}};
static string s50 = {15, (char[15]){'T', 'K', '_', 'D', 'O', 'U', 'B', 'L', 'E', '_', 'C', 'O', 'L', 'O', 'N'}};
static string s51 = {12, (char[12]){'T', 'K', '_', 'A', 'M', 'P', 'E', 'R', 'S', 'A', 'N', 'D'}};
static string s52 = {15, (char[15]){'T', 'K', '_', 'D', 'O', 'U', 'B', 'L', 'E', '_', 'Q', 'U', 'O', 'T', 'E'}};
static string s53 = {15, (char[15]){'T', 'K', '_', 'S', 'I', 'N', 'G', 'L', 'E', '_', 'Q', 'U', 'O', 'T', 'E'}};
static string s54 = {6, (char[6]){'T', 'K', '_', 'D', 'O', 'T'}};
static string s55 = {6, (char[6]){'T', 'K', '_', 'H', 'A', 'T'}};
static string s56 = {8, (char[8]){'T', 'K', '_', 'C', 'O', 'M', 'M', 'A'}};
static string s57 = {5, (char[5]){'T', 'K', '_', 'O', 'R'}};
static string s58 = {13, (char[13]){'T', 'K', '_', 'L', 'O', 'G', 'I', 'C', 'A', 'L', '_', 'O', 'R'}};
static string s59 = {14, (char[14]){'T', 'K', '_', 'L', 'O', 'G', 'I', 'C', 'A', 'L', '_', 'A', 'N', 'D'}};
static string s60 = {8, (char[8]){'T', 'K', '_', 'E', 'Q', 'U', 'A', 'L'}};
static string s61 = {12, (char[12]){'T', 'K', '_', 'N', 'O', 'T', '_', 'E', 'Q', 'U', 'A', 'L'}};
static string s62 = {5, (char[5]){'T', 'K', '_', 'L', 'T'}};
static string s63 = {6, (char[6]){'T', 'K', '_', 'L', 'T', 'E'}};
static string s64 = {15, (char[15]){'T', 'K', '_', 'S', 'H', 'O', 'R', 'T', '_', 'A', 'S', 'S', 'I', 'G', 'N'}};
static string s65 = {9, (char[9]){'T', 'K', '_', 'A', 'S', 'S', 'I', 'G', 'N'}};
static string s66 = {5, (char[5]){'T', 'K', '_', 'G', 'T'}};
static string s67 = {6, (char[6]){'T', 'K', '_', 'G', 'T', 'E'}};
static string s68 = {6, (char[6]){'T', 'K', '_', 'N', 'O', 'T'}};
static string s69 = {13, (char[13]){'T', 'K', '_', 'O', 'P', 'E', 'N', '_', 'P', 'A', 'R', 'E', 'N'}};
static string s70 = {14, (char[14]){'T', 'K', '_', 'C', 'L', 'O', 'S', 'E', '_', 'P', 'A', 'R', 'E', 'N'}};
static string s71 = {13, (char[13]){'T', 'K', '_', 'O', 'P', 'E', 'N', '_', 'C', 'U', 'R', 'L', 'Y'}};
static string s72 = {14, (char[14]){'T', 'K', '_', 'C', 'L', 'O', 'S', 'E', '_', 'C', 'U', 'R', 'L', 'Y'}};
static string s73 = {14, (char[14]){'T', 'K', '_', 'O', 'P', 'E', 'N', '_', 'S', 'Q', 'U', 'A', 'R', 'E'}};
static string s74 = {15, (char[15]){'T', 'K', '_', 'C', 'L', 'O', 'S', 'E', '_', 'S', 'Q', 'U', 'A', 'R', 'E'}};
static string s75 = {7, (char[7]){'T', 'K', '_', 'T', 'Y', 'P', 'E'}};
static string s76 = {9, (char[9]){'T', 'K', '_', 'S', 'T', 'R', 'U', 'C', 'T'}};
static string s77 = {9, (char[9]){'T', 'K', '_', 'I', 'M', 'P', 'O', 'R', 'T'}};
static string s78 = {8, (char[8]){'T', 'K', '_', 'D', 'E', 'F', 'E', 'R'}};
static string s79 = {6, (char[6]){'T', 'K', '_', 'F', 'O', 'R'}};
static string s80 = {5, (char[5]){'T', 'K', '_', 'I', 'N'}};
static string s81 = {5, (char[5]){'T', 'K', '_', 'I', 'F'}};
static string s82 = {7, (char[7]){'T', 'K', '_', 'E', 'L', 'S', 'E'}};
static string s83 = {7, (char[7]){'T', 'K', '_', 'P', 'R', 'O', 'C'}};
static string s84 = {9, (char[9]){'T', 'K', '_', 'R', 'E', 'T', 'U', 'R', 'N'}};
static string s85 = {10, (char[10]){'T', 'K', '_', 'I', 'N', 'C', 'L', 'U', 'D', 'E'}};
static string s86 = {7, (char[7]){'T', 'K', '_', 'W', 'O', 'R', 'D'}};
static string s87 = {9, (char[9]){'T', 'K', '_', 'N', 'U', 'M', 'B', 'E', 'R'}};
static string s88 = {8, (char[8]){'T', 'K', '_', 'B', 'R', 'E', 'A', 'K'}};
static string s89 = {9, (char[9]){'T', 'K', '_', 'C', 'H', 'O', 'I', 'C', 'E'}};
static string s90 = {8, (char[8]){'T', 'K', '_', 'M', 'A', 'T', 'C', 'H'}};
static string s91 = {13, (char[13]){'T', 'K', '_', 'L', 'E', 'F', 'T', '_', 'S', 'H', 'I', 'F', 'T'}};
static string s92 = {14, (char[14]){'T', 'K', '_', 'R', 'I', 'G', 'H', 'T', '_', 'S', 'H', 'I', 'F', 'T'}};
static string s93 = {8, (char[8]){'T', 'K', '_', 'T', 'I', 'L', 'D', 'E'}};
static string s94 = {13, (char[13]){'T', 'K', '_', 'A', 'D', 'D', '_', 'A', 'S', 'S', 'I', 'G', 'N'}};
static string s95 = {13, (char[13]){'T', 'K', '_', 'S', 'U', 'B', '_', 'A', 'S', 'S', 'I', 'G', 'N'}};
static string s96 = {8, (char[8]){'T', 'K', '_', 'D', 'E', 'R', 'E', 'F'}};
static string s97 = {11, (char[11]){'T', 'K', '_', 'C', 'O', 'N', 'T', 'I', 'N', 'U', 'E'}};
static string s98 = {7, (char[7]){'T', 'K', '_', 'C', 'A', 'S', 'T'}};
static string s99 = {11, (char[11]){'T', 'K', '_', 'E', 'L', 'L', 'I', 'P', 'S', 'I', 'S'}};
static string s100 = {12, (char[12]){'T', 'K', '_', 'F', 'A', 'T', '_', 'A', 'R', 'R', 'O', 'W'}};
static string s101 = {4, (char[4]){'%', 'd', '\n'}};
static string s102 = {32, (char[32]){'u', 'n', 'r', 'e', 'a', 'c', 'h', 'a', 'b', 'l', 'e', ' ', '(', 'g', 'e', 't', '_', 't', 't', '_', 's', 't', 'r', 'i', 'n', 'g', '_', 'r', 'e', 'p', 'r', ')'}};
static string s103 = {13, (char[13]){'t', 'o', 'k', 'e', 'n', 'i', 'z', 'e', '.', 'l', 'a', 'c', 'e'}};
static string s104 = {39, (char[39]){'[', 'D', 'E', 'B', 'U', 'G', ']', ':', ':', '=', '>', ' ', 'T', 'o', 'k', 'e', 'n', ':', ' ', '%', 's', ' ', '[', '%', 's', ']', '(', '%', 'd', ':', '%', 'd', ')', '(', '%', 's', ')', '\n'}};
static string s105 = {27, (char[27]){'T', 'o', 'k', 'e', 'n', ':', ' ', '%', 's', ' ', '[', '%', 's', ']', '(', '%', 'd', ':', '%', 'd', ')', '(', '%', 's', ')', '\n'}};
static string s106 = {9, (char[9]){'E', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' '}};
static string s107 = {9, (char[9]){' ', 'b', 'u', 't', ' ', 'g', 'o', 't', ' '}};
static string s108 = {3, (char[3]){' ', '(', '\''}};
static string s109 = {2, (char[2]){'\'', ')'}};
static string s110 = {14, (char[14]){'D', 'E', 'B', 'U', 'G', ':', ' ', '%', 's', ':', '%', 'd', '\n'}};
static string s111 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s112 = {2, (char[2]){'u', '8'}};
static string s113 = {3, (char[3]){'u', '1', '6'}};
static string s114 = {3, (char[3]){'u', '3', '2'}};
static string s115 = {3, (char[3]){'u', '6', '4'}};
static string s116 = {2, (char[2]){'i', '8'}};
static string s117 = {3, (char[3]){'i', '1', '6'}};
static string s118 = {3, (char[3]){'i', '3', '2'}};
static string s119 = {3, (char[3]){'i', '6', '4'}};
static string s120 = {6, (char[6]){'s', 't', 'r', 'i', 'n', 'g'}};
static string s121 = {4, (char[4]){'b', 'o', 'o', 'l'}};
static string s122 = {5, (char[5]){'v', 'o', 'i', 'd', '*'}};
static string s123 = {6, (char[6]){'\n', '%', 'd', '\n'}};
static string s124 = {42, (char[42]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 's', 't', 'r', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n'}};
static string s125 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s126 = {39, (char[39]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 's', 't', 'r', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'r', 'o', 'c'}};
static string s127 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s128 = {40, (char[40]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 's', 't', 'r', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s129 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s130 = {41, (char[41]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 's', 't', 'r', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e'}};
static string s131 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s132 = {46, (char[46]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 's', 't', 'r', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l'}};
static string s133 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s134 = {7, (char[7]){'U', 'N', 'K', 'N', 'O', 'W', 'N'}};
static string s135 = {2, (char[2]){'u', '8'}};
static string s136 = {3, (char[3]){'u', '1', '6'}};
static string s137 = {3, (char[3]){'u', '3', '2'}};
static string s138 = {3, (char[3]){'u', '6', '4'}};
static string s139 = {2, (char[2]){'i', '8'}};
static string s140 = {3, (char[3]){'i', '1', '6'}};
static string s141 = {3, (char[3]){'i', '3', '2'}};
static string s142 = {3, (char[3]){'i', '6', '4'}};
static string s143 = {4, (char[4]){'b', 'o', 'o', 'l'}};
static string s144 = {8, (char[8]){'v', 'o', 'i', 'd', '_', 'p', 't', 'r'}};
static string s145 = {6, (char[6]){'s', 't', 'r', 'i', 'n', 'g'}};
static string s146 = {4, (char[4]){'p', 'r', 'o', 'c'}};
static string s147 = {27, (char[27]){'P', 'r', 'o', 'c', 's', ' ', 'a', 'r', 'e', ' ', 'h', 'a', 'n', 'd', 'l', 'e', 'd', ' ', 'e', 'l', 's', 'e', 'w', 'h', 'e', 'r', 'e'}};
static string s148 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s149 = {49, (char[49]){'E', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'a', ' ', 'k', 'e', 'y', 'w', 'o', 'r', 'd', ' ', 'a', 'f', 't', 'e', 'r', ' ', '@', ' ', 'b', 'u', 't', ' ', 'g', 'o', 't', ' ', 's', 'o', 'm', 'e', 't', 'h', 'i', 'n', 'g', ' ', 'e', 'l', 's', 'e'}};
static string s150 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s151 = {6, (char[6]){'e', 'x', 't', 'e', 'r', 'n'}};
static string s152 = {6, (char[6]){'s', 't', 'a', 't', 'i', 'c'}};
static string s153 = {5, (char[5]){'c', 'o', 'n', 's', 't'}};
static string s154 = {27, (char[27]){'A', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', ' ', 'i', 's', ' ', 'n', 'o', 't', ' ', 'r', 'e', 'c', 'o', 'g', 'n', 'i', 'z', 'e', 'd'}};
static string s155 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s156 = {25, (char[25]){'h', 'a', 'n', 'd', 'l', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r'}};
static string s157 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s158 = {54, (char[54]){'h', 'a', 'n', 'd', 'l', 'e', 'd', ' ', 'e', 'l', 's', 'e', ' ', 'w', 'h', 'e', 'r', 'e', ' ', 's', 'i', 'n', 'c', 'e', ' ', '\'', 'p', 'r', 'o', 'c', '\'', ' ', 'c', 'a', 'n', ' ', 'n', 'e', 'v', 'e', 'r', ' ', 'b', 'e', ' ', 'a', ' ', 'T', 'K', '_', 'W', 'O', 'R', 'D'}};
static string s159 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s160 = {23, (char[23]){'h', 'a', 'n', 'd', 'l', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s161 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s162 = {31, (char[31]){'h', 'a', 'n', 'd', 'l', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s163 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s164 = {24, (char[24]){'h', 'a', 'n', 'd', 'l', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e'}};
static string s165 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s166 = {54, (char[54]){'h', 'a', 'n', 'd', 'l', 'e', 'd', ' ', 'e', 'l', 's', 'e', ' ', 'w', 'h', 'e', 'r', 'e', ' ', 's', 'i', 'n', 'c', 'e', ' ', '\'', 't', 'y', 'p', 'e', '\'', ' ', 'c', 'a', 'n', ' ', 'n', 'e', 'v', 'e', 'r', ' ', 'b', 'e', ' ', 'a', ' ', 'T', 'K', '_', 'W', 'O', 'R', 'D'}};
static string s167 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s168 = {50, (char[50]){'h', 'a', 'n', 'd', 'l', 'e', 'd', ' ', 'e', 'l', 's', 'e', ' ', 'w', 'h', 'e', 'r', 'e', ',', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'e', 'n', 'c', 'o', 'u', 'n', 't', 'e', 'r', ' ', 't', 'h', 'i', 's', ' ', 'c', 'a', 's', 'e'}};
static string s169 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s170 = {59, (char[59]){'N', 'o', ' ', 's', 'y', 'm', 'b', 'o', 'l', 's', ' ', 'p', 'r', 'e', 's', 'e', 'n', 't', ' ', 'w', 'h', 'e', 'r', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'i', 'c', ' ', 't', 'y', 'p', 'e', ' ', 's', 'y', 'm', 'b', 'o', 'l', 's', ' ', 'w', 'e', 'r', 'e', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd'}};
static string s171 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s172 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s173 = {23, (char[23]){'E', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'a', ' ', '\'', ',', '\'', ' ', 'o', 'r', ' ', 'a', ' ', '\'', ']', '\''}};
static string s174 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s175 = {9, (char[9]){'k', 'e', 'l', 'r', 'k', 'r', ';', 'q', 'r'}};
static string s176 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s177 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s178 = {45, (char[45]){'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'p', 'a', 'r', 'a', 'm', 'e', 't', 'e', 'r', ' ', 'm', 'u', 's', 't', ' ', 'b', 'e', ' ', 't', 'h', 'e', ' ', 'l', 'a', 's', 't', ' ', 'p', 'a', 'r', 'a', 'm', 'e', 't', 'e', 'r'}};
static string s179 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s180 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s181 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s182 = {42, (char[42]){'E', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', '\'', '}', '\'', ' ', 'o', 'r', ' ', '\'', ';', '\'', ' ', 'b', 'u', 't', ' ', 'g', 'o', 't', ' ', 's', 'o', 'm', 'e', 't', 'h', 'i', 'n', 'g', ' ', 'e', 'l', 's', 'e'}};
static string s183 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s184 = {59, (char[59]){'N', 'o', ' ', 's', 'y', 'm', 'b', 'o', 'l', 's', ' ', 'p', 'r', 'e', 's', 'e', 'n', 't', ' ', 'w', 'h', 'e', 'r', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'i', 'c', ' ', 't', 'y', 'p', 'e', ' ', 's', 'y', 'm', 'b', 'o', 'l', 's', ' ', 'w', 'e', 'r', 'e', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd'}};
static string s185 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s186 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s187 = {23, (char[23]){'E', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'a', ' ', '\'', ',', '\'', ' ', 'o', 'r', ' ', 'a', ' ', '\'', ']', '\''}};
static string s188 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s189 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s190 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s191 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s192 = {4, (char[4]){'%', 's', '\n'}};
static string s193 = {30, (char[30]){'S', 'e', 'e', 'm', 's', ' ', 'y', 'o', 'u', ' ', 'h', 'a', 'v', 'e', ' ', 'm', 'i', 's', 's', 'e', 'd', ' ', 'a', ' ', 'c', 'o', 'm', 'm', 'a', '!'}};
static string s194 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s195 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s196 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s197 = {4, (char[4]){'%', 's', '\n'}};
static string s198 = {30, (char[30]){'S', 'e', 'e', 'm', 's', ' ', 'y', 'o', 'u', ' ', 'h', 'a', 'v', 'e', ' ', 'm', 'i', 's', 's', 'e', 'd', ' ', 'a', ' ', 'c', 'o', 'm', 'm', 'a', '!'}};
static string s199 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s200 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s201 = {21, (char[21]){'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'c', 'l', 'a', 's', 's'}};
static string s202 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s203 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s204 = {16, (char[16]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 's', 'l', 'i', 'c', 'e', 's'}};
static string s205 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s206 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s207 = {61, (char[61]){'(', 'C', 'h', 'o', 'i', 'c', 'e', ')', ' ', 'n', 'o', 't', ' ', 'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', 'e', 'd', ' ', 'a', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', 's', ' ', 'f', 'o', 'r', ' ', 't', 'y', 'p', 'e', 's', ' ', 'o', 'u', 't', 's', 'i', 'd', 'e', ' ', 'o', 'f', ' ', 'p', 'r', 'o', 'c'}};
static string s208 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s209 = {66, (char[66]){'(', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l', ')', ' ', 'n', 'o', 't', ' ', 'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', 'e', 'd', ' ', 'a', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', 's', ' ', 'f', 'o', 'r', ' ', 't', 'y', 'p', 'e', 's', ' ', 'o', 'u', 't', 's', 'i', 'd', 'e', ' ', 'o', 'f', ' ', 'p', 'r', 'o', 'c'}};
static string s210 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s211 = {62, (char[62]){'(', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ')', ' ', 'n', 'o', 't', ' ', 'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', 'e', 'd', ' ', 'a', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', 's', ' ', 'f', 'o', 'r', ' ', 't', 'y', 'p', 'e', 's', ' ', 'o', 'u', 't', 's', 'i', 'd', 'e', ' ', 'o', 'f', ' ', 'p', 'r', 'o', 'c'}};
static string s212 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s213 = {4, (char[4]){'%', 's', '\n'}};
static string s214 = {16, (char[16]){'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'T', 'o', 'k', 'e', 'n'}};
static string s215 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s216 = {25, (char[25]){'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n'}};
static string s217 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s218 = {25, (char[25]){'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r'}};
static string s219 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s220 = {12, (char[12]){'T', 'y', 'p', 'e', ':', ' ', 'P', 'r', 'o', 'c', '\n'}};
static string s221 = {23, (char[23]){'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s222 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s223 = {31, (char[31]){'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s224 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s225 = {24, (char[24]){'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e'}};
static string s226 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s227 = {29, (char[29]){'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l'}};
static string s228 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s229 = {24, (char[24]){'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm'}};
static string s230 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s231 = {25, (char[25]){'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n'}};
static string s232 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s233 = {49, (char[49]){'L', 'a', 'n', 'g', 'u', 'a', 'g', 'e', ' ', 'd', 'o', 'e', 's', 'n', '\'', 't', ' ', 's', 'u', 'p', 'p', 'o', 'r', 't', ' ', 'n', 'e', 'g', 'a', 't', 'i', 'v', 'e', ' ', 'n', 'u', 'm', 'b', 'e', 'r', 's', ' ', 'y', 'e', 't', ' ', 'l', 'o', 'l'}};
static string s234 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s235 = {4, (char[4]){'%', 'c', '\n'}};
static string s236 = {65, (char[65]){'S', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e', ' ', 'b', 'e', 'c', 'a', 'u', 's', 'e', ' ', 't', 'h', 'i', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'g', 'e', 't', ' ', 'c', 'a', 'u', 'g', 'h', 't', ' ', 'i', 'n', ' ', 't', 'o', 'k', 'e', 'n', 'i', 'z', 'a', 't', 'i', 'o', 'n'}};
static string s237 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s238 = {5, (char[5]){'%', 'z', 'u', '\n'}};
static string s239 = {27, (char[27]){'i', 'n', 'v', 'a', 'l', 'i', 'd', ' ', 'd', 'i', 'g', 'i', 't', ' ', 'd', 'u', 'r', 'i', 'n', 'g', ' ', 's', 't', 'r', 't', 'o', 'i'}};
static string s240 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s241 = {24, (char[24]){'I', 'n', 'v', 'a', 'l', 'i', 'd', ' ', 'c', 'h', 'a', 'r', 'a', 'c', 't', 'e', 'r', ' ', 'l', 'e', 'n', 'g', 't', 'h'}};
static string s242 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s243 = {29, (char[29]){'U', 'n', 'r', 'e', 'c', 'o', 'g', 'n', 'i', 'z', 'e', 'd', ' ', 'e', 's', 'c', 'a', 'p', 'e', ':', ' ', '\'', '\\', '%', 'c', '\'', '\n'}};
static string s244 = {28, (char[28]){'U', 'n', 'r', 'e', 'c', 'o', 'g', 'n', 'i', 'z', 'e', 'd', ' ', 'e', 's', 'c', 'a', 'p', 'e', ' ', 's', 'e', 'q', 'u', 'e', 'n', 'c', 'e'}};
static string s245 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s246 = {30, (char[30]){'U', 'n', 'r', 'e', 'c', 'o', 'g', 'n', 'i', 'z', 'e', 'd', ' ', 'c', 'h', 'a', 'r', 'a', 'c', 't', 'e', 'r', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s247 = {28, (char[28]){'U', 'n', 'r', 'e', 'c', 'o', 'g', 'n', 'i', 'z', 'e', 'd', ' ', 'e', 's', 'c', 'a', 'p', 'e', ' ', 's', 'e', 'q', 'u', 'e', 'n', 'c', 'e'}};
static string s248 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s249 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s250 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s251 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s252 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s253 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s254 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s255 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s256 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s257 = {32, (char[32]){'(', 'P', 'a', 'r', 's', 'e', ' ', 'P', 'r', 'i', 'm', 'a', 'r', 'y', ')', ' ', 'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'T', 'o', 'k', 'e', 'n'}};
static string s258 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s259 = {1, (char[1]){'+'}};
static string s260 = {1, (char[1]){'-'}};
static string s261 = {1, (char[1]){'*'}};
static string s262 = {1, (char[1]){'/'}};
static string s263 = {1, (char[1]){'|'}};
static string s264 = {2, (char[2]){'|', '|'}};
static string s265 = {2, (char[2]){'&', '&'}};
static string s266 = {1, (char[1]){'>'}};
static string s267 = {2, (char[2]){'>', '='}};
static string s268 = {1, (char[1]){'<'}};
static string s269 = {2, (char[2]){'<', '='}};
static string s270 = {2, (char[2]){'=', '='}};
static string s271 = {2, (char[2]){'!', '='}};
static string s272 = {1, (char[1]){'&'}};
static string s273 = {1, (char[1]){'='}};
static string s274 = {2, (char[2]){'[', ']'}};
static string s275 = {1, (char[1]){'.'}};
static string s276 = {1, (char[1]){'!'}};
static string s277 = {1, (char[1]){'&'}};
static string s278 = {2, (char[2]){'<', '<'}};
static string s279 = {2, (char[2]){'>', '>'}};
static string s280 = {1, (char[1]){'^'}};
static string s281 = {1, (char[1]){'~'}};
static string s282 = {2, (char[2]){'+', '='}};
static string s283 = {2, (char[2]){'-', '='}};
static string s284 = {2, (char[2]){'.', '*'}};
static string s285 = {1, (char[1]){'%'}};
static string s286 = {23, (char[23]){'p', 'r', 'i', 'n', 't', ' ', 'f', 'o', 'r', ' ', 'g', 'e', 't', '_', 'o', 'p', '_', 's', 't', 'r', 'i', 'n', 'g'}};
static string s287 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s288 = {4, (char[4]){'%', 's', '\n'}};
static string s289 = {16, (char[16]){'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'O', 'p', 'e', 'r', 'a', 't', 'o', 'r'}};
static string s290 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s291 = {23, (char[23]){'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'O', 'p', 'e', 'r', 'a', 't', 'o', 'r', ' ', '\'', '%', 's', '\'', '\n'}};
static string s292 = {0, (char[0]){}};
static string s293 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s294 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s295 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s296 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s297 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s298 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s299 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s300 = {16, (char[16]){'_', '_', 'l', 'a', 'c', 'e', '_', 'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', '_'}};
static string s301 = {9, (char[9]){'g', 'e', 'n', 'e', 'r', 'a', 't', 'e', 'd'}};
static string s302 = {36, (char[36]){'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'p', 'r', 'o', 'c', 'e', 'd', 'u', 'r', 'e', 's', ' ', 'm', 'u', 's', 't', ' ', 'h', 'a', 'v', 'e', ' ', 'a', ' ', 'b', 'o', 'd', 'y'}};
static string s303 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s304 = {35, (char[35]){'W', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'e', 'v', 'e', 'r', ' ', 'e', 'n', 'c', 'o', 'u', 'n', 't', 'e', 'r', ' ', 't', 'h', 'i', 's', ' ', 'h', 'e', 'r', 'e'}};
static string s305 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s306 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s307 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s308 = {50, (char[50]){'E', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'a', 'r', 'e', ' ', 'n', 'o', 't', ' ', 'a', 'l', 'l', 'o', 'w', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 't', 'o', 'p', ' ', 'l', 'e', 'v', 'e', 'l', ' ', 's', 'c', 'o', 'p', 'e'}};
static string s309 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s310 = {50, (char[50]){'E', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'a', 'r', 'e', ' ', 'n', 'o', 't', ' ', 'a', 'l', 'l', 'o', 'w', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 't', 'o', 'p', ' ', 'l', 'e', 'v', 'e', 'l', ' ', 's', 'c', 'o', 'p', 'e'}};
static string s311 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s312 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s313 = {24, (char[24]){'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'T', 'o', 'k', 'e', 'n', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s314 = {0, (char[0]){}};
static string s315 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s316 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s317 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s318 = {50, (char[50]){'E', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'a', 'r', 'e', ' ', 'n', 'o', 't', ' ', 'a', 'l', 'l', 'o', 'w', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 't', 'o', 'p', ' ', 'l', 'e', 'v', 'e', 'l', ' ', 's', 'c', 'o', 'p', 'e'}};
static string s319 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s320 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s321 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s322 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s323 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s324 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s325 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s326 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s327 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s328 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s329 = {21, (char[21]){'E', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'a', ' ', 'c', 'o', 'm', 'm', 'a', ' ', 'h', 'e', 'r', 'e'}};
static string s330 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s331 = {41, (char[41]){'h', 'a', 'n', 'd', 'l', 'e', ' ', 't', 'h', 'e', ' ', 'o', 't', 'h', 'e', 'r', ' ', 'k', 'i', 'n', 'd', 's', ' ', 'o', 'f', ' ', 'm', 'a', 't', 'c', 'h', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s332 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s333 = {24, (char[24]){'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'T', 'o', 'k', 'e', 'n', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s334 = {0, (char[0]){}};
static string s335 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s336 = {64, (char[64]){'[', 'E', 'R', 'R', 'O', 'R', ']', ':', ' ', 'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'C', 'l', 'o', 's', 'e', ' ', 'C', 'u', 'r', 'l', 'y', ' ', 'B', 'r', 'a', 'c', 'k', 'e', 't', ' ', 'f', 'o', 'u', 'n', 'd', ' ', 'i', 'n', ' ', 't', 'o', 'p', ' ', 'l', 'e', 'v', 'e', 'l', ' ', 's', 'c', 'o', 'p', 'e'}};
static string s337 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s338 = {2, (char[2]){'%', 's'}};
static string s339 = {14, (char[14]){'B', 'i', 'n', 'a', 'r', 'y', 'O', 'p', ':', ' ', '%', 's', '\n'}};
static string s340 = {6, (char[6]){'l', 'h', 's', ':', '\n'}};
static string s341 = {6, (char[6]){'r', 'h', 's', ':', '\n'}};
static string s342 = {13, (char[13]){'N', 'u', 'm', 'b', 'e', 'r', ':', ' ', '%', 'z', 'u', '\n'}};
static string s343 = {11, (char[11]){'N', 'u', 'm', 'b', 'e', 'r', ':', ' ', '%', '\n'}};
static string s344 = {10, (char[10]){'C', 'a', 'l', 'l', ':', ' ', '%', 's', '\n'}};
static string s345 = {12, (char[12]){'S', 't', 'r', 'i', 'n', 'g', ':', ' ', '%', 's', '\n'}};
static string s346 = {13, (char[13]){'U', 'n', 'a', 'r', 'y', 'O', 'p', ':', ' ', '%', 's', '\n'}};
static string s347 = {7, (char[7]){'e', 'x', 'p', 'r', ':', '\n'}};
static string s348 = {21, (char[21]){'S', 't', 'r', 'u', 'c', 't', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ':', '\n'}};
static string s349 = {29, (char[29]){'S', 't', 'r', 'u', 'c', 't', ' ', 'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'a', 't', 'i', 'o', 'n', ' ', '\'', '%', 's', '\'', ':', '\n'}};
static string s350 = {17, (char[17]){'A', 'r', 'r', 'a', 'y', 'L', 'i', 't', 'e', 'r', 'a', 'l', ':', ' ', '[', '\n'}};
static string s351 = {3, (char[3]){']', '\n'}};
static string s352 = {23, (char[23]){'V', 'a', 'r', 'i', 'a', 'b', 'l', 'e', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ':', '\n'}};
static string s353 = {12, (char[12]){'n', 'a', 'm', 'e', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s354 = {14, (char[14]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', '\n'}};
static string s355 = {21, (char[21]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', ' ', '(', 'n', 'o', 'n', 'e', ')', '\n'}};
static string s356 = {23, (char[23]){'V', 'a', 'r', 'i', 'a', 'b', 'l', 'e', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ':', '\n'}};
static string s357 = {12, (char[12]){'n', 'a', 'm', 'e', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s358 = {14, (char[14]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', '\n'}};
static string s359 = {21, (char[21]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', ' ', '(', 'n', 'o', 'n', 'e', ')', '\n'}};
static string s360 = {19, (char[19]){'P', 'r', 'o', 'c', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ':', '\n'}};
static string s361 = {12, (char[12]){'n', 'a', 'm', 'e', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s362 = {17, (char[17]){'r', 'e', 't', 'u', 'r', 'n', ' ', 't', 'y', 'p', 'e', ':', ' ', '%', 's', '\n'}};
static string s363 = {20, (char[20]){'r', 'e', 't', 'u', 'r', 'n', ' ', 't', 'y', 'p', 'e', ':', ' ', '(', 'n', 'i', 'l', ')', '\n'}};
static string s364 = {7, (char[7]){'b', 'o', 'd', 'y', ':', '\n'}};
static string s365 = {8, (char[8]){'(', 'N', 'u', 'l', 'l', ')', '\n'}};
static string s366 = {23, (char[23]){'V', 'a', 'r', 'i', 'a', 'b', 'l', 'e', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ':', '\n'}};
static string s367 = {12, (char[12]){'n', 'a', 'm', 'e', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s368 = {14, (char[14]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', '\n'}};
static string s369 = {21, (char[21]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', ' ', '(', 'n', 'o', 'n', 'e', ')', '\n'}};
static string s370 = {38, (char[38]){'V', 'a', 'r', 'i', 'a', 'b', 'l', 'e', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ' ', '(', 'D', 'y', 'n', 'a', 'm', 'i', 'c', 'A', 'r', 'r', 'a', 'y', ')', ':', '\n'}};
static string s371 = {12, (char[12]){'n', 'a', 'm', 'e', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s372 = {14, (char[14]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', '\n'}};
static string s373 = {21, (char[21]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', ' ', '(', 'n', 'o', 'n', 'e', ')', '\n'}};
static string s374 = {40, (char[40]){'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e', ' ', 'n', 'o', 't', ' ', 'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', 'e', 'd', ' ', '(', 'p', 'r', 'i', 'n', 't', '_', 'd', 'e', 'c', 'l', ')'}};
static string s375 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s376 = {22, (char[22]){'T', 'y', 'p', 'e', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ':', ' ', '%', 's', '\n'}};
static string s377 = {8, (char[8]){'%', 's', ':', ' ', '%', 's', '\n'}};
static string s378 = {43, (char[43]){'S', 'h', 'o', 'u', 'l', 'd', 'n', '\'', 't', ' ', 'h', 'a', 'v', 'e', ' ', 'a', 'n', 'y', ' ', 's', 't', 'r', 'u', 'c', 't', ' ', 'd', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', 's', ' ', 'h', 'e', 'r', 'e'}};
static string s379 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s380 = {12, (char[12]){'n', 'a', 'm', 'e', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s381 = {17, (char[17]){'C', 'u', 's', 't', 'o', 'm', ' ', 'T', 'y', 'p', 'e', ':', ' ', '%', 's', '\n'}};
static string s382 = {14, (char[14]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', '\n'}};
static string s383 = {21, (char[21]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', ' ', '(', 'n', 'o', 'n', 'e', ')', '\n'}};
static string s384 = {38, (char[38]){'V', 'a', 'r', 'i', 'a', 'b', 'l', 'e', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ' ', '(', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ')', ':', '\n'}};
static string s385 = {12, (char[12]){'n', 'a', 'm', 'e', ':', ' ', '\'', '%', 's', '\'', '\n'}};
static string s386 = {14, (char[14]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', '\n'}};
static string s387 = {21, (char[21]){'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ':', ' ', '(', 'n', 'o', 'n', 'e', ')', '\n'}};
static string s388 = {15, (char[15]){'I', 'f', ' ', 'S', 't', 'a', 't', 'e', 'm', 'e', 'n', 't', ':', '\n'}};
static string s389 = {12, (char[12]){'C', 'o', 'n', 'd', 'i', 't', 'i', 'o', 'n', ':', '\n'}};
static string s390 = {7, (char[7]){'E', 'l', 's', 'e', ':', '\n'}};
static string s391 = {23, (char[23]){'F', 'o', 'r', ' ', 'S', 't', 'a', 't', 'e', 'm', 'e', 'n', 't', ' ', '(', 'T', 'O', 'D', 'O', ')', ':', '\n'}};
static string s392 = {12, (char[12]){'C', 'o', 'n', 'd', 'i', 't', 'i', 'o', 'n', ':', '\n'}};
static string s393 = {8, (char[8]){'(', 'n', 'o', 'n', 'e', ')', '\n'}};
static string s394 = {37, (char[37]){'E', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', ' ', 'S', 't', 'a', 't', 'e', 'm', 'e', 'n', 't', ' ', '(', 'w', 'i', 't', 'h', ' ', 'b', 'l', 'o', 'c', 'k', ')', ':', ' ', '\n'}};
static string s395 = {34, (char[34]){'M', 'a', 't', 'c', 'h', ' ', '(', 'p', 'r', 'i', 'n', 't', 'i', 'n', 'g', ' ', 'n', 'o', 't', ' ', 'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', 'e', 'd', ')', '\n'}};
static string s396 = {9, (char[9]){'B', 'l', 'o', 'c', 'k', ' ', '{', '\n'}};
static string s397 = {6, (char[6]){'[', '%', 'd', ']', '\n'}};
static string s398 = {23, (char[23]){'E', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', ' ', 'S', 't', 'a', 't', 'e', 'm', 'e', 'n', 't', ':', '\n'}};
static string s399 = {10, (char[10]){'R', 'e', 't', 'u', 'r', 'n', ':', ' ', '\n'}};
static string s400 = {8, (char[8]){'(', 'n', 'o', 'n', 'e', ')', '\n'}};
static string s401 = {10, (char[10]){'C', 'o', 'n', 't', 'i', 'n', 'u', 'e', '\n'}};
static string s402 = {7, (char[7]){'B', 'r', 'e', 'a', 'k', '\n'}};
static string s403 = {3, (char[3]){'}', '\n'}};
static string s404 = {27, (char[27]){'=', '=', '=', '=', '=', ' ', 'P', 'R', 'I', 'N', 'T', 'I', 'N', 'G', ' ', 'A', 'S', 'T', ' ', '=', '=', '=', '=', '=', '=', '\n'}};
static string s405 = {6, (char[6]){'[', '%', 'd', ']', '\n'}};
static string s406 = {34, (char[34]){'p', 'r', 'i', 'n', 't', '_', 'a', 's', 't', ' ', 'f', 'o', 'r', ' ', 'E', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', '_', 'S', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s407 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s408 = {50, (char[50]){'T', 'h', 'e', 'r', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 'r', 'e', 't', 'u', 'r', 'n', 's', ' ', 'a', 't', ' ', 't', 'h', 'e', ' ', 't', 'o', 'p', ' ', 'l', 'e', 'v', 'e', 'l', ' ', 's', 'c', 'o', 'p', 'e'}};
static string s409 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s410 = {27, (char[27]){'=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '=', '\n'}};
static string s411 = {27, (char[27]){'m', 'a', 'l', 'f', 'o', 'r', 'm', 'e', 'd', ' ', 'i', 'n', 'c', 'l', 'u', 'd', 'e', ' ', 'd', 'i', 'r', 'e', 'c', 't', 'i', 'v', 'e'}};
static string s412 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s413 = {26, (char[26]){'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', '\'', ';', '\'', ' ', 'a', 'f', 't', 'e', 'r', ' ', 'i', 'n', 'c', 'l', 'u', 'd', 'e'}};
static string s414 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s415 = {13, (char[13]){'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'c', 'h', 'a', 'r'}};
static string s416 = {14, (char[14]){'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 's', 'h', 'o', 'r', 't'}};
static string s417 = {12, (char[12]){'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'i', 'n', 't'}};
static string s418 = {13, (char[13]){'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g'}};
static string s419 = {4, (char[4]){'c', 'h', 'a', 'r'}};
static string s420 = {5, (char[5]){'s', 'h', 'o', 'r', 't'}};
static string s421 = {3, (char[3]){'i', 'n', 't'}};
static string s422 = {4, (char[4]){'l', 'o', 'n', 'g'}};
static string s423 = {4, (char[4]){'b', 'o', 'o', 'l'}};
static string s424 = {6, (char[6]){'s', 't', 'r', 'i', 'n', 'g'}};
static string s425 = {9, (char[9]){'v', 'o', 'i', 'd', '_', 'p', 't', 'r', '_'}};
static string s426 = {5, (char[5]){'v', 'o', 'i', 'd', '*'}};
static string s427 = {17, (char[17]){'U', 'N', 'K', 'N', 'O', 'W', 'N', ' ', 'T', 'Y', 'P', 'E', ' ', '%', 'd', '\n'}};
static string s428 = {14, (char[14]){'U', 'n', 'h', 'a', 'n', 'd', 'l', 'e', 'd', ' ', 'T', 'Y', 'P', 'E'}};
static string s429 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s430 = {5, (char[5]){'_', 'p', 't', 'r', '_'}};
static string s431 = {1, (char[1]){'*'}};
static string s432 = {4, (char[4]){'v', 'o', 'i', 'd'}};
static string s433 = {6, (char[6]){'_', 'd', 'a', 'r', 'r', '_'}};
static string s434 = {24, (char[24]){'g', 'e', 't', '_', 'c', '_', 't', 'y', 'p', 'e', ' ', '(', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e', ')'}};
static string s435 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s436 = {29, (char[29]){'g', 'e', 't', '_', 'c', '_', 't', 'y', 'p', 'e', ' ', '(', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l', ')'}};
static string s437 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s438 = {45, (char[45]){'a', 'n', ' ', 'u', 'n', 'r', 'e', 's', 'o', 'l', 'v', 'e', 'd', ' ', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'r', 'e', 'a', 'c', 'h', 'e', 'd', ' ', 'g', 'e', 't', '_', 'c', '_', 't', 'y', 'p', 'e'}};
static string s439 = {8, (char[8]){'a', 's', 't', '.', 'l', 'a', 'c', 'e'}};
static string s440 = {19, (char[19]){'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 't', 'y', 'p', 'e', ' ', 'n', 'a', 'm', 'e', ' ', '\''}};
static string s441 = {1, (char[1]){'\''}};
static string s442 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s443 = {6, (char[6]){'p', 'r', 'i', 'n', 't', 'f'}};
static string s444 = {6, (char[6]){'c', 'a', 'l', 'l', 'o', 'c'}};
static string s445 = {6, (char[6]){'m', 'a', 'l', 'l', 'o', 'c'}};
static string s446 = {6, (char[6]){'s', 'i', 'z', 'e', 'o', 'f'}};
static string s447 = {7, (char[7]){'s', 'p', 'r', 'i', 'n', 't', 'f'}};
static string s448 = {12, (char[12]){'a', 'r', 'r', 'a', 'y', '_', 'a', 'p', 'p', 'e', 'n', 'd'}};
static string s449 = {10, (char[10]){'a', 'r', 'r', 'a', 'y', '_', 'f', 'r', 'e', 'e'}};
static string s450 = {12, (char[12]){'a', 'r', 'r', 'a', 'y', '_', 'r', 'e', 's', 'i', 'z', 'e'}};
static string s451 = {12, (char[12]){'a', 'r', 'r', 'a', 'y', '_', 'i', 'n', 's', 'e', 'r', 't'}};
static string s452 = {9, (char[9]){'a', 'r', 'r', 'a', 'y', '_', 'n', 'e', 'w'}};
static string s453 = {10, (char[10]){'a', 'r', 'r', 'a', 'y', '_', 's', 'i', 'z', 'e'}};
static string s454 = {15, (char[15]){'a', 'r', 'r', 'a', 'y', '_', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e'}};
static string s455 = {56, (char[56]){'H', 'a', 'n', 'd', 'l', 'e', ' ', 'o', 't', 'h', 'e', 'r', ' ', 't', 'y', 'p', 'e', 's', ' ', '(', 'm', 'a', 'y', 'b', 'e', '?', ')', '(', 't', 'h', 'i', 's', ' ', 'c', 'o', 'u', 'l', 'd', ' ', 'a', 'l', 's', 'o', ' ', 'b', 'e', ' ', 'a', 'n', ' ', 'e', 'r', 'r', 'o', 'r', ')'}};
static string s456 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s457 = {46, (char[46]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'u', 's', 'e', ' ', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', 't', 'i', 'a', 'l', 'i', 'z', 'a', 't', 'i', 'o', 'n'}};
static string s458 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s459 = {46, (char[46]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'u', 's', 'e', ' ', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', 't', 'i', 'a', 'l', 'i', 'z', 'a', 't', 'i', 'o', 'n'}};
static string s460 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s461 = {46, (char[46]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'u', 's', 'e', ' ', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', 't', 'i', 'a', 'l', 'i', 'z', 'a', 't', 'i', 'o', 'n'}};
static string s462 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s463 = {46, (char[46]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'u', 's', 'e', ' ', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', 't', 'i', 'a', 'l', 'i', 'z', 'a', 't', 'i', 'o', 'n'}};
static string s464 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s465 = {46, (char[46]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'u', 's', 'e', ' ', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', 't', 'i', 'a', 'l', 'i', 'z', 'a', 't', 'i', 'o', 'n'}};
static string s466 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s467 = {46, (char[46]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'u', 's', 'e', ' ', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', 't', 'i', 'a', 'l', 'i', 'z', 'a', 't', 'i', 'o', 'n'}};
static string s468 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s469 = {46, (char[46]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'u', 's', 'e', ' ', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', 't', 'i', 'a', 'l', 'i', 'z', 'a', 't', 'i', 'o', 'n'}};
static string s470 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s471 = {68, (char[68]){'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'h', 'a', 's', ' ', 'a', 'p', 'p', 'e', 'a', 'r', 'e', 'd', ' ', 'w', 'i', 't', 'h', 'o', 'u', 't', ' ', 'b', 'e', 'i', 'n', 'g', ' ', 'r', 'e', 's', 'o', 'l', 'v', 'e', 'd', ',', ' ', 's', 'o', 'm', 'e', 't', 'h', 'i', 'n', 'g', ' ', 'i', 's', ' ', 'w', 'r', 'o', 'n', 'g'}};
static string s472 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s473 = {80, (char[80]){'T', 'h', 'e', ' ', 's', 't', 'r', 'u', 'c', 't', ' ', 'i', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ' ', 'M', 'U', 'S', 'T', ' ', 'b', 'e', ' ', 'm', 'a', 'r', 'k', 'e', 'd', ' ', 'a', 's', ' ', 'a', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'b', 'e', 'f', 'o', 'r', 'e', ' ', 'e', 'n', 't', 'e', 'r', 'i', 'n', 'g', ' ', 't', 'h', 'i', 's', ' ', 'p', 'r', 'o', 'c', 'e', 'd', 'u', 'r', 'e'}};
static string s474 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s475 = {48, (char[48]){'C', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ' ', 'M', 'U', 'S', 'T', ' ', 'h', 'a', 'v', 'e', ' ', 'o', 'n', 'l', 'y', ' ', 'o', 'n', 'e', ' ', 'v', 'a', 'l', 'u', 'e'}};
static string s476 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s477 = {73, (char[73]){'C', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'f', 'i', 'n', 'd', ' ', 't', 'y', 'p', 'e', ' ', 's', 'p', 'e', 'c', 'i', 'f', 'i', 'e', 'd', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'd', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n'}};
static string s478 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s479 = {26, (char[26]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n'}};
static string s480 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s481 = {26, (char[26]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r'}};
static string s482 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s483 = {24, (char[24]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s484 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s485 = {32, (char[32]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s486 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s487 = {25, (char[25]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e'}};
static string s488 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s489 = {30, (char[30]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l'}};
static string s490 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s491 = {25, (char[25]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm'}};
static string s492 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s493 = {18, (char[18]){'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'U', 'n', 'k', 'n', 'o', 'w', 'n'}};
static string s494 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s495 = {26, (char[26]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n'}};
static string s496 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s497 = {26, (char[26]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r'}};
static string s498 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s499 = {24, (char[24]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s500 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s501 = {32, (char[32]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s502 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s503 = {25, (char[25]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e'}};
static string s504 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s505 = {30, (char[30]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l'}};
static string s506 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s507 = {25, (char[25]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm'}};
static string s508 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s509 = {18, (char[18]){'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'U', 'n', 'k', 'n', 'o', 'w', 'n'}};
static string s510 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s511 = {26, (char[26]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n'}};
static string s512 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s513 = {26, (char[26]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r'}};
static string s514 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s515 = {24, (char[24]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s516 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s517 = {32, (char[32]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y'}};
static string s518 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s519 = {25, (char[25]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e'}};
static string s520 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s521 = {30, (char[30]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l'}};
static string s522 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s523 = {25, (char[25]){'N', 'o', 't', ' ', 'e', 'x', 'p', 'e', 'c', 't', 'i', 'n', 'g', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm'}};
static string s524 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s525 = {18, (char[18]){'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'U', 'n', 'k', 'n', 'o', 'w', 'n'}};
static string s526 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s527 = {41, (char[41]){'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 'i', 'n', ' ', 'c', 'h', 'e', 'c', 'k', '_', 't', 'y', 'p', 'e', 's'}};
static string s528 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s529 = {29, (char[29]){'u', 'n', 'h', 'a', 'n', 'd', 'l', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'h', 'e', 'c', 'k', '_', 't', 'y', 'p', 'e', 's'}};
static string s530 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s531 = {40, (char[40]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'p', 'r', 'o', 'v', 'i', 'd', 'e', ' ', 'a', ' ', 'n', 'u', 'l', 'l', ' ', 'a', 'r', 'r', 'a', 'y', ' ', 't', 'o', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'g', 'e', 't'}};
static string s532 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s533 = {27, (char[27]){'i', 'n', 'v', 'a', 'l', 'i', 'd', ' ', 'i', 'n', 'd', 'e', 'x', ' ', 'f', 'o', 'r', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'g', 'e', 't'}};
static string s534 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s535 = {0, (char[0]){}};
static string s536 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s537 = {0, (char[0]){}};
static string s538 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s539 = {0, (char[0]){}};
static string s540 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s541 = {0, (char[0]){}};
static string s542 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s543 = {0, (char[0]){}};
static string s544 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s545 = {0, (char[0]){}};
static string s546 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s547 = {0, (char[0]){}};
static string s548 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s549 = {0, (char[0]){}};
static string s550 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s551 = {0, (char[0]){}};
static string s552 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s553 = {0, (char[0]){}};
static string s554 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s555 = {0, (char[0]){}};
static string s556 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s557 = {0, (char[0]){}};
static string s558 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s559 = {0, (char[0]){}};
static string s560 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s561 = {38, (char[38]){'C', 'a', 'n', ' ', 'o', 'n', 'l', 'y', ' ', 's', 'u', 'p', 'p', 'l', 'y', ' ', 'g', 'e', 'n', 'e', 'r', 'i', 'c', ' ', 'f', 'u', 'n', 'c', 't', 'i', 'o', 'n', 's', ' ', 'h', 'e', 'r', 'e'}};
static string s562 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s563 = {0, (char[0]){}};
static string s564 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s565 = {0, (char[0]){}};
static string s566 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s567 = {0, (char[0]){}};
static string s568 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s569 = {0, (char[0]){}};
static string s570 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s571 = {0, (char[0]){}};
static string s572 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s573 = {0, (char[0]){}};
static string s574 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s575 = {0, (char[0]){}};
static string s576 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s577 = {0, (char[0]){}};
static string s578 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s579 = {0, (char[0]){}};
static string s580 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s581 = {0, (char[0]){}};
static string s582 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s583 = {0, (char[0]){}};
static string s584 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s585 = {0, (char[0]){}};
static string s586 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s587 = {0, (char[0]){}};
static string s588 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s589 = {0, (char[0]){}};
static string s590 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s591 = {0, (char[0]){}};
static string s592 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s593 = {0, (char[0]){}};
static string s594 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s595 = {69, (char[69]){'T', 'O', 'D', 'O', ':', ' ', 'N', 'e', 'e', 'd', ' ', 't', 'o', ' ', 's', 'o', 'r', 't', ' ', 'o', 'u', 't', ' ', 'g', 'e', 'n', 'e', 'r', 'i', 'c', 's', ' ', 'w', 'h', 'e', 'n', ' ', 't', 'h', 'e', ' ', 'p', 'r', 'o', 'c', ' ', 'd', 'e', 'c', 'l', ' ', 'h', 'a', 's', ' ', 'd', 'e', 'f', 'a', 'u', 'l', 't', ' ', 'v', 'a', 'l', 'u', 'e', 's'}};
static string s596 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s597 = {0, (char[0]){}};
static string s598 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s599 = {17, (char[17]){'R', 'e', 's', 'e', 'r', 'v', 'e', '_', 'S', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s600 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s601 = {0, (char[0]){}};
static string s602 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s603 = {0, (char[0]){}};
static string s604 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s605 = {0, (char[0]){}};
static string s606 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s607 = {0, (char[0]){}};
static string s608 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s609 = {0, (char[0]){}};
static string s610 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s611 = {51, (char[51]){'t', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'm', 'u', 's', 't', ' ', 'a', 'l', 'r', 'e', 'a', 'd', 'y', ' ', 'b', 'e', ' ', 'r', 'e', 's', 'o', 'l', 'v', 'e', 'd', ' ', 'b', 'y', ' ', 't', 'h', 'i', 's', ' ', 'p', 'o', 'i', 'n', 't'}};
static string s612 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s613 = {0, (char[0]){}};
static string s614 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s615 = {0, (char[0]){}};
static string s616 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s617 = {0, (char[0]){}};
static string s618 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s619 = {0, (char[0]){}};
static string s620 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s621 = {0, (char[0]){}};
static string s622 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s623 = {0, (char[0]){}};
static string s624 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s625 = {0, (char[0]){}};
static string s626 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s627 = {0, (char[0]){}};
static string s628 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s629 = {0, (char[0]){}};
static string s630 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s631 = {0, (char[0]){}};
static string s632 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s633 = {0, (char[0]){}};
static string s634 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s635 = {40, (char[40]){'S', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 'c', 'a', 'l', 'l', 'e', 'd', ' ', 'w', 'i', 't', 'h', ' ', 'n', 'o', 'n', ' ', 'P', 'r', 'o', 'c', ' ', 't', 'y', 'p', 'e', 's'}};
static string s636 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s637 = {4, (char[4]){'t', 'r', 'u', 'e'}};
static string s638 = {5, (char[5]){'f', 'a', 'l', 's', 'e'}};
static string s639 = {4, (char[4]){'%', 's', '\n'}};
static string s640 = {35, (char[35]){'C', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'f', 'i', 'n', 'd', ' ', 'p', 'r', 'o', 'c', ' ', '(', 'l', 'o', 'o', 'k', 'u', 'p', '_', 'n', 'a', 'm', 'e', ')', '\n'}};
static string s641 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s642 = {48, (char[48]){'T', 'o', 'o', ' ', 'f', 'e', 'w', ' ', 'a', 'r', 'g', 'u', 'm', 'e', 'n', 't', 's', ' ', 'p', 'r', 'o', 'v', 'i', 'd', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'i', 's', ' ', 'f', 'u', 'n', 'c', 't', 'i', 'o', 'n', ' ', 'c', 'a', 'l', 'l'}};
static string s643 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s644 = {49, (char[49]){'T', 'o', 'o', ' ', 'm', 'a', 'n', 'y', ' ', 'a', 'r', 'g', 'u', 'm', 'e', 'n', 't', 's', ' ', 'p', 'r', 'o', 'v', 'i', 'd', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'i', 's', ' ', 'f', 'u', 'n', 'c', 't', 'i', 'o', 'n', ' ', 'c', 'a', 'l', 'l'}};
static string s645 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s646 = {42, (char[42]){'t', 'o', 'o', ' ', 'm', 'a', 'n', 'y', ' ', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 's', 't', 'r', 'u', 'c', 't', ' ', 'i', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r'}};
static string s647 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s648 = {22, (char[22]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'f', 'o', 'r', ' ', 'p', 'o', 'i', 'n', 't', 'e', 'r', 's'}};
static string s649 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s650 = {18, (char[18]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'f', 'o', 'r', ' ', 'p', 'r', 'o', 'c'}};
static string s651 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s652 = {19, (char[19]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'f', 'o', 'r', ' ', 'a', 'r', 'r', 'a', 'y'}};
static string s653 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s654 = {28, (char[28]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'f', 'o', 'r', ' ', 'd', 'y', 'n', 'a', 'm', 'i', 'c', ' ', 'a', 'r', 'r', 'a', 'y', 's'}};
static string s655 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s656 = {20, (char[20]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'f', 'o', 'r', ' ', 'c', 'h', 'o', 'i', 'c', 'e'}};
static string s657 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s658 = {27, (char[27]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l'}};
static string s659 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s660 = {20, (char[20]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'f', 'o', 'r', ' ', 'c', 'u', 's', 't', 'o', 'm'}};
static string s661 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s662 = {23, (char[23]){'U', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n'}};
static string s663 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s664 = {69, (char[69]){'C', 'u', 's', 't', 'o', 'm', ' ', 'T', 'y', 'p', 'e', ' ', 'D', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 'f', 'o', 'u', 'n', 'd', ' ', 'i', 'n', ' ', 'v', 'a', 'r', 'i', 'a', 'b', 'l', 'e', ' ', 'd', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', 's'}};
static string s665 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s666 = {21, (char[21]){'T', 'y', 'p', 'e', ' ', 'i', 'n', 'f', 'e', 'r', 'e', 'n', 'c', 'e', ' ', 'f', 'a', 'i', 'l', 'e', 'd'}};
static string s667 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s668 = {16, (char[16]){'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'h', 'e', 'r', 'e'}};
static string s669 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s670 = {16, (char[16]){'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'h', 'e', 'r', 'e'}};
static string s671 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s672 = {16, (char[16]){'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'h', 'e', 'r', 'e'}};
static string s673 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s674 = {16, (char[16]){'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'h', 'e', 'r', 'e'}};
static string s675 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s676 = {16, (char[16]){'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'h', 'e', 'r', 'e'}};
static string s677 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s678 = {16, (char[16]){'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'h', 'e', 'r', 'e'}};
static string s679 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s680 = {16, (char[16]){'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'h', 'e', 'r', 'e'}};
static string s681 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s682 = {16, (char[16]){'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'h', 'e', 'r', 'e'}};
static string s683 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s684 = {73, (char[73]){'F', 'U', 'N', 'C', 'T', 'I', 'O', 'N', ' ', '\'', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', '_', 'i', 'n', 'n', 'e', 'r', '\'', ' ', 'N', 'O', 'T', ' ', 'M', 'E', 'A', 'N', 'T', ' ', 'T', 'O', ' ', 'B', 'E', ' ', 'U', 'S', 'E', 'D', ' ', 'W', 'I', 'T', 'H', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n', ' '}};
static string s685 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s686 = {73, (char[73]){'F', 'U', 'N', 'C', 'T', 'I', 'O', 'N', ' ', '\'', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', '_', 'i', 'n', 'n', 'e', 'r', '\'', ' ', 'N', 'O', 'T', ' ', 'M', 'E', 'A', 'N', 'T', ' ', 'T', 'O', ' ', 'B', 'E', ' ', 'U', 'S', 'E', 'D', ' ', 'W', 'I', 'T', 'H', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r', ' '}};
static string s687 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s688 = {70, (char[70]){'F', 'U', 'N', 'C', 'T', 'I', 'O', 'N', ' ', '\'', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', '_', 'i', 'n', 'n', 'e', 'r', '\'', ' ', 'N', 'O', 'T', ' ', 'M', 'E', 'A', 'N', 'T', ' ', 'T', 'O', ' ', 'B', 'E', ' ', 'U', 'S', 'E', 'D', ' ', 'W', 'I', 'T', 'H', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'r', 'o', 'c', ' '}};
static string s689 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s690 = {71, (char[71]){'F', 'U', 'N', 'C', 'T', 'I', 'O', 'N', ' ', '\'', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', '_', 'i', 'n', 'n', 'e', 'r', '\'', ' ', 'N', 'O', 'T', ' ', 'M', 'E', 'A', 'N', 'T', ' ', 'T', 'O', ' ', 'B', 'E', ' ', 'U', 'S', 'E', 'D', ' ', 'W', 'I', 'T', 'H', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y', ' '}};
static string s691 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s692 = {79, (char[79]){'F', 'U', 'N', 'C', 'T', 'I', 'O', 'N', ' ', '\'', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', '_', 'i', 'n', 'n', 'e', 'r', '\'', ' ', 'N', 'O', 'T', ' ', 'M', 'E', 'A', 'N', 'T', ' ', 'T', 'O', ' ', 'B', 'E', ' ', 'U', 'S', 'E', 'D', ' ', 'W', 'I', 'T', 'H', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y', ' '}};
static string s693 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s694 = {72, (char[72]){'F', 'U', 'N', 'C', 'T', 'I', 'O', 'N', ' ', '\'', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', '_', 'i', 'n', 'n', 'e', 'r', '\'', ' ', 'N', 'O', 'T', ' ', 'M', 'E', 'A', 'N', 'T', ' ', 'T', 'O', ' ', 'B', 'E', ' ', 'U', 'S', 'E', 'D', ' ', 'W', 'I', 'T', 'H', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e', ' '}};
static string s695 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s696 = {77, (char[77]){'F', 'U', 'N', 'C', 'T', 'I', 'O', 'N', ' ', '\'', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', '_', 'i', 'n', 'n', 'e', 'r', '\'', ' ', 'N', 'O', 'T', ' ', 'M', 'E', 'A', 'N', 'T', ' ', 'T', 'O', ' ', 'B', 'E', ' ', 'U', 'S', 'E', 'D', ' ', 'W', 'I', 'T', 'H', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l', ' '}};
static string s697 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s698 = {72, (char[72]){'F', 'U', 'N', 'C', 'T', 'I', 'O', 'N', ' ', '\'', 'g', 'e', 't', '_', 't', 'y', 'p', 'e', '_', 'u', 'n', 'k', 'n', 'o', 'w', 'n', '_', 'i', 'n', 'n', 'e', 'r', '\'', ' ', 'N', 'O', 'T', ' ', 'M', 'E', 'A', 'N', 'T', ' ', 'T', 'O', ' ', 'B', 'E', ' ', 'U', 'S', 'E', 'D', ' ', 'W', 'I', 'T', 'H', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', ' '}};
static string s699 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s700 = {56, (char[56]){'t', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'm', 'a', 't', 'c', 'h', ' ', 's', 'u', 'b', 'j', 'e', 'c', 't', ' ', 'h', 'a', 's', ' ', 'n', 'o', 't', ' ', 'b', 'e', 'e', 'n', ' ', 'r', 'e', 's', 'o', 'l', 'v', 'e', 'd', ' ', 's', 'u', 'c', 'c', 'e', 's', 's', 'f', 'u', 'l', 'l', 'y'}};
static string s701 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s702 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n', ' ', 'h', 'e', 'r', 'e'}};
static string s703 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s704 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r', ' ', 'h', 'e', 'r', 'e'}};
static string s705 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s706 = {25, (char[25]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'r', 'o', 'c', ' ', 'h', 'e', 'r', 'e'}};
static string s707 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s708 = {26, (char[26]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y', ' ', 'h', 'e', 'r', 'e'}};
static string s709 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s710 = {34, (char[34]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y', ' ', 'h', 'e', 'r', 'e'}};
static string s711 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s712 = {21, (char[21]){'T', 'y', 'p', 'e', ' ', 'm', 'u', 's', 't', ' ', 'b', 'e', ' ', 'a', ' ', 'c', 'h', 'o', 'i', 'c', 'e'}};
static string s713 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s714 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'h', 'e', 'r', 'e'}};
static string s715 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s716 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'h', 'e', 'r', 'e'}};
static string s717 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s718 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n', ' ', 'h', 'e', 'r', 'e'}};
static string s719 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s720 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r', ' ', 'h', 'e', 'r', 'e'}};
static string s721 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s722 = {25, (char[25]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'r', 'o', 'c', ' ', 'h', 'e', 'r', 'e'}};
static string s723 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s724 = {26, (char[26]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y', ' ', 'h', 'e', 'r', 'e'}};
static string s725 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s726 = {34, (char[34]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y', ' ', 'h', 'e', 'r', 'e'}};
static string s727 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s728 = {51, (char[51]){'T', 'y', 'p', 'e', ' ', 'm', 'u', 's', 't', ' ', 'b', 'e', ' ', 'a', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', ' ', '(', 'n', 'o', 't', ' ', 'a', ' ', 't', 'y', 'p', 'e', ' ', 'd', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ')'}};
static string s729 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s730 = {51, (char[51]){'T', 'y', 'p', 'e', ' ', 'm', 'u', 's', 't', ' ', 'b', 'e', ' ', 'a', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', ' ', '(', 'n', 'o', 't', ' ', 'a', ' ', 't', 'y', 'p', 'e', ' ', 'd', 'e', 'c', 'l', 'a', 'r', 'a', 't', 'i', 'o', 'n', ')'}};
static string s731 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s732 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'h', 'e', 'r', 'e'}};
static string s733 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s734 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n', ' ', 'h', 'e', 'r', 'e'}};
static string s735 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s736 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'o', 'i', 'n', 't', 'e', 'r', ' ', 'h', 'e', 'r', 'e'}};
static string s737 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s738 = {25, (char[25]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'r', 'o', 'c', ' ', 'h', 'e', 'r', 'e'}};
static string s739 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s740 = {26, (char[26]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y', ' ', 'h', 'e', 'r', 'e'}};
static string s741 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s742 = {34, (char[34]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y', ' ', 'h', 'e', 'r', 'e'}};
static string s743 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s744 = {21, (char[21]){'T', 'y', 'p', 'e', ' ', 'm', 'u', 's', 't', ' ', 'b', 'e', ' ', 'a', ' ', 'c', 'h', 'o', 'i', 'c', 'e'}};
static string s745 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s746 = {27, (char[27]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', ' ', 'h', 'e', 'r', 'e'}};
static string s747 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s748 = {28, (char[28]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'g', 'e', 't', ' ', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'h', 'e', 'r', 'e'}};
static string s749 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s750 = {79, (char[79]){'T', 'y', 'p', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 's', 't', 'o', 'r', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'a', 's', 't', '.', 't', 'y', 'p', 'e', 's', ' ', 'a', 'r', 'r', 'a', 'y', ' ', 'a', 's', ' ', 'i', 't', 's', ' ', 'n', 'o', 't', ' ', 'a', ' ', 'u', 's', 'e', 'r', ' ', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 't', 'y', 'p', 'e'}};
static string s751 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s752 = {79, (char[79]){'T', 'y', 'p', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 's', 't', 'o', 'r', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'a', 's', 't', '.', 't', 'y', 'p', 'e', 's', ' ', 'a', 'r', 'r', 'a', 'y', ' ', 'a', 's', ' ', 'i', 't', 's', ' ', 'n', 'o', 't', ' ', 'a', ' ', 'u', 's', 'e', 'r', ' ', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 't', 'y', 'p', 'e'}};
static string s753 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s754 = {79, (char[79]){'T', 'y', 'p', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 's', 't', 'o', 'r', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'a', 's', 't', '.', 't', 'y', 'p', 'e', 's', ' ', 'a', 'r', 'r', 'a', 'y', ' ', 'a', 's', ' ', 'i', 't', 's', ' ', 'n', 'o', 't', ' ', 'a', ' ', 'u', 's', 'e', 'r', ' ', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 't', 'y', 'p', 'e'}};
static string s755 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s756 = {79, (char[79]){'T', 'y', 'p', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 's', 't', 'o', 'r', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'a', 's', 't', '.', 't', 'y', 'p', 'e', 's', ' ', 'a', 'r', 'r', 'a', 'y', ' ', 'a', 's', ' ', 'i', 't', 's', ' ', 'n', 'o', 't', ' ', 'a', ' ', 'u', 's', 'e', 'r', ' ', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 't', 'y', 'p', 'e'}};
static string s757 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s758 = {79, (char[79]){'T', 'y', 'p', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 's', 't', 'o', 'r', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'a', 's', 't', '.', 't', 'y', 'p', 'e', 's', ' ', 'a', 'r', 'r', 'a', 'y', ' ', 'a', 's', ' ', 'i', 't', 's', ' ', 'n', 'o', 't', ' ', 'a', ' ', 'u', 's', 'e', 'r', ' ', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 't', 'y', 'p', 'e'}};
static string s759 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s760 = {79, (char[79]){'T', 'y', 'p', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 's', 't', 'o', 'r', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'a', 's', 't', '.', 't', 'y', 'p', 'e', 's', ' ', 'a', 'r', 'r', 'a', 'y', ' ', 'a', 's', ' ', 'i', 't', 's', ' ', 'n', 'o', 't', ' ', 'a', ' ', 'u', 's', 'e', 'r', ' ', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 't', 'y', 'p', 'e'}};
static string s761 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s762 = {79, (char[79]){'T', 'y', 'p', 'e', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 's', 't', 'o', 'r', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'a', 's', 't', '.', 't', 'y', 'p', 'e', 's', ' ', 'a', 'r', 'r', 'a', 'y', ' ', 'a', 's', ' ', 'i', 't', 's', ' ', 'n', 'o', 't', ' ', 'a', ' ', 'u', 's', 'e', 'r', ' ', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 't', 'y', 'p', 'e'}};
static string s763 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s764 = {11, (char[11]){'_', '_', 'B', 'U', 'I', 'L', 'T', 'I', 'N', '_', '_'}};
static string s765 = {27, (char[27]){'U', 'n', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 'T', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'M', 'a', 't', 'c', 'h', ' ', 'a', 'r', 'm'}};
static string s766 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s767 = {27, (char[27]){'U', 'n', 'd', 'e', 'f', 'i', 'n', 'e', 'd', ' ', 'T', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'M', 'a', 't', 'c', 'h', ' ', 'a', 'r', 'm'}};
static string s768 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s769 = {53, (char[53]){'R', 'e', 's', 'e', 'r', 'v', 'e', '_', 'S', 't', 'a', 't', 'e', 'm', 'e', 'n', 't', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 'p', 'r', 'e', 's', 'e', 'n', 't', ' ', 'i', 'n', ' ', 'a', ' ', 'f', 'o', 'r', ' ', 'i', 'n', 'i', 't'}};
static string s770 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s771 = {44, (char[44]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'p', 'u', 't', ' ', 'T', 'y', 'p', 'e', '_', 'B', 'u', 'i', 'l', 't', 'i', 'n', ' ', 'i', 'n', ' ', 'a', ' ', 'm', 'a', 't', 'c', 'h', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s772 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s773 = {41, (char[41]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'p', 'u', 't', ' ', 'T', 'y', 'p', 'e', '_', 'P', 'r', 'o', 'c', ' ', 'i', 'n', ' ', 'a', ' ', 'm', 'a', 't', 'c', 'h', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s774 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s775 = {42, (char[42]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'p', 'u', 't', ' ', 'T', 'y', 'p', 'e', '_', 'A', 'r', 'r', 'a', 'y', ' ', 'i', 'n', ' ', 'a', ' ', 'm', 'a', 't', 'c', 'h', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s776 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s777 = {50, (char[50]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'p', 'u', 't', ' ', 'T', 'y', 'p', 'e', '_', 'D', 'y', 'n', 'a', 'm', 'i', 'c', '_', 'A', 'r', 'r', 'a', 'y', ' ', 'i', 'n', ' ', 'a', ' ', 'm', 'a', 't', 'c', 'h', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s778 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s779 = {43, (char[43]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'p', 'u', 't', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e', ' ', 'i', 'n', ' ', 'a', ' ', 'm', 'a', 't', 'c', 'h', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s780 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s781 = {48, (char[48]){'C', 'a', 'n', 'n', 'o', 't', ' ', 'p', 'u', 't', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'u', 's', 't', 'o', 'm', '_', 'D', 'e', 'c', 'l', ' ', 'i', 'n', ' ', 'a', ' ', 'm', 'a', 't', 'c', 'h', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't'}};
static string s782 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s783 = {0, (char[0]){}};
static string s784 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s785 = {0, (char[0]){}};
static string s786 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s787 = {58, (char[58]){'M', 'a', 't', 'c', 'h', ' ', 'a', 'r', 'm', ' ', 'd', 'o', 'e', 's', ' ', 'n', 'o', 't', ' ', 'n', 'a', 'm', 'e', ' ', 'a', ' ', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'a', 'r', 'g', 'u', 'm', 'e', 'n', 't', ' ', 't', 'y', 'p', 'e'}};
static string s788 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s789 = {52, (char[52]){'M', 'a', 't', 'c', 'h', ' ', 'a', 'r', 'm', 's', ' ', 'a', 'r', 'e', ' ', 'n', 'o', 't', ' ', 'e', 'x', 'h', 'a', 'u', 's', 't', 'i', 'v', 'e', ' ', 'f', 'o', 'r', ' ', 'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'a', 'r', 'g', 'u', 'm', 'e', 'n', 't', 's'}};
static string s790 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s791 = {42, (char[42]){'m', 'a', 't', 'c', 'h', ' ', 'a', 'r', 'm', 's', ' ', 'd', 'o', ' ', 'n', 'o', 't', ' ', 'm', 'a', 't', 'c', 'h', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', ' ', 'f', 'i', 'e', 'l', 'd', 's'}};
static string s792 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s793 = {84, (char[84]){'M', 'a', 't', 'c', 'h', ' ', 'a', 'r', 'm', 's', ' ', 'a', 'r', 'e', ' ', 'n', 'o', 't', ' ', 'e', 'x', 'h', 'a', 'u', 's', 't', 'i', 'v', 'e', ',', ' ', 'n', 'e', 'e', 'd', 's', ' ', 't', 'o', ' ', 'c', 'o', 'v', 'e', 'r', ' ', 'a', 'l', 'l', ' ', 'a', 'r', 'm', 's', ' ', 'o', 'f', ' ', 't', 'h', 'e', ' ', 'u', 'n', 'd', 'e', 'r', 'l', 'y', 'i', 'n', 'g', ' ', 'C', 'h', 'o', 'i', 'c', 'e', ' ', 'T', 'y', 'p', 'e'}};
static string s794 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s795 = {39, (char[39]){'C', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'f', 'i', 'n', 'd', ' ', 'a', 'r', 'm', ' ', 'i', 'n', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 'd', 'e', 'f', 'i', 'n', 'i', 't', 'i', 'o', 'n'}};
static string s796 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s797 = {4, (char[4]){'%', 's', '\n'}};
static string s798 = {35, (char[35]){'C', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'f', 'i', 'n', 'd', ' ', 'p', 'r', 'o', 'c', ' ', '(', 'l', 'o', 'o', 'k', 'u', 'p', '_', 'n', 'a', 'm', 'e', ')', '\n'}};
static string s799 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s800 = {55, (char[55]){'.', '/', '%', 's', ':', '%', 'd', ':', '%', 'd', ':', ' ', 'W', 'A', 'R', 'N', 'I', 'N', 'G', ':', ' ', 'r', 'e', 's', 'u', 'l', 't', ' ', 'f', 'o', 'r', ' ', 'c', 'a', 'l', 'l', ' ', '\'', '%', 's', '\'', ' ', 'i', 's', ' ', 'n', 'o', 't', ' ', 'u', 's', 'e', 'd', '\n'}};
static string s801 = {79, (char[79]){'R', 'e', 's', 'e', 'r', 'v', 'e', '_', 'S', 't', 'a', 't', 'e', 'm', 'e', 'n', 't', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 'p', 'r', 'e', 's', 'e', 'n', 't', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'b', 'l', 'o', 'c', 'k', 'n', 'o', 'd', 'e', ' ', 'd', 'u', 'r', 'i', 'n', 'g', ' ', 's', 't', 'a', 't', 'i', 'c', ' ', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's'}};
static string s802 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s803 = {0, (char[0]){}};
static string s804 = {0, (char[0]){}};
static string s805 = {2, (char[2]){'u', '8'}};
static string s806 = {3, (char[3]){'u', '1', '6'}};
static string s807 = {3, (char[3]){'u', '3', '2'}};
static string s808 = {3, (char[3]){'u', '6', '4'}};
static string s809 = {2, (char[2]){'i', '8'}};
static string s810 = {3, (char[3]){'i', '1', '6'}};
static string s811 = {3, (char[3]){'i', '3', '2'}};
static string s812 = {3, (char[3]){'i', '6', '4'}};
static string s813 = {4, (char[4]){'b', 'o', 'o', 'l'}};
static string s814 = {6, (char[6]){'s', 't', 'r', 'i', 'n', 'g'}};
static string s815 = {8, (char[8]){'v', 'o', 'i', 'd', '_', 'p', 't', 'r'}};
static string s816 = {2, (char[2]){'u', '8'}};
static string s817 = {3, (char[3]){'u', '1', '6'}};
static string s818 = {3, (char[3]){'u', '3', '2'}};
static string s819 = {3, (char[3]){'u', '6', '4'}};
static string s820 = {2, (char[2]){'i', '8'}};
static string s821 = {3, (char[3]){'i', '1', '6'}};
static string s822 = {3, (char[3]){'i', '3', '2'}};
static string s823 = {3, (char[3]){'i', '6', '4'}};
static string s824 = {4, (char[4]){'b', 'o', 'o', 'l'}};
static string s825 = {6, (char[6]){'s', 't', 'r', 'i', 'n', 'g'}};
static string s826 = {8, (char[8]){'v', 'o', 'i', 'd', '_', 'p', 't', 'r'}};
static string s827 = {34, (char[34]){'U', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd', ' ', 'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'a', 'r', 'g', 'u', 'm', 'e', 'n', 't', ' ', 't', 'y', 'p', 'e'}};
static string s828 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s829 = {9, (char[9]){'g', 'e', 'n', 'e', 'r', 'a', 't', 'e', 'd'}};
static string s830 = {26, (char[26]){'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'p', 'r', 'o', 'c', ' ', 't', 'y', 'p', 'e', ' ', 'm', 'i', 's', 's', 'i', 'n', 'g'}};
static string s831 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s832 = {57, (char[57]){'T', 'o', 'o', ' ', 'f', 'e', 'w', ' ', 'a', 'r', 'g', 'u', 'm', 'e', 'n', 't', 's', ' ', 'p', 'r', 'o', 'v', 'i', 'd', 'e', 'd', ' ', 'i', 'n', ' ', 't', 'h', 'i', 's', ' ', 'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'f', 'u', 'n', 'c', 't', 'i', 'o', 'n', ' ', 'c', 'a', 'l', 'l'}};
static string s833 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s834 = {38, (char[38]){'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'e', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', ' ', 'm', 'i', 's', 's', 'i', 'n', 'g'}};
static string s835 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s836 = {38, (char[38]){'C', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'i', 'n', 'f', 'e', 'r', ' ', 'v', 'a', 'r', 'i', 'a', 'd', 'i', 'c', ' ', 'a', 'r', 'g', 'u', 'm', 'e', 'n', 't', ' ', 't', 'y', 'p', 'e'}};
static string s837 = {20, (char[20]){'s', 't', 'a', 't', 'i', 'c', '_', 'a', 'n', 'a', 'l', 'y', 's', 'i', 's', '.', 'l', 'a', 'c', 'e'}};
static string s838 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s839 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s840 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s841 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s842 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s843 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s844 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s845 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s846 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s847 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s848 = {61, (char[61]){'N', 'e', 'e', 'd', ' ', 't', 'o', ' ', 't', 'h', 'i', 'n', 'k', ' ', 'm', 'o', 'r', 'e', ' ', 'a', 'b', 'o', 'u', 't', ' ', 'h', 'o', 'w', ' ', 'a', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', 's', ' ', 'w', 'o', 'r', 'k', ' ', 'f', 'o', 'r', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's'}};
static string s849 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s850 = {15, (char[15]){'t', 'y', 'p', 'e', 'd', 'e', 'f', ' ', 's', 't', 'r', 'u', 'c', 't', ' '}};
static string s851 = {3, (char[3]){';', '\n'}};
static string s852 = {56, (char[56]){'N', 'e', 'e', 'd', ' ', 't', 'o', ' ', 't', 'h', 'i', 'n', 'k', ' ', 'm', 'o', 'r', 'e', ' ', 'a', 'b', 'o', 'u', 't', ' ', 'h', 'o', 'w', ' ', 'a', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', 's', ' ', 'w', 'o', 'r', 'k', ' ', 'f', 'o', 'r', ' ', 's', 't', 'r', 'u', 'c', 't', 's'}};
static string s853 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s854 = {15, (char[15]){'t', 'y', 'p', 'e', 'd', 'e', 'f', ' ', 's', 't', 'r', 'u', 'c', 't', ' '}};
static string s855 = {3, (char[3]){';', '\n'}};
static string s856 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s857 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s858 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s859 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s860 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s861 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s862 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s863 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s864 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s865 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s866 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s867 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s868 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s869 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s870 = {56, (char[56]){'N', 'e', 'e', 'd', ' ', 't', 'o', ' ', 't', 'h', 'i', 'n', 'k', ' ', 'm', 'o', 'r', 'e', ' ', 'a', 'b', 'o', 'u', 't', ' ', 'h', 'o', 'w', ' ', 'a', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', 's', ' ', 'w', 'o', 'r', 'k', ' ', 'f', 'o', 'r', ' ', 's', 't', 'r', 'u', 'c', 't', 's'}};
static string s871 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s872 = {7, (char[7]){'s', 't', 'r', 'u', 'c', 't', ' '}};
static string s873 = {4, (char[4]){' ', '{', '\n'}};
static string s874 = {11, (char[11]){'i', 'n', 't', ' ', '_', 't', 'a', 'g', ';', '\n'}};
static string s875 = {9, (char[9]){'u', 'n', 'i', 'o', 'n', ' ', '{', '\n'}};
static string s876 = {2, (char[2]){' ', '_'}};
static string s877 = {3, (char[3]){';', '\n'}};
static string s878 = {4, (char[4]){'}', ';', '\n'}};
static string s879 = {4, (char[4]){'}', ';', '\n'}};
static string s880 = {56, (char[56]){'N', 'e', 'e', 'd', ' ', 't', 'o', ' ', 't', 'h', 'i', 'n', 'k', ' ', 'm', 'o', 'r', 'e', ' ', 'a', 'b', 'o', 'u', 't', ' ', 'h', 'o', 'w', ' ', 'a', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', 's', ' ', 'w', 'o', 'r', 'k', ' ', 'f', 'o', 'r', ' ', 's', 't', 'r', 'u', 'c', 't', 's'}};
static string s881 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s882 = {7, (char[7]){'s', 't', 'r', 'u', 'c', 't', ' '}};
static string s883 = {4, (char[4]){' ', '{', '\n'}};
static string s884 = {3, (char[3]){';', '\n'}};
static string s885 = {4, (char[4]){'}', ';', '\n'}};
static string s886 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s887 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s888 = {85, (char[85]){'u', 'n', 'e', 'x', 'p', 'e', 'c', 't', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', ' ', 'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', ',', ' ', 'o', 'n', 'l', 'y', ' ', 'c', 'u', 's', 't', 'o', 'm', ' ', 't', 'y', 'p', 'e', 's', ' ', 'a', 'n', 'd', ' ', 'c', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'e', 'r', 'e'}};
static string s889 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s890 = {16, (char[16]){'t', 'y', 'p', 'e', 'd', 'e', 'f', ' ', 'e', 'n', 'u', 'm', ' ', '{', '\n'}};
static string s891 = {15, (char[15]){' ', ' ', ' ', 'f', 'a', 'l', 's', 'e', ' ', '=', ' ', '0', ',', '\n'}};
static string s892 = {13, (char[13]){' ', ' ', ' ', 't', 'r', 'u', 'e', ' ', '=', ' ', '1', '\n'}};
static string s893 = {11, (char[11]){'}', ' ', '_', '_', 'B', 'o', 'o', 'l', ';', '\n'}};
static string s894 = {16, (char[16]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'N', 'U', 'L', 'L', ' ', '0', '\n'}};
static string s895 = {21, (char[21]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'b', 'o', 'o', 'l', ' ', '_', '_', 'B', 'o', 'o', 'l', '\n'}};
static string s896 = {21, (char[21]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'f', 'a', 'l', 's', 'e', ' ', 'f', 'a', 'l', 's', 'e', '\n'}};
static string s897 = {19, (char[19]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 't', 'r', 'u', 'e', ' ', 't', 'r', 'u', 'e', '\n'}};
static string s898 = {42, (char[42]){'e', 'x', 't', 'e', 'r', 'n', ' ', 'i', 'n', 't', ' ', 'p', 'r', 'i', 'n', 't', 'f', '(', 'c', 'o', 'n', 's', 't', ' ', 'c', 'h', 'a', 'r', '*', ' ', 'f', 'm', 't', ',', ' ', '.', '.', '.', ')', ';', '\n'}};
static string s899 = {57, (char[57]){'e', 'x', 't', 'e', 'r', 'n', ' ', 'i', 'n', 't', ' ', 's', 'p', 'r', 'i', 'n', 't', 'f', '(', 'c', 'h', 'a', 'r', '*', ' ', 's', 't', 'r', ',', ' ', 'c', 'o', 'n', 's', 't', ' ', 'c', 'h', 'a', 'r', '*', ' ', 'f', 'o', 'r', 'm', 'a', 't', ',', ' ', '.', '.', '.', ')', ';', '\n'}};
static string s900 = {16, (char[16]){'v', 'o', 'i', 'd', ' ', '_', 's', 't', 'a', 'r', 't', '(', ')', ';', '\n'}};
static string s901 = {4, (char[4]){'m', 'a', 'i', 'n'}};
static string s902 = {16, (char[16]){'v', 'o', 'i', 'd', ' ', '_', 'l', 'a', 'c', 'e', '_', 'm', 'a', 'i', 'n', '('}};
static string s903 = {13, (char[13]){'\t', '_', 'l', 'a', 'c', 'e', '_', 'm', 'a', 'i', 'n', '('}};
static string s904 = {4, (char[4]){'a', 'r', 'g', 'v'}};
static string s905 = {6, (char[6]){'c', 'h', 'a', 'r', '*', '*'}};
static string s906 = {2, (char[2]){',', ' '}};
static string s907 = {2, (char[2]){',', ' '}};
static string s908 = {4, (char[4]){')', ';', '\n'}};
static string s909 = {3, (char[3]){';', '\n'}};
static string s910 = {5, (char[5]){'v', 'o', 'i', 'd', ' '}};
static string s911 = {2, (char[2]){',', ' '}};
static string s912 = {2, (char[2]){',', ' '}};
static string s913 = {2, (char[2]){'*', ' '}};
static string s914 = {19, (char[19]){',', ' ', 'i', 'n', 't', ' ', '_', '_', 'l', 'a', 'c', 'e', '_', 'c', 'o', 'u', 'n', 't', '_'}};
static string s915 = {4, (char[4]){')', ';', '\n'}};
static string s916 = {14, (char[14]){'s', 't', 'a', 't', 'i', 'c', ' ', 's', 't', 'r', 'i', 'n', 'g', ' '}};
static string s917 = {4, (char[4]){' ', '=', ' ', '{'}};
static string s918 = {8, (char[8]){',', ' ', '(', 'c', 'h', 'a', 'r', '['}};
static string s919 = {3, (char[3]){']', ')', '{'}};
static string s920 = {1, (char[1]){'\''}};
static string s921 = {1, (char[1]){'\''}};
static string s922 = {2, (char[2]){',', ' '}};
static string s923 = {5, (char[5]){'}', '}', ';', '\n'}};
static string s924 = {35, (char[35]){'i', 'n', 't', ' ', 'm', 'a', 'i', 'n', '(', 'i', 'n', 't', ' ', 'a', 'r', 'g', 'c', ',', ' ', 'c', 'h', 'a', 'r', '*', '*', ' ', 'a', 'r', 'g', 'v', ')', ' ', '{', '\n'}};
static string s925 = {5, (char[5]){'}', '\n', '\n'}};
static string s926 = {2, (char[2]){'c', 'c'}};
static string s927 = {8, (char[8]){'-', 's', 't', 'd', '=', 'c', '9', '9'}};
static string s928 = {12, (char[12]){'-', 'f', 'n', 'o', '-', 'b', 'u', 'i', 'l', 't', 'i', 'n'}};
static string s929 = {5, (char[5]){'-', 'g', 'g', 'd', 'b'}};
static string s930 = {5, (char[5]){'o', 'u', 't', '.', 'c'}};
static string s931 = {2, (char[2]){'-', 'o'}};
static string s932 = {3, (char[3]){'o', 'u', 't'}};
static string s933 = {2, (char[2]){'c', 'c'}};
static string s934 = {4, (char[4]){' ', ' ', ' ', ' '}};
static string s935 = {6, (char[6]){'e', 'x', 't', 'e', 'r', 'n'}};
static string s936 = {6, (char[6]){'s', 't', 'a', 't', 'i', 'c'}};
static string s937 = {5, (char[5]){'c', 'o', 'n', 's', 't'}};
static string s938 = {65, (char[65]){'U', 'n', 'k', 'n', 'o', 'w', 'n', ' ', 'a', 't', 't', 'r', 'i', 'b', 'u', 't', 'e', ' ', 's', 'u', 'p', 'p', 'l', 'i', 'e', 'd', ' ', 'h', 'e', 'r', 'e', ' ', '(', 't', 'h', 'i', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'h', 'a', 'v', 'e', ' ', 'f', 'a', 'i', 'l', 'e', 'd', ' ', 'e', 'a', 'r', 'l', 'i', 'e', 'r', ')'}};
static string s939 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s940 = {35, (char[35]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'A', 'R', 'R', 'A', 'Y', '_', 'I', 'N', 'I', 'T', 'I', 'A', 'L', '_', 'C', 'A', 'P', 'A', 'C', 'I', 'T', 'Y', ' ', '1', '0', '\n'}};
static string s941 = {18, (char[18]){'t', 'y', 'p', 'e', 'd', 'e', 'f', ' ', 's', 't', 'r', 'u', 'c', 't', ' ', '{', '\n'}};
static string s942 = {30, (char[30]){' ', ' ', ' ', ' ', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ';', '\n'}};
static string s943 = {25, (char[25]){' ', ' ', ' ', ' ', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 's', 'i', 'z', 'e', ';', '\n'}};
static string s944 = {29, (char[29]){' ', ' ', ' ', ' ', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ';', '\n'}};
static string s945 = {18, (char[18]){' ', ' ', ' ', ' ', 'c', 'h', 'a', 'r', ' ', 'd', 'a', 't', 'a', '[', ']', ';', '\n'}};
static string s946 = {19, (char[19]){'}', ' ', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', ';', '\n'}};
static string s947 = {567, (char[567]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'a', 'p', 'p', 'e', 'n', 'd', '(', 'D', 'A', ',', ' ', 'I', 'T', 'E', 'M', ')', ' ', 'd', 'o', ' ', '{', ' ', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ' ', '=', ' ', 'g', 'e', 't', '_', 'm', 'e', 't', 'a', '(', 'D', 'A', ')', ';', ' ', 'i', 'f', ' ', '(', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', ' ', '>', '=', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ')', ' ', '{', ' ', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 'n', 'e', 'w', '_', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '=', ' ', '(', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '=', '=', ' ', '0', ')', ' ', '?', ' ', 'A', 'R', 'R', 'A', 'Y', '_', 'I', 'N', 'I', 'T', 'I', 'A', 'L', '_', 'C', 'A', 'P', 'A', 'C', 'I', 'T', 'Y', ' ', ':', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '*', ' ', '2', ';', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ' ', '=', ' ', '(', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ')', ' ', 'r', 'e', 'a', 'l', 'l', 'o', 'c', '(', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ',', ' ', 's', 'i', 'z', 'e', 'o', 'f', '(', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', ')', ' ', '+', ' ', 'n', 'e', 'w', '_', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ')', ';', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '=', ' ', 'n', 'e', 'w', '_', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ';', ' ', 'v', 'o', 'i', 'd', '*', '*', ' ', 't', 'm', 'p', ' ', '=', ' ', '(', 'v', 'o', 'i', 'd', '*', '*', ')', '&', 'D', 'A', ';', ' ', '*', 't', 'm', 'p', ' ', '=', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'd', 'a', 't', 'a', ';', ' ', '}', ' ', 'm', 'e', 'm', 'c', 'p', 'y', '(', '(', 'c', 'h', 'a', 'r', '*', ')', 'D', 'A', ' ', '+', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', ' ', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ',', ' ', '&', 'I', 'T', 'E', 'M', ',', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ')', ';', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', '+', '+', ';', ' ', '}', ' ', 'w', 'h', 'i', 'l', 'e', '(', '0', ')', ';', '\n'}};
static string s948 = {767, (char[767]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'i', 'n', 's', 'e', 'r', 't', '(', 'D', 'A', ',', ' ', 'I', 'T', 'E', 'M', ',', ' ', 'I', 'N', 'D', 'E', 'X', ')', ' ', 'd', 'o', ' ', '{', ' ', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ' ', '=', ' ', 'g', 'e', 't', '_', 'm', 'e', 't', 'a', '(', 'D', 'A', ')', ';', ' ', 'i', 'f', ' ', '(', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', ' ', '>', '=', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ')', ' ', '{', ' ', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 'n', 'e', 'w', '_', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '=', ' ', '(', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '=', '=', ' ', '0', ')', ' ', '?', ' ', 'A', 'R', 'R', 'A', 'Y', '_', 'I', 'N', 'I', 'T', 'I', 'A', 'L', '_', 'C', 'A', 'P', 'A', 'C', 'I', 'T', 'Y', ' ', ':', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '*', ' ', '2', ';', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ' ', '=', ' ', '(', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ')', ' ', 'r', 'e', 'a', 'l', 'l', 'o', 'c', '(', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ',', ' ', 's', 'i', 'z', 'e', 'o', 'f', '(', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', ')', ' ', '+', ' ', 'n', 'e', 'w', '_', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ')', ';', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '=', ' ', 'n', 'e', 'w', '_', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ';', ' ', 'v', 'o', 'i', 'd', '*', '*', ' ', 't', 'm', 'p', ' ', '=', ' ', '(', 'v', 'o', 'i', 'd', '*', '*', ')', '&', 'D', 'A', ';', ' ', '*', 't', 'm', 'p', ' ', '=', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 'd', 'a', 't', 'a', ';', ' ', '}', ' ', 'c', 'h', 'a', 'r', '*', ' ', 'd', 'a', 't', 'a', ' ', '=', ' ', '(', 'c', 'h', 'a', 'r', '*', ')', 'D', 'A', ';', ' ', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 'i', 't', 'e', 'm', '_', 's', 'i', 'z', 'e', ' ', '=', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ';', ' ', 'f', 'o', 'r', ' ', '(', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 'i', ' ', '=', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', ';', ' ', 'i', ' ', '>', ' ', 'I', 'N', 'D', 'E', 'X', ';', ' ', 'i', '-', '-', ')', ' ', '{', ' ', 'm', 'e', 'm', 'm', 'o', 'v', 'e', '(', 'd', 'a', 't', 'a', ' ', '+', ' ', 'i', ' ', '*', ' ', 'i', 't', 'e', 'm', '_', 's', 'i', 'z', 'e', ',', ' ', 'd', 'a', 't', 'a', ' ', '+', ' ', '(', 'i', ' ', '-', ' ', '1', ')', ' ', '*', ' ', 'i', 't', 'e', 'm', '_', 's', 'i', 'z', 'e', ',', ' ', 'i', 't', 'e', 'm', '_', 's', 'i', 'z', 'e', ')', ';', ' ', '}', ' ', 'm', 'e', 'm', 'c', 'p', 'y', '(', '(', 'c', 'h', 'a', 'r', '*', ')', 'D', 'A', ' ', '+', ' ', 'I', 'N', 'D', 'E', 'X', ' ', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ',', ' ', '&', 'I', 'T', 'E', 'M', ',', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ')', ';', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', '+', '+', ';', ' ', '}', ' ', 'w', 'h', 'i', 'l', 'e', '(', '0', ')', ';', '\n'}};
static string s949 = {53, (char[53]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'a', 'r', 'r', 'a', 'y', '_', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', '(', 'D', 'A', ')', ' ', 'g', 'e', 't', '_', 'm', 'e', 't', 'a', '(', 'D', 'A', ')', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', '\n'}};
static string s950 = {190, (char[190]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'f', 'o', 'r', 'e', 'a', 'c', 'h', '(', 'T', 'Y', 'P', 'E', ',', ' ', 'I', 'T', 'E', 'M', ',', ' ', 'D', 'A', ')', ' ', 'f', 'o', 'r', ' ', '(', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'i', ' ', '=', ' ', '0', ',', ' ', 'n', 'e', 'x', 't', ' ', '=', ' ', '1', ';', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'i', ' ', '<', ' ', 'a', 'r', 'r', 'a', 'y', '_', 's', 'i', 'z', 'e', '(', '(', 'v', 'o', 'i', 'd', '*', '*', ')', '&', 'D', 'A', ')', ';', ' ', 'n', 'e', 'x', 't', ' ', '=', ' ', '!', 'n', 'e', 'x', 't', ',', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'i', '+', '+', ')', ' ', 'f', 'o', 'r', '(', 'T', 'Y', 'P', 'E', ' ', 'I', 'T', 'E', 'M', ' ', '=', ' ', 'D', 'A', '[', 'a', 'r', 'r', 'a', 'y', '_', 'i', ']', ';', ' ', 'n', 'e', 'x', 't', ';', ' ', 'n', 'e', 'x', 't', ' ', '=', ' ', '!', 'n', 'e', 'x', 't', ')', '\n'}};
static string s951 = {59, (char[59]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'n', 'e', 'w', '(', 'T', 'Y', 'P', 'E', ')', ' ', '(', 'T', 'Y', 'P', 'E', '*', ')', '(', '_', 'a', 'r', 'r', 'a', 'y', '_', 'n', 'e', 'w', '(', 's', 'i', 'z', 'e', 'o', 'f', '(', 'T', 'Y', 'P', 'E', ')', ')', ')', '\n'}};
static string s952 = {49, (char[49]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'a', 'r', 'r', 'a', 'y', '_', 's', 'i', 'z', 'e', '(', 'D', 'A', ')', ' ', '_', 'a', 'r', 'r', 'a', 'y', '_', 's', 'i', 'z', 'e', '(', '(', 'v', 'o', 'i', 'd', '*', '*', ')', '&', 'D', 'A', ')', '\n'}};
static string s953 = {65, (char[65]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'r', 'e', 's', 'i', 'z', 'e', '(', 'D', 'A', ',', ' ', 'S', 'I', 'Z', 'E', ')', ' ', '_', 'a', 'r', 'r', 'a', 'y', '_', 'r', 'e', 's', 'i', 'z', 'e', '(', '(', 'v', 'o', 'i', 'd', '*', '*', ')', '&', 'D', 'A', ',', ' ', 'S', 'I', 'Z', 'E', ')', '\n'}};
static string s954 = {102, (char[102]){'#', 'd', 'e', 'f', 'i', 'n', 'e', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'f', 'r', 'e', 'e', '(', 'D', 'A', ')', ' ', 'd', 'o', ' ', '{', ' ', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ' ', '=', ' ', 'g', 'e', 't', '_', 'm', 'e', 't', 'a', '(', 'D', 'A', ')', ';', ' ', 'f', 'r', 'e', 'e', '(', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ')', ';', ' ', '}', ' ', 'w', 'h', 'i', 'l', 'e', '(', '0', ')', ';', '\n'}};
static string s955 = {43, (char[43]){'v', 'o', 'i', 'd', '*', ' ', '_', 'a', 'r', 'r', 'a', 'y', '_', 'n', 'e', 'w', '(', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ')', '\n'}};
static string s956 = {3, (char[3]){'{', '\n'}};
static string s957 = {118, (char[118]){' ', ' ', ' ', ' ', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ' ', 'm', 'e', 't', 'a', ' ', '=', ' ', '(', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ')', ' ', 'c', 'a', 'l', 'l', 'o', 'c', '(', '1', ',', ' ', 's', 'i', 'z', 'e', 'o', 'f', '(', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', ')', ' ', '+', ' ', 'A', 'R', 'R', 'A', 'Y', '_', 'I', 'N', 'I', 'T', 'I', 'A', 'L', '_', 'C', 'A', 'P', 'A', 'C', 'I', 'T', 'Y', ' ', '*', ' ', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ')', ';', '\n'}};
static string s958 = {34, (char[34]){' ', ' ', ' ', ' ', 'm', 'e', 't', 'a', '-', '>', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ' ', '=', ' ', 't', 'y', 'p', 'e', '_', 's', 'i', 'z', 'e', ';', '\n'}};
static string s959 = {21, (char[21]){' ', ' ', ' ', ' ', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', ' ', '=', ' ', '0', ';', '\n'}};
static string s960 = {25, (char[25]){' ', ' ', ' ', ' ', 'm', 'e', 't', 'a', '-', '>', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', '=', ' ', '0', ';', '\n'}};
static string s961 = {24, (char[24]){' ', ' ', ' ', ' ', 'r', 'e', 't', 'u', 'r', 'n', ' ', 'm', 'e', 't', 'a', '-', '>', 'd', 'a', 't', 'a', ';', '\n'}};
static string s962 = {3, (char[3]){'}', '\n'}};
static string s963 = {36, (char[36]){'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ' ', 'g', 'e', 't', '_', 'm', 'e', 't', 'a', '(', 'v', 'o', 'i', 'd', '*', ' ', 'd', 'a', ')', '\n'}};
static string s964 = {3, (char[3]){'{', '\n'}};
static string s965 = {67, (char[67]){' ', ' ', ' ', ' ', 'r', 'e', 't', 'u', 'r', 'n', ' ', '(', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ')', '(', '(', 'c', 'h', 'a', 'r', '*', ')', 'd', 'a', ' ', '-', ' ', 's', 'i', 'z', 'e', 'o', 'f', '(', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', ')', ')', ';', '\n'}};
static string s966 = {3, (char[3]){'}', '\n'}};
static string s967 = {38, (char[38]){'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'l', 'o', 'n', 'g', ' ', '_', 'a', 'r', 'r', 'a', 'y', '_', 's', 'i', 'z', 'e', '(', 'v', 'o', 'i', 'd', '*', '*', ' ', 'd', 'a', ')', '\n'}};
static string s968 = {3, (char[3]){'{', '\n'}};
static string s969 = {49, (char[49]){' ', ' ', ' ', ' ', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ' ', '=', ' ', 'g', 'e', 't', '_', 'm', 'e', 't', 'a', '(', '*', 'd', 'a', ')', ';', '\n'}};
static string s970 = {30, (char[30]){' ', ' ', ' ', ' ', 'r', 'e', 't', 'u', 'r', 'n', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', ';', '\n'}};
static string s971 = {3, (char[3]){'}', '\n'}};
static string s972 = {52, (char[52]){'v', 'o', 'i', 'd', ' ', '_', 'a', 'r', 'r', 'a', 'y', '_', 'r', 'e', 's', 'i', 'z', 'e', '(', 'v', 'o', 'i', 'd', '*', '*', ' ', 'd', 'a', ',', ' ', 'u', 'n', 's', 'i', 'g', 'n', 'e', 'd', ' ', 'i', 'n', 't', ' ', 'l', 'e', 'n', 'g', 't', 'h', ')', '\n'}};
static string s973 = {3, (char[3]){'{', '\n'}};
static string s974 = {49, (char[49]){' ', ' ', ' ', ' ', 'A', 'r', 'r', 'a', 'y', '_', 'M', 'e', 't', 'a', 'd', 'a', 't', 'a', '*', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', ' ', '=', ' ', 'g', 'e', 't', '_', 'm', 'e', 't', 'a', '(', '*', 'd', 'a', ')', ';', '\n'}};
static string s975 = {32, (char[32]){' ', ' ', ' ', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'm', 'e', 't', 'a', '-', '>', 's', 'i', 'z', 'e', ' ', '=', ' ', 'l', 'e', 'n', 'g', 't', 'h', ';', '\n'}};
static string s976 = {3, (char[3]){'}', '\n'}};
static string s977 = {4, (char[4]){'m', 'a', 'i', 'n'}};
static string s978 = {5, (char[5]){'v', 'o', 'i', 'd', ' '}};
static string s979 = {1, (char[1]){'('}};
static string s980 = {2, (char[2]){',', ' '}};
static string s981 = {2, (char[2]){',', ' '}};
static string s982 = {2, (char[2]){'*', ' '}};
static string s983 = {19, (char[19]){',', ' ', 'i', 'n', 't', ' ', '_', '_', 'l', 'a', 'c', 'e', '_', 'c', 'o', 'u', 'n', 't', '_'}};
static string s984 = {3, (char[3]){')', '\n'}};
static string s985 = {1, (char[1]){')'}};
static string s986 = {3, (char[3]){';', '\n'}};
static string s987 = {1, (char[1]){'0'}};
static string s988 = {2, (char[2]){'-', '>'}};
static string s989 = {1, (char[1]){'.'}};
static string s990 = {2, (char[2]){'-', '>'}};
static string s991 = {1, (char[1]){'.'}};
static string s992 = {1, (char[1]){'('}};
static string s993 = {3, (char[3]){' ', '+', ' '}};
static string s994 = {3, (char[3]){' ', '-', ' '}};
static string s995 = {3, (char[3]){' ', '*', ' '}};
static string s996 = {3, (char[3]){' ', '/', ' '}};
static string s997 = {3, (char[3]){' ', '|', ' '}};
static string s998 = {4, (char[4]){' ', '|', '|', ' '}};
static string s999 = {4, (char[4]){' ', '&', '&', ' '}};
static string s1000 = {3, (char[3]){' ', '>', ' '}};
static string s1001 = {4, (char[4]){' ', '>', '=', ' '}};
static string s1002 = {3, (char[3]){' ', '<', ' '}};
static string s1003 = {4, (char[4]){' ', '<', '=', ' '}};
static string s1004 = {4, (char[4]){' ', '=', '=', ' '}};
static string s1005 = {4, (char[4]){' ', '!', '=', ' '}};
static string s1006 = {3, (char[3]){' ', '&', ' '}};
static string s1007 = {3, (char[3]){' ', '=', ' '}};
static string s1008 = {2, (char[2]){'-', '>'}};
static string s1009 = {1, (char[1]){'.'}};
static string s1010 = {42, (char[42]){'A', 'r', 'r', 'a', 'y', ' ', 'i', 'n', 'd', 'e', 'x', 'i', 'n', 'g', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'b', 'e', ' ', 'h', 'a', 'n', 'd', 'l', 'e', 'd', ' ', 'e', 'l', 's', 'e', 'w', 'h', 'e', 'r', 'e'}};
static string s1011 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1012 = {41, (char[41]){'U', 'n', 'a', 'r', 'y', ' ', 'o', 'p', 'e', 'r', 'a', 't', 'o', 'r', ' ', '\'', '!', '\'', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'a', 'p', 'p', 'e', 'a', 'r', ' ', 'h', 'e', 'r', 'e'}};
static string s1013 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1014 = {41, (char[41]){'U', 'n', 'a', 'r', 'y', ' ', 'o', 'p', 'e', 'r', 'a', 't', 'o', 'r', ' ', '\'', '&', '\'', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'a', 'p', 'p', 'e', 'a', 'r', ' ', 'h', 'e', 'r', 'e'}};
static string s1015 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1016 = {4, (char[4]){' ', '<', '<', ' '}};
static string s1017 = {4, (char[4]){' ', '>', '>', ' '}};
static string s1018 = {3, (char[3]){' ', '^', ' '}};
static string s1019 = {4, (char[4]){' ', '+', '=', ' '}};
static string s1020 = {4, (char[4]){' ', '-', '=', ' '}};
static string s1021 = {3, (char[3]){' ', '%', ' '}};
static string s1022 = {36, (char[36]){'O', 'p', 'e', 'r', 'a', 't', 'o', 'r', ' ', 'c', 'o', 'd', 'e', 'g', 'e', 'n', ' ', 'n', 'o', 't', ' ', 'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', 'e', 'd', ' ', 'y', 'e', 't'}};
static string s1023 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1024 = {1, (char[1]){')'}};
static string s1025 = {10, (char[10]){'a', 'r', 'r', 'a', 'y', '_', 's', 'i', 'z', 'e'}};
static string s1026 = {13, (char[13]){'_', '_', 'l', 'a', 'c', 'e', '_', 'c', 'o', 'u', 'n', 't', '_'}};
static string s1027 = {1, (char[1]){'('}};
static string s1028 = {2, (char[2]){',', ' '}};
static string s1029 = {1, (char[1]){'('}};
static string s1030 = {4, (char[4]){'[', ']', ')', '{'}};
static string s1031 = {1, (char[1]){'('}};
static string s1032 = {10, (char[10]){')', '{', '.', '_', 't', 'a', 'g', ' ', '=', ' '}};
static string s1033 = {4, (char[4]){',', ' ', '.', '_'}};
static string s1034 = {3, (char[3]){' ', '=', ' '}};
static string s1035 = {1, (char[1]){'}'}};
static string s1036 = {2, (char[2]){',', ' '}};
static string s1037 = {3, (char[3]){'}', ',', ' '}};
static string s1038 = {1, (char[1]){'('}};
static string s1039 = {6, (char[6]){'*', ')', '0', ',', ' ', '0'}};
static string s1040 = {2, (char[2]){',', ' '}};
static string s1041 = {1, (char[1]){')'}};
static string s1042 = {1, (char[1]){'^'}};
static string s1043 = {1, (char[1]){'&'}};
static string s1044 = {1, (char[1]){'!'}};
static string s1045 = {1, (char[1]){'~'}};
static string s1046 = {1, (char[1]){'&'}};
static string s1047 = {1, (char[1]){'['}};
static string s1048 = {1, (char[1]){']'}};
static string s1049 = {1, (char[1]){'*'}};
static string s1050 = {1, (char[1]){'('}};
static string s1051 = {1, (char[1]){')'}};
static string s1052 = {4, (char[4]){'%', 'd', '\n'}};
static string s1053 = {62, (char[62]){'n', 'o', 't', ' ', 'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', 'e', 'd', ' ', 'u', 'n', 'a', 'r', 'y', ' ', 'o', 'p', 'e', 'r', 'a', 't', 'i', 'o', 'n', ' ', 'y', 'e', 't', ' ', 'o', 'r', ' ', 'i', 'n', 'v', 'a', 'l', 'i', 'd', ' ', 'u', 'n', 'a', 'r', 'y', ' ', 'o', 'p', 'e', 'r', 'a', 't', 'i', 'o', 'n'}};
static string s1054 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1055 = {48, (char[48]){'C', 'h', 'o', 'i', 'c', 'e', ' ', 't', 'y', 'p', 'e', ' ', 'i', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'r', ' ', 'M', 'U', 'S', 'T', ' ', 'h', 'a', 'v', 'e', ' ', 'o', 'n', 'l', 'y', ' ', 'o', 'n', 'e', ' ', 'v', 'a', 'l', 'u', 'e'}};
static string s1056 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1057 = {8, (char[8]){'.', '_', 't', 'a', 'g', ' ', '=', ' '}};
static string s1058 = {2, (char[2]){'.', '_'}};
static string s1059 = {30, (char[30]){'i', 'm', 'p', 'l', 'e', 'm', 'e', 'n', 't', ' ', 'w', 'a', 'l', 'k', ' ', 'f', 'o', 'r', ' ', 'T', 'y', 'p', 'e', '_', 'C', 'h', 'o', 'i', 'c', 'e'}};
static string s1060 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1061 = {59, (char[59]){'t', 'y', 'p', 'e', 's', ' ', 's', 'h', 'o', 'u', 'l', 'd', ' ', 'n', 'o', 't', ' ', 'b', 'e', ' ', 'i', 'n', ' ', 't', 'h', 'e', ' ', 'l', 'i', 's', 't', ' ', 'o', 'f', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't', 's', ' ', 'i', 'n', ' ', 'a', 'n', 'y', ' ', 'b', 'l', 'o', 'c', 'k', 's'}};
static string s1062 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1063 = {60, (char[60]){'a', 'n', ' ', 'u', 'n', 'r', 'e', 's', 'o', 'l', 'v', 'e', 'd', ' ', 't', 'y', 'p', 'e', ' ', 'o', 'f', ' ', '`', 'T', 'y', 'p', 'e', '_', 'U', 'n', 'k', 'n', 'o', 'w', 'n', '`', ' ', 'h', 'a', 's', ' ', 'a', 'p', 'p', 'e', 'a', 'r', 'e', 'd', ' ', 'i', 'n', ' ', 'c', 'o', 'd', 'e', 'g', 'e', 'n'}};
static string s1064 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1065 = {3, (char[3]){' ', '=', ' '}};
static string s1066 = {6, (char[6]){' ', '=', ' ', '{', '0', '}'}};
static string s1067 = {13, (char[13]){' ', '=', ' ', 'a', 'r', 'r', 'a', 'y', '_', 'n', 'e', 'w', '('}};
static string s1068 = {6, (char[6]){' ', '=', ' ', '{', '0', '}'}};
static string s1069 = {3, (char[3]){';', '\n'}};
static string s1070 = {3, (char[3]){';', '\n'}};
static string s1071 = {3, (char[3]){';', '\n'}};
static string s1072 = {3, (char[3]){';', '\n'}};
static string s1073 = {3, (char[3]){';', '\n'}};
static string s1074 = {3, (char[3]){';', '\n'}};
static string s1075 = {3, (char[3]){';', '\n'}};
static string s1076 = {3, (char[3]){';', '\n'}};
static string s1077 = {6, (char[6]){'e', 'l', 's', 'e', '\n'}};
static string s1078 = {4, (char[4]){'i', 'f', ' ', '('}};
static string s1079 = {3, (char[3]){')', '\n'}};
static string s1080 = {57, (char[57]){'n', 'o', 'n', ' ', 'e', 'l', 's', 'e', ' ', 'p', 'a', 'r', 't', ' ', 'o', 'f', ' ', 't', 'h', 'e', ' ', 'I', 'f', ' ', 'N', 'o', 'd', 'e', ' ', 'c', 'a', 'n', 'n', 'o', 't', ' ', 'h', 'a', 'v', 'e', ' ', 'a', ' ', 'n', 'u', 'l', 'l', ' ', 'c', 'o', 'n', 'd', 'i', 't', 'i', 'o', 'n'}};
static string s1081 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1082 = {4, (char[4]){'f', 'o', 'r', '('}};
static string s1083 = {41, (char[41]){'c', 'a', 'n', 'n', 'o', 't', ' ', 'h', 'a', 'v', 'e', ' ', 'e', 'm', 'p', 't', 'y', ' ', 's', 't', 'a', 't', 'e', 'm', 'e', 'n', 't', 's', ' ', 'i', 'n', ' ', 'f', 'o', 'r', ' ', 'l', 'o', 'o', 'p', 's'}};
static string s1084 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1085 = {41, (char[41]){'c', 'a', 'n', 'n', 'o', 't', ' ', 'h', 'a', 'v', 'e', ' ', 'e', 'm', 'p', 't', 'y', ' ', 'c', 'o', 'n', 'd', 'i', 't', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'f', 'o', 'r', ' ', 'l', 'o', 'o', 'p', 's'}};
static string s1086 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1087 = {47, (char[47]){'c', 'a', 'n', 'n', 'o', 't', ' ', 'h', 'a', 'v', 'e', ' ', 'e', 'm', 'p', 't', 'y', ' ', 'p', 'o', 's', 't', '-', 'e', 'x', 'p', 'r', 'e', 's', 's', 'i', 'o', 'n', 's', ' ', 'i', 'n', ' ', 'f', 'o', 'r', ' ', 'l', 'o', 'o', 'p', 's'}};
static string s1088 = {12, (char[12]){'c', 'o', 'd', 'e', 'g', 'e', 'n', '.', 'l', 'a', 'c', 'e'}};
static string s1089 = {1, (char[1]){';'}};
static string s1090 = {3, (char[3]){')', '\n'}};
static string s1091 = {6, (char[6]){'w', 'h', 'i', 'l', 'e', '('}};
static string s1092 = {4, (char[4]){'t', 'r', 'u', 'e'}};
static string s1093 = {3, (char[3]){')', '\n'}};
static string s1094 = {7, (char[7]){'s', 'w', 'i', 't', 'c', 'h', '('}};
static string s1095 = {11, (char[11]){'-', '>', '_', 't', 'a', 'g', ')', ' ', '{', '\n'}};
static string s1096 = {10, (char[10]){'.', '_', 't', 'a', 'g', ')', ' ', '{', '\n'}};
static string s1097 = {5, (char[5]){'c', 'a', 's', 'e', ' '}};
static string s1098 = {5, (char[5]){':', ' ', '{', '\n'}};
static string s1099 = {8, (char[8]){'b', 'r', 'e', 'a', 'k', ';', '\n'}};
static string s1100 = {3, (char[3]){'}', '\n'}};
static string s1101 = {3, (char[3]){'}', '\n'}};
static string s1102 = {3, (char[3]){';', '\n'}};
static string s1103 = {7, (char[7]){'r', 'e', 't', 'u', 'r', 'n', ';'}};
static string s1104 = {7, (char[7]){'r', 'e', 't', 'u', 'r', 'n', ' '}};
static string s1105 = {3, (char[3]){';', '\n'}};
static string s1106 = {11, (char[11]){'c', 'o', 'n', 't', 'i', 'n', 'u', 'e', ';', '\n'}};
static string s1107 = {8, (char[8]){'b', 'r', 'e', 'a', 'k', ';', '\n'}};
static string s1108 = {3, (char[3]){'{', '\n'}};
static string s1109 = {3, (char[3]){'}', '\n'}};
static string s1110 = {5, (char[5]){'o', 'u', 't', '.', 'c'}};
static string s1111 = {21, (char[21]){'t', 'o', 'o', ' ', 'm', 'a', 'n', 'y', ' ', 's', 'o', 'u', 'r', 'c', 'e', ' ', 'f', 'i', 'l', 'e', 's'}};
static string s1112 = {10, (char[10]){'e', 'r', 'r', 'o', 'r', '.', 'l', 'a', 'c', 'e'}};
static string s1113 = {8, (char[8]){'N', 'O', '_', 'C', 'O', 'L', 'O', 'R'}};
static string s1114 = {7, (char[7]){'[', '0', '1', ';', '3', '1', 'm'}};
static string s1115 = {7, (char[7]){'E', 'r', 'r', 'o', 'r', ':', ' '}};
static string s1116 = {3, (char[3]){'[', '0', 'm'}};
static string s1117 = {2, (char[2]){'%', 's'}};
static string s1118 = {7, (char[7]){'[', '0', '1', ';', '3', '1', 'm'}};
static string s1119 = {3, (char[3]){'[', '0', 'm'}};
static string s1120 = {3, (char[3]){' ', '|', ' '}};
static string s1121 = {4, (char[4]){'[', '3', '1', 'm'}};
static string s1122 = {3, (char[3]){'[', '0', 'm'}};
static string s1123 = {2, (char[2]){'%', 's'}};
static string s1124 = {27, (char[27]){'%', 's', ':', '%', 'd', ':', ' ', 'c', 'o', 'm', 'p', 'i', 'l', 'e', 'r', '_', 'e', 'r', 'r', 'o', 'r', ':', ' ', '%', 's', '\n'}};
static string s1125 = {4, (char[4]){'l', 'a', 'c', 'e'}};
static string s1126 = {20, (char[20]){'U', 's', 'a', 'g', 'e', ':', ' ', '%', 's', ' ', 'F', 'I', 'L', 'E', 'N', 'A', 'M', 'E', '\n'}};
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
#define array_append(DA, ITEM) do { Array_Metadata* array_meta = get_meta(DA); if (array_meta->size >= array_meta->capacity) { unsigned long new_capacity = (array_meta->capacity == 0) ? ARRAY_INITIAL_CAPACITY : array_meta->capacity * 2; array_meta = (Array_Metadata*) realloc(array_meta, sizeof(Array_Metadata) + new_capacity * array_meta->type_size); array_meta->capacity = new_capacity; void** tmp = (void**)&DA; *tmp = array_meta->data; } memcpy((char*)DA + array_meta->size * array_meta->type_size, &ITEM, array_meta->type_size); array_meta->size++; } while(0);
#define array_insert(DA, ITEM, INDEX) do { Array_Metadata* array_meta = get_meta(DA); if (array_meta->size >= array_meta->capacity) { unsigned long new_capacity = (array_meta->capacity == 0) ? ARRAY_INITIAL_CAPACITY : array_meta->capacity * 2; array_meta = (Array_Metadata*) realloc(array_meta, sizeof(Array_Metadata) + new_capacity * array_meta->type_size); array_meta->capacity = new_capacity; void** tmp = (void**)&DA; *tmp = array_meta->data; } char* data = (char*)DA; unsigned long item_size = array_meta->type_size; for (unsigned long i = array_meta->size; i > INDEX; i--) { memmove(data + i * item_size, data + (i - 1) * item_size, item_size); } memcpy((char*)DA + INDEX * array_meta->type_size, &ITEM, array_meta->type_size); array_meta->size++; } while(0);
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
        printf(s0.ptr, file.ptr, line, msg.ptr);
        exit(101);
    }
void todo(string msg, string file, unsigned int line)
    {
        printf(s1.ptr, file.ptr, line, msg.ptr);
        exit(101);
    }
void panic(string msg, string file, unsigned int line)
    {
        printf(s2.ptr, file.ptr, line, msg.ptr);
        exit(101);
    }
void assert(bool condition, string msg, string file, unsigned int line)
    {
        if (!condition)
        {
            printf(s3.ptr, file.ptr, line, msg.ptr);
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
            printf(s4.ptr, filename.ptr);
            panic(s5, s6, 149);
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
                printf(s7.ptr);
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
            assert((i != 20), s8, s9, 246);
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
        (sb->length = 0);
        (sb->chars = 0);
        (sb->capacity = 0);
        free(sb->chars);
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
            execvp(s10.ptr, args);
        }
        int status;
        int ret = wait4(pid, &status, 0, 0);
        return status;
    }
void __print_i64(long value)
    {
        if ((value == 0))
        {
            putc(48);
            return;        }
        if ((value < 0))
        {
            putc(45);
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
            putc(buf[i]);
        }
    }
void __print_u64(unsigned long value)
    {
        if ((value == 0))
        {
            putc(48);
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
            putc(buf[i]);
        }
    }
void __print_string(string value)
    {
        for(int i = 0;
(i < value.length);(i = (i + 1)))
        {
            unsigned char c = value.ptr[i];
            if ((c == 0))
            {
                break;
            }
            putc(c);
        }
    }
void print(__lace_variadic_print* args, int __lace_count_args)
    {
        for(int i = 0;
(i < __lace_count_args);(i = (i + 1)))
        {
            switch(args[i]._tag) {
            case 0: {
                char v = args[i]._0;
                __print_i64(v);
                break;
            }
            case 1: {
                short v = args[i]._1;
                __print_i64(v);
                break;
            }
            case 2: {
                int v = args[i]._2;
                __print_i64(v);
                break;
            }
            case 3: {
                long v = args[i]._3;
                __print_i64(v);
                break;
            }
            case 4: {
                unsigned char v = args[i]._4;
                __print_u64(v);
                break;
            }
            case 5: {
                unsigned short v = args[i]._5;
                __print_u64(v);
                break;
            }
            case 6: {
                unsigned int v = args[i]._6;
                __print_u64(v);
                break;
            }
            case 7: {
                unsigned long v = args[i]._7;
                __print_u64(v);
                break;
            }
            case 8: {
                bool v = args[i]._8;
                if (v)
                {
                    __print_string(s11);
                }
                else
                {
                    __print_string(s12);
                }
                break;
            }
            case 9: {
                string v = args[i]._9;
                __print_string(v);
                break;
            }
            }
        }
    }
void println(__lace_variadic_println* args, int __lace_count_args)
    {
        for(int i = 0;
(i < __lace_count_args);(i = (i + 1)))
        {
            switch(args[i]._tag) {
            case 0: {
                char v = args[i]._0;
                __print_i64(v);
                break;
            }
            case 1: {
                short v = args[i]._1;
                __print_i64(v);
                break;
            }
            case 2: {
                int v = args[i]._2;
                __print_i64(v);
                break;
            }
            case 3: {
                long v = args[i]._3;
                __print_i64(v);
                break;
            }
            case 4: {
                unsigned char v = args[i]._4;
                __print_u64(v);
                break;
            }
            case 5: {
                unsigned short v = args[i]._5;
                __print_u64(v);
                break;
            }
            case 6: {
                unsigned int v = args[i]._6;
                __print_u64(v);
                break;
            }
            case 7: {
                unsigned long v = args[i]._7;
                __print_u64(v);
                break;
            }
            case 8: {
                bool v = args[i]._8;
                if (v)
                {
                    __print_string(s13);
                }
                else
                {
                    __print_string(s14);
                }
                break;
            }
            case 9: {
                string v = args[i]._9;
                __print_string(v);
                break;
            }
            }
        }
        putc(10);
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
        if (strcmp(str, s15))
        {
            return TK_FOR;
        }
        else
if (strcmp(str, s16))
        {
            return TK_IF;
        }
        else
if (strcmp(str, s17))
        {
            return TK_ELSE;
        }
        else
if (strcmp(str, s18))
        {
            return TK_PROC;
        }
        else
if (strcmp(str, s19))
        {
            return TK_RETURN;
        }
        else
if (strcmp(str, s20))
        {
            return TK_IN;
        }
        else
if (strcmp(str, s21))
        {
            return TK_INCLUDE;
        }
        else
if (strcmp(str, s22))
        {
            return TK_DEFER;
        }
        else
if (strcmp(str, s23))
        {
            return TK_TYPE;
        }
        else
if (strcmp(str, s24))
        {
            return TK_STRUCT;
        }
        else
if (strcmp(str, s25))
        {
            return TK_IMPORT;
        }
        else
if (strcmp(str, s26))
        {
            return TK_MATCH;
        }
        else
if (strcmp(str, s27))
        {
            return TK_CHOICE;
        }
        else
if (strcmp(str, s28))
        {
            return TK_CONTINUE;
        }
        else
if (strcmp(str, s29))
        {
            return TK_CAST;
        }
        else
if (strcmp(str, s30))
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
        if (strcmp(tok, s31))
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
                    array_append(ret, token);
                    sb_clear(&current_string);
                }
                if (is_delim(c))
                {
                    (token_start_x = x);
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append(ret, token);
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
                    array_append(ret, token);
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
                    array_append(ret, token);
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
                    array_append(ret, token);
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
                        panic(s32, s33, 470);
                    }
                    (p = src->ptr[(i + 1)]);
                }
                sb_push(&current_string, c);
                string tmp = sb_to_string(&current_string);
                if (strcmp(tmp, s34))
                {
                    Token token = create_token(token_start_x, y, filename, filename);
                    (token.tt = TK_DOUBLE_QUOTE);
                    array_append(ret, token);
                    sb_clear(&current_string);
                }
                else
if (strcmp(tmp, s35))
                {
                    unsigned char tmp_num[20] = {0};
                    int len = sprintf(tmp_num, s36.ptr, y);
                    unsigned char* buf = calloc(len, sizeof(char));
                    for(int i = 0;
(i < len);(i = (i + 1)))
                    {
                        (buf[i] = tmp_num[i]);
                    }
                    string buf_string = (string){len,buf};
                    Token token = create_token(token_start_x, y, buf_string, filename);
                    array_append(ret, token);
                    sb_clear(&current_string);
                }
                else
                {
                    printf(s37.ptr, current_string.chars);
                    panic(s38, s39, 494);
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
                    array_append(ret, token);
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
                    array_append(ret, token);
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
                    array_append(ret, token);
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
                        sb_push(&current_string, c);
                        (i = (i + 1));
                        (x = (x + 1));
                        (c = src->ptr[i]);
                    }
                    (x = (x + 1));
                    Token token = (Token){token_start_x,y,sb_to_string(&current_string),TK_DOUBLE_QUOTE,filename};
                    array_append(ret, token);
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
                    array_append(ret, token);
                    sb_clear(&current_string);
                }
                else
                {
                    (token_start_x = x);
                    sb_push(&current_string, c);
                    (x = (x + 1));
                    Token token = create_token(token_start_x, y, sb_to_string(&current_string), filename);
                    array_append(ret, token);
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
            return s40;
        }
        else
if ((tt == TK_AT))
        {
            return s41;
        }
        else
if ((tt == TK_PLUS))
        {
            return s42;
        }
        else
if ((tt == TK_SUB))
        {
            return s43;
        }
        else
if ((tt == TK_STAR))
        {
            return s44;
        }
        else
if ((tt == TK_SLASH))
        {
            return s45;
        }
        else
if ((tt == TK_PERCENT))
        {
            return s46;
        }
        else
if ((tt == TK_SEMICOLON))
        {
            return s47;
        }
        else
if ((tt == TK_ARROW))
        {
            return s48;
        }
        else
if ((tt == TK_COLON))
        {
            return s49;
        }
        else
if ((tt == TK_DOUBLE_COLON))
        {
            return s50;
        }
        else
if ((tt == TK_AMPERSAND))
        {
            return s51;
        }
        else
if ((tt == TK_DOUBLE_QUOTE))
        {
            return s52;
        }
        else
if ((tt == TK_SINGLE_QUOTE))
        {
            return s53;
        }
        else
if ((tt == TK_DOT))
        {
            return s54;
        }
        else
if ((tt == TK_HAT))
        {
            return s55;
        }
        else
if ((tt == TK_COMMA))
        {
            return s56;
        }
        else
if ((tt == TK_OR))
        {
            return s57;
        }
        else
if ((tt == TK_LOGICAL_OR))
        {
            return s58;
        }
        else
if ((tt == TK_LOGICAL_AND))
        {
            return s59;
        }
        else
if ((tt == TK_EQUAL))
        {
            return s60;
        }
        else
if ((tt == TK_NOT_EQUAL))
        {
            return s61;
        }
        else
if ((tt == TK_LT))
        {
            return s62;
        }
        else
if ((tt == TK_LTE))
        {
            return s63;
        }
        else
if ((tt == TK_SHORT_ASSIGN))
        {
            return s64;
        }
        else
if ((tt == TK_ASSIGN))
        {
            return s65;
        }
        else
if ((tt == TK_GT))
        {
            return s66;
        }
        else
if ((tt == TK_GTE))
        {
            return s67;
        }
        else
if ((tt == TK_NOT))
        {
            return s68;
        }
        else
if ((tt == TK_OPEN_PAREN))
        {
            return s69;
        }
        else
if ((tt == TK_CLOSE_PAREN))
        {
            return s70;
        }
        else
if ((tt == TK_OPEN_CURLY))
        {
            return s71;
        }
        else
if ((tt == TK_CLOSE_CURLY))
        {
            return s72;
        }
        else
if ((tt == TK_OPEN_SQUARE))
        {
            return s73;
        }
        else
if ((tt == TK_CLOSE_SQUARE))
        {
            return s74;
        }
        else
if ((tt == TK_TYPE))
        {
            return s75;
        }
        else
if ((tt == TK_STRUCT))
        {
            return s76;
        }
        else
if ((tt == TK_IMPORT))
        {
            return s77;
        }
        else
if ((tt == TK_DEFER))
        {
            return s78;
        }
        else
if ((tt == TK_FOR))
        {
            return s79;
        }
        else
if ((tt == TK_IN))
        {
            return s80;
        }
        else
if ((tt == TK_IF))
        {
            return s81;
        }
        else
if ((tt == TK_ELSE))
        {
            return s82;
        }
        else
if ((tt == TK_PROC))
        {
            return s83;
        }
        else
if ((tt == TK_RETURN))
        {
            return s84;
        }
        else
if ((tt == TK_INCLUDE))
        {
            return s85;
        }
        else
if ((tt == TK_WORD))
        {
            return s86;
        }
        else
if ((tt == TK_NUMBER))
        {
            return s87;
        }
        else
if ((tt == TK_BREAK))
        {
            return s88;
        }
        else
if ((tt == TK_CHOICE))
        {
            return s89;
        }
        else
if ((tt == TK_MATCH))
        {
            return s90;
        }
        else
if ((tt == TK_LEFT_SHIFT))
        {
            return s91;
        }
        else
if ((tt == TK_RIGHT_SHIFT))
        {
            return s92;
        }
        else
if ((tt == TK_TILDE))
        {
            return s93;
        }
        else
if ((tt == TK_ADD_ASSIGN))
        {
            return s94;
        }
        else
if ((tt == TK_SUB_ASSIGN))
        {
            return s95;
        }
        else
if ((tt == TK_DEREF))
        {
            return s96;
        }
        else
if ((tt == TK_CONTINUE))
        {
            return s97;
        }
        else
if ((tt == TK_CAST))
        {
            return s98;
        }
        else
if ((tt == TK_ELLIPSIS))
        {
            return s99;
        }
        else
if ((tt == TK_FAT_ARROW))
        {
            return s100;
        }
        else
        {
            printf(s101.ptr, tt);
            panic(s102, s103, 719);
        }
    }
void print_token(Token* token)
    {
        string t = token->tok;
        string tt_str = get_tt_string_repr(token->tt);
        string filename = token->filename;
        if (DEBUG_MODE)
        {
            printf(s104.ptr, t.ptr, tt_str.ptr, token->y, token->x, filename.ptr);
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
            printf(s105.ptr, token.tok.ptr, tt_str.ptr, token.y, token.x, token.filename.ptr);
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
        array_append(ast->scopes, scope);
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
            sb_push_str(&sb, s106);
            sb_push_str(&sb, tt_expected);
            sb_push_str(&sb, s107);
            sb_push_str(&sb, tt_str);
            sb_push_str(&sb, s108);
            sb_push_str(&sb, current_token_str);
            sb_push_str(&sb, s109);
            string msg = sb_to_string(&sb);
            if (DEBUG_MODE)
            {
                printf(s110.ptr, file.ptr, line);
            }
            compile_error(current_token, msg, s111, 398);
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
                return s112;
            }
            else
if ((kind == TYPE_U16))
            {
                return s113;
            }
            else
if ((kind == TYPE_U32))
            {
                return s114;
            }
            else
if ((kind == TYPE_U64))
            {
                return s115;
            }
            else
if ((kind == TYPE_I8))
            {
                return s116;
            }
            else
if ((kind == TYPE_I16))
            {
                return s117;
            }
            else
if ((kind == TYPE_I32))
            {
                return s118;
            }
            else
if ((kind == TYPE_I64))
            {
                return s119;
            }
            else
if ((kind == TYPE_STRING))
            {
                return s120;
            }
            else
if ((kind == TYPE_BOOL))
            {
                return s121;
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                return s122;
            }
            else
            {
                printf(s123.ptr, kind);
                todo(s124, s125, 440);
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
            todo(s126, s127, 454);
            break;
        }
        case 3: {
            Type_Array* x = &type_._3;
            todo(s128, s129, 457);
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
            todo(s130, s131, 470);
            break;
        }
        case 6: {
            Type_Custom_Decl* x = &type_._6;
            todo(s132, s133, 473);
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
            return s134;
            break;
        }
        }
    }
Type get_type(Token* token)
    {
        if (strcmp(token->tok, s135))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U8,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s136))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U16,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s137))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U32,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s138))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_U64,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s139))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I8,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s140))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I16,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s141))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I32,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s142))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_I64,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s143))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_BOOL,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s144))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_VOID_PTR,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s145))
        {
            Type_Builtin inner = (Type_Builtin){TYPE_STRING,array_new(Attribute)};
            Type ret = (Type){._tag = 0,._0=inner};
            return ret;
        }
        else
if (strcmp(token->tok, s146))
        {
            unreachable(s147, s148, 531);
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
                assert((current_token->tt == TK_WORD), s149, s150, 557);
                if (strcmp(current_token->tok, s151))
                {
                    (tmp.kind = ATTRIBUTE_EXTERN);
                    array_append(ret, tmp);
                }
                else
if (strcmp(current_token->tok, s152))
                {
                    (tmp.kind = ATTRIBUTE_STATIC);
                    array_append(ret, tmp);
                }
                else
if (strcmp(current_token->tok, s153))
                {
                    (tmp.kind = ATTRIBUTE_CONST);
                    array_append(ret, tmp);
                }
                else
                {
                    compile_error(current_token, s154, s155, 568);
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
Type extract_type(Ast* ast)
    {
        Token* current_token = get_current_token(ast);
        if ((current_token->tt == TK_WORD))
        {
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
                todo(s156, s157, 592);
                break;
            }
            case 2: {
                Type_Proc* _x = &t._2;
                unreachable(s158, s159, 595);
                break;
            }
            case 3: {
                Type_Array* _x = &t._3;
                todo(s160, s161, 598);
                break;
            }
            case 4: {
                Type_Dynamic_Array* _x = &t._4;
                todo(s162, s163, 601);
                break;
            }
            case 5: {
                Type_Choice* _x = &t._5;
                todo(s164, s165, 604);
                break;
            }
            case 6: {
                Type_Custom_Decl* _x = &t._6;
                unreachable(s166, s167, 607);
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
                unreachable(s168, s169, 615);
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
                        compile_error(current_token, s170, s171, 631);
                    }
                    ast_match(ast, TK_WORD, s172, 633);
                    array_append(generic_type_symbols, current_token);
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
                        compile_error(current_token, s173, s174, 644);
                    }
                }
            }
            (current_token = get_current_token(ast));
            if ((current_token->tt == TK_OPEN_PAREN))
            {
                advance(ast);
                (current_token = get_current_token(ast));
            }
            else
            {
                compile_error(current_token, s175, s176, 654);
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
                ast_match(ast, TK_COLON, s177, 672);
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
                        compile_error(current_token, s178, s179, 681);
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
                        array_append(default_vals, default_val);
                    }
                    array_append(args, var_decl);
                }
            }
            ast_match(ast, TK_CLOSE_PAREN, s180, 694);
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
                    array_append(proc_scope->map, args[arg_i]);
                }
                (proc_block_alloc = calloc(1, sizeof(Block_Node)));
                memcpy(proc_block_alloc, &proc_block, sizeof(Block_Node));
                ast_match(ast, TK_CLOSE_CURLY, s181, 723);
            }
            else
if ((current_token->tt == TK_SEMICOLON))
            {
            }
            else
            {
                print_token(current_token);
                panic(s182, s183, 728);
            }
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
                            compile_error(current_token, s184, s185, 768);
                        }
                        ast_match(ast, TK_WORD, s186, 770);
                        array_append(generic_type_symbols, current_token);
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
                            compile_error(current_token, s187, s188, 781);
                        }
                    }
                }
                ast_match(ast, TK_OPEN_CURLY, s189, 785);
                advance(ast);
                unsigned char tag = 0;
                while(true)
                {
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_CLOSE_CURLY))
                    {
                        break;
                    }
                    ast_match(ast, TK_WORD, s190, 793);
                    Token* name = current_token;
                    advance(ast);
                    ast_match(ast, TK_COLON, s191, 796);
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
                        printf(s192.ptr, current_token_str.ptr);
                        panic(s193, s194, 806);
                    }
                    Field field = (Field){name,field_type,tag};
                    array_append(fields, field);
                    (tag = (tag + 1));
                }
                Type_Custom_Decl struct_type = (Type_Custom_Decl){0,fields,array_new(Attribute),is_generic,generic_type_symbols,new_name};
                Type ret = (Type){._tag = 6,._6=struct_type};
                return ret;
            }
            else
if ((current_token->tt == TK_CHOICE))
            {
                advance(ast);
                ast_match(ast, TK_OPEN_CURLY, s195, 819);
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
                    ast_match(ast, TK_WORD, s196, 829);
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
                        printf(s197.ptr, tmp_str.ptr);
                        panic(s198, s199, 839);
                    }
                    Field field = (Field){name,t,tag};
                    array_append(fields, field);
                    (tag = (tag + 1));
                }
                ast_match(ast, TK_CLOSE_CURLY, s200, 845);
                Type_Choice choice_type = (Type_Choice){0,fields,array_new(Attribute),false};
                Type ret = (Type){._tag = 5,._5=choice_type};
                return ret;
            }
            else
            {
                panic(s201, s202, 851);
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
                ast_match(ast, TK_CLOSE_SQUARE, s203, 868);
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
                todo(s204, s205, 877);
            }
            else
if (((current_token->tt == TK_WORD) || ((current_token->tt == TK_NUMBER) || is_operator(current_token))))
            {
                Expression size_tmp = ast_create_expr(ast, ast->current_scope, false);
                Expression* size = calloc(1, sizeof(Expression));
                memcpy(size, &size_tmp, sizeof(Expression));
                ast_match(ast, TK_CLOSE_SQUARE, s206, 883);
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
                todo(s207, s208, 914);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &type_._6;
                todo(s209, s210, 915);
                break;
            }
            case 7: {
                Type_Custom* t = &type_._7;
                (t->attributes = attributes);
                break;
            }
            case 8: {
                Type_Unknown* t = &type_._8;
                todo(s211, s212, 919);
                break;
            }
            }
            return type_;
        }
        else
        {
            string current_token_str = current_token->tok;
            printf(s213.ptr, current_token_str.ptr);
            todo(s214, s215, 925);
        }
    }
void print_type(Type var_type)
    {
        Type v = var_type;
        switch(v._tag) {
        case 0: {
            Type_Builtin* _x = &v._0;
            todo(s216, s217, 935);
            break;
        }
        case 1: {
            Type_Pointer* _x = &v._1;
            todo(s218, s219, 938);
            break;
        }
        case 2: {
            Type_Proc* _x = &v._2;
            printf(s220.ptr);
            break;
        }
        case 3: {
            Type_Array* _x = &v._3;
            todo(s221, s222, 945);
            break;
        }
        case 4: {
            Type_Dynamic_Array* _x = &v._4;
            todo(s223, s224, 948);
            break;
        }
        case 5: {
            Type_Choice* _x = &v._5;
            todo(s225, s226, 951);
            break;
        }
        case 6: {
            Type_Custom_Decl* _x = &v._6;
            todo(s227, s228, 954);
            break;
        }
        case 7: {
            Type_Custom* _x = &v._7;
            todo(s229, s230, 957);
            break;
        }
        case 8: {
            Type_Unknown* _x = &v._8;
            todo(s231, s232, 960);
            break;
        }
        }
    }
long pow(long base, long exponent)
    {
        if ((exponent < 0))
        {
            panic(s233, s234, 967);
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
                    printf(s235.ptr, c);
                    unreachable(s236, s237, 997);
                }
                (num = (num + (c_num * pow(base, (str.length - (i + 1))))));
            }
            return num;
        }
        else
        {
            long num = 0;
            int base = 1;
            for(int i = (str.length - 1);
(i >= 0);(i = (i - 1)))
            {
                unsigned char c = str.ptr[i];
                long c_num = (c - 48);
                if (((c_num < 0) || (c_num > 9)))
                {
                    printf(s238.ptr, c);
                    panic(s239, s240, 1012);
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
        assert((char_str.length <= 2), s241, s242, 1026);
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
                    printf(s243.ptr, c1);
                    todo(s244, s245, 1044);
                }
            }
            else
            {
                printf(s246.ptr, char_str.ptr);
                todo(s247, s248, 1048);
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
                    array_append(args, arg);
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
                ast_match(ast, TK_CLOSE_PAREN, s249, 1089);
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
                    array_append(custom.exprs, value);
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
                ast_match(ast, TK_OPEN_SQUARE, s250, 1122);
                advance(ast);
                Expression expr = ast_create_expr(ast, scope, in_if);
                ast_match(ast, TK_CLOSE_SQUARE, s251, 1125);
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
            array_append(ast->strings, string_literal);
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
            ast_match(ast, TK_CLOSE_PAREN, s252, 1152);
            advance(ast);
            return expr;
        }
        else
if (((current_token->tt == TK_TILDE) || ((current_token->tt == TK_AMPERSAND) || (current_token->tt == TK_NOT))))
        {
            Expression* base_alloc = calloc(1, sizeof(Expression));
            int op = get_op(current_token);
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
            ast_match(ast, TK_OPEN_PAREN, s253, 1174);
            advance(ast);
            Type type_ = extract_type(ast);
            ast_match(ast, TK_CLOSE_PAREN, s254, 1177);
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
            ast_match(ast, TK_OPEN_SQUARE, s255, 1187);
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
                array_append(array_lit.elements, element);
                (current_token = get_current_token(ast));
            }
            ast_match(ast, TK_CLOSE_SQUARE, s256, 1202);
            advance(ast);
            Expression ret = (Expression){._tag = 7,._7=array_lit};
            return ret;
        }
        else
        {
            compile_error(current_token, s257, s258, 1207);
        }
    }
string get_op_string(int op)
    {
        if ((op == OP_ADD))
        {
            return s259;
        }
        else
if ((op == OP_SUB))
        {
            return s260;
        }
        else
if ((op == OP_MUL))
        {
            return s261;
        }
        else
if ((op == OP_DIV))
        {
            return s262;
        }
        else
if ((op == OP_OR))
        {
            return s263;
        }
        else
if ((op == OP_LOGICAL_OR))
        {
            return s264;
        }
        else
if ((op == OP_LOGICAL_AND))
        {
            return s265;
        }
        else
if ((op == OP_GT))
        {
            return s266;
        }
        else
if ((op == OP_GTE))
        {
            return s267;
        }
        else
if ((op == OP_LT))
        {
            return s268;
        }
        else
if ((op == OP_LTE))
        {
            return s269;
        }
        else
if ((op == OP_EQUAL))
        {
            return s270;
        }
        else
if ((op == OP_NOT_EQUAL))
        {
            return s271;
        }
        else
if ((op == OP_REFERENCE))
        {
            return s272;
        }
        else
if ((op == OP_ASSIGN))
        {
            return s273;
        }
        else
if ((op == OP_ARRAY_INDEX))
        {
            return s274;
        }
        else
if ((op == OP_ACCESS))
        {
            return s275;
        }
        else
if ((op == OP_NOT))
        {
            return s276;
        }
        else
if ((op == OP_AND))
        {
            return s277;
        }
        else
if ((op == OP_LEFT_SHIFT))
        {
            return s278;
        }
        else
if ((op == OP_RIGHT_SHIFT))
        {
            return s279;
        }
        else
if ((op == OP_BITWISE_XOR))
        {
            return s280;
        }
        else
if ((op == OP_BITWISE_NOT))
        {
            return s281;
        }
        else
if ((op == OP_ADD_ASSIGN))
        {
            return s282;
        }
        else
if ((op == OP_SUB_ASSIGN))
        {
            return s283;
        }
        else
if ((op == OP_DEREF))
        {
            return s284;
        }
        else
if ((op == OP_MOD))
        {
            return s285;
        }
        else
        {
            todo(s286, s287, 1267);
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
            printf(s288.ptr, str.ptr);
            panic(s289, s290, 1332);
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
            printf(s291.ptr, str.ptr);
            panic(s292, s293, 1380);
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
        ast_match(ast, TK_FOR, s294, 1477);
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
            ast_match(ast, TK_SEMICOLON, s295, 1502);
            advance(ast);
            Expression expr_tmp = ast_create_expr(ast, scope, true);
            (expr = calloc(1, sizeof(Expression)));
            memcpy(expr, &expr_tmp, sizeof(Expression));
            ast_match(ast, TK_SEMICOLON, s296, 1508);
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
        ast_match(ast, TK_OPEN_CURLY, s297, 1521);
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
        ast_match(ast, TK_OPEN_CURLY, s298, 1558);
        advance(ast);
        Block_Node if_block = create_block(ast, false, scope, 0);
        ast_match(ast, TK_CLOSE_CURLY, s299, 1561);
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
        sb_push_str(&sb, s300);
        sb_push_str(&sb, proc_name->tok);
        string name_str = sb_to_string(&sb);
        sb_free(&sb);
        Token tok_tmp = create_token((0 - 1), (0 - 1), name_str, s301);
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
                            compile_error(name, s302, s303, 1715);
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
                        array_append(proc_scope->map, vp_decl);
                    }
                    Proc_Header_Node proc_header = (Proc_Header_Node){name,type_->args,type_->return_type,type_->attributes,type_->is_generic,type_->is_variadic,type_->variadic_param,type_->variadic_choice_name};
                    array_append(ast->procs, proc_header);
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
                    array_append(ast->types, stmt_type);
                    (skip = true);
                    (rhs_check = false);
                    break;
                }
                case 6: {
                    Type_Custom_Decl* type_ = &stmt_type._6;
                    (type_->name = name);
                    array_append(ast->types, stmt_type);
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
                    unreachable(s304, s305, 1767);
                    break;
                }
                }
                Token* ct = get_current_token(ast);
                if (((ct->tt == TK_ASSIGN) && rhs_check))
                {
                    ast_match(ast, TK_ASSIGN, s306, 1773);
                    advance(ast);
                    Expression r = ast_create_expr(ast, scope, false);
                    (rhs = calloc(1, sizeof(Expression)));
                    memcpy(rhs, &r, sizeof(Expression));
                    ast_match(ast, TK_SEMICOLON, s307, 1778);
                }
                if (!skip)
                {
                    Variable_Decl_Node var_decl = (Variable_Decl_Node){name,rhs,stmt_type,false};
                    Decl_Node decl = (Decl_Node){._tag = 0,._0=var_decl};
                    Statement stmt = (Statement){._tag = 1,._1=decl};
                    (stmt_ret = copy_statement(stmt));
                    Scope* s = &ast->scopes[scope];
                    array_append(s->map, var_decl);
                }
            }
            else
if ((peek->tt == TK_OPEN_PAREN))
            {
                assert(!root, s308, s309, 1790);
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
                assert(!root, s310, s311, 1799);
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
                ast_match(ast, TK_SEMICOLON, s312, 1811);
                Type_Unknown unknown = (Type_Unknown){false,0};
                Type stmt_type = (Type){._tag = 8,._8=unknown};
                Variable_Decl_Node var_decl = (Variable_Decl_Node){name,rhs,stmt_type,false};
                Decl_Node decl = (Decl_Node){._tag = 0,._0=var_decl};
                Scope* s = &ast->scopes[scope];
                array_append(s->map, var_decl);
                Statement stmt = (Statement){._tag = 1,._1=decl};
                (stmt_ret = copy_statement(stmt));
            }
            else
            {
                string tmp = current_token->tok;
                printf(s313.ptr, tmp.ptr);
                print_token(current_token);
                panic(s314, s315, 1824);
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
                ast_match(ast, TK_SEMICOLON, s316, 1835);
                Statement stmt = (Statement){._tag = 2,._2=return_node};
                (stmt_ret = copy_statement(stmt));
            }
            else
            {
                Return_Node return_node = (Return_Node){expr};
                ast_match(ast, TK_SEMICOLON, s317, 1840);
                Statement stmt = (Statement){._tag = 2,._2=return_node};
                (stmt_ret = copy_statement(stmt));
            }
        }
        else
if ((current_token->tt == TK_OPEN_PAREN))
        {
            assert(!root, s318, s319, 1845);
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
            ast_match(ast, TK_SEMICOLON, s320, 1866);
            string filepath_str = filepath->tok;
            string new_filename = add_current_directory(ast, filepath_str);
            string file_src = read_file_to_string(new_filename);
            Token* tokens = tokenize(&file_src, filepath_str);
            for(int i = (array_size(tokens) - 1);
(i >= 0);(i = (i - 1)))
            {
                array_insert(ast->tokens, tokens[i], (ast->index + 1));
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
            ast_match(ast, TK_SEMICOLON, s321, 1885);
            Continue_Node cont = (Continue_Node){0};
            Statement stmt = (Statement){._tag = 3,._3=cont};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_BREAK))
        {
            advance(ast);
            ast_match(ast, TK_SEMICOLON, s322, 1891);
            Break_Node b = (Break_Node){0};
            Statement stmt = (Statement){._tag = 4,._4=b};
            (stmt_ret = copy_statement(stmt));
        }
        else
if ((current_token->tt == TK_MATCH))
        {
            Token* match_token = current_token;
            advance(ast);
            ast_match(ast, TK_WORD, s323, 1899);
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
                ast_match(ast, TK_OPEN_CURLY, s324, 1913);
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
                    ast_match(ast, TK_WORD, s325, 1932);
                    Token* name = current_token;
                    Field field = (Field){name,t,0};
                    array_append(fields, field);
                    advance(ast);
                    ast_match(ast, TK_FAT_ARROW, s326, 1939);
                    advance(ast);
                    ast_match(ast, TK_OPEN_CURLY, s327, 1942);
                    advance(ast);
                    Block_Node block = create_block(ast, false, scope, 1);
                    array_append(blocks, block);
                    Token* save = get_current_token(ast);
                    ast_match(ast, TK_CLOSE_CURLY, s328, 1948);
                    advance(ast);
                    (current_token = get_current_token(ast));
                    if ((current_token->tt == TK_COMMA))
                    {
                        advance(ast);
                    }
                    else
if ((current_token->tt == TK_WORD))
                    {
                        compile_error(save, s329, s330, 1954);
                    }
                }
            }
            else
            {
                (match_kind = MATCH_SWITCH);
                todo(s331, s332, 1959);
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
            printf(s333.ptr, tmp.ptr);
            panic(s334, s335, 1970);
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
            array_append(block.statements, stmt);
        }
        while(true)
        {
            Token* current_token = get_current_token(ast);
            if ((current_token->tt == TK_CLOSE_CURLY))
            {
                if (root)
                {
                    panic(s336, s337, 1994);
                }
                else
                {
                    break;
                }
            }
            Statement* stmt = create_statement(ast, block.scope);
            if ((stmt != 0))
            {
                array_append(block.statements, stmt[0]);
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
void print_indentations(int n)
    {
        String_Builder sb = {0};
        for(int i = 0;
(i < n);(i = (i + 1)))
        {
            sb_push(&sb, 32);
        }
        sb_push(&sb, 0);
        printf(s338.ptr, sb.chars);
        sb_free(&sb);
    }
void print_expression(Expression* expr_, int indentations)
    {
        Expression* expr = expr_;
        switch(expr->_tag) {
        case 0: {
            Binary_Node* e = &expr->_0;
            print_indentations(indentations);
            string op_str = get_op_string(e->op);
            printf(s339.ptr, op_str.ptr);
            print_indentations((indentations + 2));
            printf(s340.ptr);
            print_expression(e->lhs, (indentations + 4));
            print_indentations((indentations + 2));
            printf(s341.ptr);
            print_expression(e->rhs, (indentations + 4));
            break;
        }
        case 1: {
            Number_Node* e = &expr->_1;
            print_indentations(indentations);
            printf(s342.ptr, e->val);
            break;
        }
        case 2: {
            Variable_Node* e = &expr->_2;
            print_indentations(indentations);
            Token* token = e->symbol;
            string str = token->tok;
            printf(s343.ptr, str.ptr);
            break;
        }
        case 3: {
            Call_Node* e = &expr->_3;
            print_indentations(indentations);
            Token* name = e->name;
            string name_str = name->tok;
            printf(s344.ptr, name_str.ptr);
            for(int i = 0;
(i < array_size(e->args));(i = (i + 1)))
            {
                Expression arg = e->args[i];
                print_expression(&arg, (indentations + 2));
            }
            break;
        }
        case 4: {
            String_Literal* e = &expr->_4;
            string string_literal = e->str;
            print_indentations(indentations);
            printf(s345.ptr, string_literal.ptr);
            break;
        }
        case 5: {
            Unary_Node* e = &expr->_5;
            print_indentations(indentations);
            string op_str = get_op_string(e->op);
            printf(s346.ptr, op_str.ptr);
            print_indentations((indentations + 2));
            printf(s347.ptr);
            print_expression(e->base, (indentations + 4));
            break;
        }
        case 6: {
            Struct_Init_Node* e = &expr->_6;
            print_indentations(indentations);
            if ((e->name == 0))
            {
                printf(s348.ptr);
            }
            else
            {
                Token* name_tok = e->name;
                string name_str = name_tok->tok;
                printf(s349.ptr, name_str.ptr);
            }
            for(int i = 0;
(i < array_size(e->exprs));(i = (i + 1)))
            {
                print_expression(&e->exprs[i], (indentations + 2));
            }
            break;
        }
        case 7: {
            Array_Literal* e = &expr->_7;
            print_indentations(indentations);
            printf(s350.ptr);
            for(int i = 0;
(i < array_size(e->elements));(i = (i + 1)))
            {
                print_expression(&e->elements[i], (indentations + 2));
            }
            print_indentations(indentations);
            printf(s351.ptr);
            break;
        }
        }
    }
void print_decl(Decl_Node* decl, int indentations)
    {
        Decl_Node* tmp = decl;
        switch(tmp->_tag) {
        case 0: {
            Variable_Decl_Node* decl_ = &tmp->_0;
            Type decl_type = decl_->var_type;
            switch(decl_type._tag) {
            case 0: {
                Type_Builtin* var_decl_type = &decl_type._0;
                print_indentations((indentations + 2));
                printf(s352.ptr);
                print_indentations((indentations + 4));
                Token* token_symbol = decl_->symbol;
                string name_str = token_symbol->tok;
                printf(s353.ptr, name_str.ptr);
                if ((decl_->rhs != 0))
                {
                    print_indentations((indentations + 4));
                    printf(s354.ptr);
                    print_expression(decl_->rhs, (indentations + 6));
                }
                else
                {
                    print_indentations((indentations + 4));
                    printf(s355.ptr);
                }
                break;
            }
            case 1: {
                Type_Pointer* var_decl_type = &decl_type._1;
                print_indentations((indentations + 2));
                printf(s356.ptr);
                print_indentations((indentations + 4));
                Token* token_symbol = decl_->symbol;
                string name_str = token_symbol->tok;
                printf(s357.ptr, name_str.ptr);
                if ((decl_->rhs != 0))
                {
                    print_indentations((indentations + 4));
                    printf(s358.ptr);
                    print_expression(decl_->rhs, (indentations + 6));
                }
                else
                {
                    print_indentations((indentations + 4));
                    printf(s359.ptr);
                }
                break;
            }
            case 2: {
                Type_Proc* var_decl_type = &decl_type._2;
                print_indentations((indentations + 2));
                printf(s360.ptr);
                print_indentations((indentations + 4));
                Token* token_symbol = var_decl_type->name;
                string name_str = token_symbol->tok;
                printf(s361.ptr, name_str.ptr);
                if ((var_decl_type->return_type != 0))
                {
                    print_indentations((indentations + 4));
                    string type_string = get_type_string(var_decl_type->return_type[0]);
                    printf(s362.ptr, type_string.ptr);
                }
                else
                {
                    print_indentations((indentations + 4));
                    printf(s363.ptr);
                }
                print_indentations((indentations + 4));
                printf(s364.ptr);
                if ((var_decl_type->block != 0))
                {
                    print_block(var_decl_type->block, (indentations + 6));
                }
                else
                {
                    printf(s365.ptr);
                }
                break;
            }
            case 3: {
                Type_Array* var_decl_type = &decl_type._3;
                print_indentations((indentations + 2));
                printf(s366.ptr);
                print_indentations((indentations + 4));
                Token* token_symbol = decl_->symbol;
                string name_str = token_symbol->tok;
                printf(s367.ptr, name_str.ptr);
                if ((decl_->rhs != 0))
                {
                    print_indentations((indentations + 4));
                    printf(s368.ptr);
                    print_expression(decl_->rhs, (indentations + 6));
                }
                else
                {
                    print_indentations((indentations + 4));
                    printf(s369.ptr);
                }
                break;
            }
            case 4: {
                Type_Dynamic_Array* var_decl_type = &decl_type._4;
                print_indentations((indentations + 2));
                printf(s370.ptr);
                print_indentations((indentations + 4));
                Token* token_symbol = decl_->symbol;
                string name_str = token_symbol->tok;
                printf(s371.ptr, name_str.ptr);
                if ((decl_->rhs != 0))
                {
                    print_indentations((indentations + 4));
                    printf(s372.ptr);
                    print_expression(decl_->rhs, (indentations + 6));
                }
                else
                {
                    print_indentations((indentations + 4));
                    printf(s373.ptr);
                }
                break;
            }
            case 5: {
                Type_Choice* var_decl_type = &decl_type._5;
                todo(s374, s375, 2212);
                break;
            }
            case 6: {
                Type_Custom_Decl* var_decl_type = &decl_type._6;
                print_indentations((indentations + 2));
                Token* name_tok = var_decl_type->name;
                string name_str = name_tok->tok;
                printf(s376.ptr, name_str.ptr);
                for(int i = 0;
(i < array_size(var_decl_type->fields));(i = (i + 1)))
                {
                    Field field = var_decl_type->fields[i];
                    Token* field_token = field.name;
                    string field_str = field_token->tok;
                    print_indentations((indentations + 4));
                    string t = get_type_string(field.type_name);
                    printf(s377.ptr, field_str.ptr, t.ptr);
                }
                unreachable(s378, s379, 2227);
                break;
            }
            case 7: {
                Type_Custom* var_decl_type = &decl_type._7;
                print_indentations((indentations + 2));
                Token* name_tok = var_decl_type->name;
                string name_str = name_tok->tok;
                printf(s380.ptr, name_str.ptr);
                string type_str = name_tok->tok;
                print_indentations((indentations + 2));
                printf(s381.ptr, type_str.ptr);
                if ((decl_->rhs != 0))
                {
                    print_indentations((indentations + 4));
                    printf(s382.ptr);
                    print_expression(decl_->rhs, (indentations + 6));
                }
                else
                {
                    print_indentations((indentations + 4));
                    printf(s383.ptr);
                }
                break;
            }
            case 8: {
                Type_Unknown* var_decl_type = &decl_type._8;
                print_indentations((indentations + 2));
                printf(s384.ptr);
                print_indentations((indentations + 4));
                Token* token_symbol = decl_->symbol;
                string name_str = token_symbol->tok;
                printf(s385.ptr, name_str.ptr);
                if ((decl_->rhs != 0))
                {
                    print_indentations((indentations + 4));
                    printf(s386.ptr);
                    print_expression(decl_->rhs, (indentations + 6));
                }
                else
                {
                    print_indentations((indentations + 4));
                    printf(s387.ptr);
                }
                break;
            }
            }
            break;
        }
        }
    }
void print_if_statement(If_Node* if_node, int indentations)
    {
        if ((if_node->condition != 0))
        {
            print_indentations(indentations);
            printf(s388.ptr);
            print_indentations((indentations + 2));
            printf(s389.ptr);
            print_expression(if_node->condition, (indentations + 2));
        }
        else
        {
            print_indentations(indentations);
            printf(s390.ptr);
        }
        print_block(&if_node->block, (indentations + 2));
        if ((if_node->next != 0))
        {
            print_if_statement(if_node->next, indentations);
        }
    }
void print_for(For_Node* for_node, int indentations)
    {
        print_indentations(indentations);
        printf(s391.ptr);
        print_indentations(indentations);
        if (for_node->is_classic_for)
        {
        }
        printf(s392.ptr);
        if (for_node->condition)
        {
            print_expression(for_node->condition, (indentations + 2));
        }
        else
        {
            printf(s393.ptr);
        }
        print_block(&for_node->block, indentations);
    }
void print_expression_with_block(Expression_Statement_With_Block* expr_block_, int indentations)
    {
        print_indentations(indentations);
        printf(s394.ptr);
        Expression_Statement_With_Block* expr_block = expr_block_;
        switch(expr_block->_tag) {
        case 0: {
            If_Node* e_block = &expr_block->_0;
            print_if_statement(e_block, indentations);
            break;
        }
        case 1: {
            For_Node* e_block = &expr_block->_1;
            print_for(e_block, indentations);
            break;
        }
        case 2: {
            Match_Node* e_block = &expr_block->_2;
            print_indentations(indentations);
            printf(s395.ptr);
            break;
        }
        }
    }
void print_block(Block_Node* block, int indentations)
    {
        print_indentations(indentations);
        printf(s396.ptr);
        for(int i = 0;
(i < array_size(block->statements));(i = (i + 1)))
        {
            print_indentations((indentations + 2));
            printf(s397.ptr, i);
            Statement stmt = block->statements[i];
            switch(stmt._tag) {
            case 0: {
                Expression_Statement* type_ = &stmt._0;
                Expression_Statement* t = type_;
                print_indentations((indentations + 2));
                printf(s398.ptr);
                switch(t->_tag) {
                case 0: {
                    Expression* e = &t->_0;
                    print_expression(e, (indentations + 4));
                    break;
                }
                case 1: {
                    Expression_Statement_With_Block* e = &t->_1;
                    print_expression_with_block(e, (indentations + 4));
                    break;
                }
                }
                break;
            }
            case 1: {
                Decl_Node* type_ = &stmt._1;
                print_decl(type_, (indentations + 4));
                break;
            }
            case 2: {
                Return_Node* type_ = &stmt._2;
                print_indentations((indentations + 4));
                printf(s399.ptr);
                if ((type_->expr == 0))
                {
                    print_indentations((indentations + 6));
                    printf(s400.ptr);
                }
                else
                {
                    print_expression(type_->expr, (indentations + 6));
                }
                break;
            }
            case 3: {
                Continue_Node* type_ = &stmt._3;
                print_indentations((indentations + 4));
                printf(s401.ptr);
                break;
            }
            case 4: {
                Break_Node* type_ = &stmt._4;
                print_indentations((indentations + 4));
                printf(s402.ptr);
                break;
            }
            case 5: {
                Reserve_Statement* type_ = &stmt._5;
                break;
            }
            }
        }
        print_indentations(indentations);
        printf(s403.ptr);
    }
void print_ast(Block_Node root)
    {
        printf(s404.ptr);
        int indentations = 0;
        for(int i = 0;
(i < array_size(root.statements));(i = (i + 1)))
        {
            print_indentations((indentations + 2));
            printf(s405.ptr, i);
            Statement stmt = root.statements[i];
            switch(stmt._tag) {
            case 0: {
                Expression_Statement* type_ = &stmt._0;
                todo(s406, s407, 2382);
                break;
            }
            case 1: {
                Decl_Node* type_ = &stmt._1;
                print_decl(type_, (indentations + 2));
                break;
            }
            case 2: {
                Return_Node* type_ = &stmt._2;
                unreachable(s408, s409, 2388);
                break;
            }
            case 3: {
                Continue_Node* type_ = &stmt._3;
                break;
            }
            case 4: {
                Break_Node* type_ = &stmt._4;
                break;
            }
            case 5: {
                Reserve_Statement* type_ = &stmt._5;
                break;
            }
            }
        }
        printf(s410.ptr);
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
                array_append(result, tok);
                (i = (i + 1));
            }
            else
            {
                assert(((i + 2) < len), s411, s412, 2442);
                Token filepath_tok = tokens[(i + 1)];
                string filepath_str = filepath_tok.tok;
                Token semicolon_tok = tokens[(i + 2)];
                assert((semicolon_tok.tt == TK_SEMICOLON), s413, s414, 2446);
                string full_path = resolve_include_path(base_filename, filepath_str);
                string src = read_file_to_string(full_path);
                register_source(filepath_str, src);
                Token* child_tokens = tokenize(&src, filepath_str);
                Token* expanded = expand_includes(child_tokens, full_path);
                for(int j = 0;
(j < array_size(expanded));(j = (j + 1)))
                {
                    array_append(result, expanded[j]);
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
                (c_type = s415);
            }
            else
if ((t->kind == TYPE_U16))
            {
                (c_type = s416);
            }
            else
if ((t->kind == TYPE_U32))
            {
                (c_type = s417);
            }
            else
if ((t->kind == TYPE_U64))
            {
                (c_type = s418);
            }
            else
if ((t->kind == TYPE_I8))
            {
                (c_type = s419);
            }
            else
if ((t->kind == TYPE_I16))
            {
                (c_type = s420);
            }
            else
if ((t->kind == TYPE_I32))
            {
                (c_type = s421);
            }
            else
if ((t->kind == TYPE_I64))
            {
                (c_type = s422);
            }
            else
if ((t->kind == TYPE_BOOL))
            {
                (c_type = s423);
            }
            else
if ((t->kind == TYPE_STRING))
            {
                (c_type = s424);
            }
            else
if ((t->kind == TYPE_VOID_PTR))
            {
                if (safe)
                {
                    (c_type = s425);
                }
                else
                {
                    (c_type = s426);
                }
            }
            else
            {
                printf(s427.ptr, t->kind);
                assert(false, s428, s429, 2504);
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
                sb_push_str(&sb, s430);
            }
            else
            {
                sb_push_str(&sb, s431);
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
                sb_push_str(&sb, s432);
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
                sb_push_str(&sb, s433);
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
            todo(s434, s435, 2568);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_._6;
            todo(s436, s437, 2571);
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
            assert(t->resolved, s438, s439, 2583);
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
        (ast.root_block = create_block(&ast, true, (0 - 1), 0));
        return ast;
    }
void push_call_stack(Token** call_stack, Token* call)
    {
        array_append(call_stack, call);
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
        sb_push_str(&sb, s440);
        sb_push_str(&sb, name_str);
        sb_push_str(&sb, s441);
        string msg = sb_to_string(&sb);
        compile_error(name, msg, s442, 37);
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
        if (strcmp(name, s443))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s444))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s445))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s446))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s447))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s448))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s449))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s450))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s451))
        {
            return create_type_builtin(TYPE_VOID);
        }
        else
if (strcmp(name, s452))
        {
            return create_type_builtin(TYPE_VOID_PTR);
        }
        else
if (strcmp(name, s453))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s454))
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
        todo(s455, s456, 154);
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
            todo(s457, s458, 193);
            break;
        }
        case 1: {
            Type_Pointer* et = &expr_type->_1;
            todo(s459, s460, 194);
            break;
        }
        case 2: {
            Type_Proc* et = &expr_type->_2;
            todo(s461, s462, 195);
            break;
        }
        case 3: {
            Type_Array* et = &expr_type->_3;
            todo(s463, s464, 196);
            break;
        }
        case 4: {
            Type_Dynamic_Array* et = &expr_type->_4;
            todo(s465, s466, 197);
            break;
        }
        case 5: {
            Type_Choice* et = &expr_type->_5;
            todo(s467, s468, 198);
            break;
        }
        case 6: {
            Type_Custom_Decl* et = &expr_type->_6;
            todo(s469, s470, 199);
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
            assert(et->resolved, s471, s472, 214);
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
        assert(init->is_choice, s473, s474, 226);
        assert((array_size(init->exprs) == 1), s475, s476, 227);
        Expression expr = init->exprs[0];
        Type* expr_type = match_expression(s, &expr);
        bool success = match_tags(init, choice_type, expr_type);
        if (!success)
        {
            panic(s477, s478, 233);
        }
    }
Type* get_proc_return_type(Variable_Decl_Node* p)
    {
        Variable_Decl_Node* proc_var = p;
        Type proc_var_type = proc_var->var_type;
        switch(proc_var_type._tag) {
        case 0: {
            Type_Builtin* p_ = &proc_var_type._0;
            panic(s479, s480, 246);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s481, s482, 247);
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
            panic(s483, s484, 252);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s485, s486, 253);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s487, s488, 254);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s489, s490, 255);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s491, s492, 256);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s493, s494, 258);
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
            panic(s495, s496, 272);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s497, s498, 273);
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
            panic(s499, s500, 278);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s501, s502, 279);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s503, s504, 280);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s505, s506, 281);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s507, s508, 282);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s509, s510, 284);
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
            panic(s511, s512, 298);
            break;
        }
        case 1: {
            Type_Pointer* p_ = &proc_var_type._1;
            panic(s513, s514, 299);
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
            panic(s515, s516, 304);
            break;
        }
        case 4: {
            Type_Dynamic_Array* p_ = &proc_var_type._4;
            panic(s517, s518, 305);
            break;
        }
        case 5: {
            Type_Choice* p_ = &proc_var_type._5;
            panic(s519, s520, 306);
            break;
        }
        case 6: {
            Type_Custom_Decl* p_ = &proc_var_type._6;
            panic(s521, s522, 307);
            break;
        }
        case 7: {
            Type_Custom* p_ = &proc_var_type._7;
            panic(s523, s524, 308);
            break;
        }
        case 8: {
            Type_Unknown* p_ = &proc_var_type._8;
            todo(s525, s526, 310);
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
            panic(s527, s528, 381);
        }
        assert(((kind1 != 69) || (kind2 != 69)), s529, s530, 384);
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
        assert((arr != 0), s531, s532, 400);
        if (((index >= array_size(arr)) || (index < 0)))
        {
            panic(s533, s534, 402);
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
                array_append(new_args, tmp);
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
            array_append(ret->statements, b->statements[i]);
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
                    todo(s535, s536, 513);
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
                    todo(s537, s538, 558);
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
            todo(s539, s540, 588);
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
            unreachable(s541, s542, 615);
            break;
        }
        case 2: {
            Type_Proc* t = &t_outer->_2;
            unreachable(s543, s544, 616);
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
            unreachable(s545, s546, 619);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_outer->_6;
            unreachable(s547, s548, 620);
            break;
        }
        case 7: {
            Type_Custom* t = &t_outer->_7;
            unreachable(s549, s550, 621);
            break;
        }
        case 8: {
            Type_Unknown* t = &t_outer->_8;
            unreachable(s551, s552, 622);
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
            todo(s553, s554, 632);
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
            unreachable(s555, s556, 639);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &param_type->_6;
            unreachable(s557, s558, 640);
            break;
        }
        case 7: {
            Type_Custom* t = &param_type->_7;
            return deep_copy_type(arg_type);
            break;
        }
        case 8: {
            Type_Unknown* t = &param_type->_8;
            unreachable(s559, s560, 642);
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
string* create_new_typed_proc(State* s, Variable_Decl_Node* proc_decl, Type_Proc* proc_type, Call_Node* call)
    {
        Ast* ast = s->ast;
        assert(proc_type->is_generic, s561, s562, 701);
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
            unreachable(s563, s564, 711);
            break;
        }
        case 0: {
            Type_Builtin* pt = &proc_decl_type->_0;
            unreachable(s565, s566, 712);
            break;
        }
        case 2: {
            Type_Proc* pt = &proc_decl_type->_2;
            switch(new_proc_decl_type->_tag) {
            case 1: {
                Type_Pointer* new_pt = &new_proc_decl_type->_1;
                unreachable(s567, s568, 715);
                break;
            }
            case 0: {
                Type_Builtin* new_pt = &new_proc_decl_type->_0;
                unreachable(s569, s570, 716);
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
                    array_append(new_pt->args, tmp);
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
                unreachable(s571, s572, 758);
                break;
            }
            case 4: {
                Type_Dynamic_Array* new_pt = &new_proc_decl_type->_4;
                unreachable(s573, s574, 759);
                break;
            }
            case 5: {
                Type_Choice* new_pt = &new_proc_decl_type->_5;
                unreachable(s575, s576, 760);
                break;
            }
            case 6: {
                Type_Custom_Decl* new_pt = &new_proc_decl_type->_6;
                unreachable(s577, s578, 761);
                break;
            }
            case 7: {
                Type_Custom* new_pt = &new_proc_decl_type->_7;
                unreachable(s579, s580, 762);
                break;
            }
            case 8: {
                Type_Unknown* new_pt = &new_proc_decl_type->_8;
                unreachable(s581, s582, 763);
                break;
            }
            }
            break;
        }
        case 3: {
            Type_Array* pt = &proc_decl_type->_3;
            unreachable(s583, s584, 766);
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = &proc_decl_type->_4;
            unreachable(s585, s586, 767);
            break;
        }
        case 5: {
            Type_Choice* pt = &proc_decl_type->_5;
            unreachable(s587, s588, 768);
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = &proc_decl_type->_6;
            unreachable(s589, s590, 769);
            break;
        }
        case 7: {
            Type_Custom* pt = &proc_decl_type->_7;
            unreachable(s591, s592, 770);
            break;
        }
        case 8: {
            Type_Unknown* pt = &proc_decl_type->_8;
            unreachable(s593, s594, 771);
            break;
        }
        }
        assert((array_size(new_proc_type->default_vals) == 0), s595, s596, 778);
        assert((new_proc_type != 0), s597, s598, 779);
        (new_proc_type->is_generic = false);
        Token* new_name = new_proc_type->new_name;
        (new_name->tok = derive_generic_proc_name(s, new_name->tok, new_proc_type->args, generic_type_symbols, call));
        substitute_generic_arg_types(s, new_proc_type->args, generic_type_symbols, call);
        substitute_generic_return_type(new_proc_type, orig_args, generic_type_symbols);
        (new_proc_type->new_name = new_name);
        (new_proc_decl->symbol = new_name);
        string tmp = new_name->tok;
        string* ret = &new_name->tok;
        Proc_Header_Node new_proc_header = (Proc_Header_Node){new_proc_decl->symbol,new_proc_type->args,new_proc_type->return_type,new_proc_type->attributes,false,false,0,0};
        array_append(ast->procs, new_proc_header);
        Block_Node* root_block = &ast->root_block;
        Statement* statements = root_block->statements;
        Block_Node* new_block = new_proc_type->block;
        Statement* new_block_statements = new_block->statements;
        for(int i = 0;
(i < array_size(new_block_statements));(i = (i + 1)))
        {
            for(int j = 0;
(j < array_size(generic_type_symbols));(j = (j + 1)))
            {
                Token* type_symbol = generic_type_symbols[j];
                Statement* stmt = &new_block_statements[i];
                switch(stmt->_tag) {
                case 0: {
                    Expression_Statement* st = &stmt->_0;
                    break;
                }
                case 1: {
                    Decl_Node* st = &stmt->_1;
                    Decl_Node* s_ = st;
                    switch(s_->_tag) {
                    case 0: {
                        Variable_Decl_Node* decl = &s_->_0;
                        substitute_generic_var_types(s, decl, type_symbol, call, 0);
                        break;
                    }
                    }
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
                    todo(s599, s600, 824);
                    break;
                }
                }
            }
        }
        Variable_Decl_Node new_proc_var = new_proc_decl[0];
        Decl_Node decl = (Decl_Node){._tag = 0,._0=new_proc_var};
        Statement new_stmt = (Statement){._tag = 1,._1=decl};
        array_append(statements, new_stmt);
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
            unreachable(s601, s602, 861);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &big_type->_6;
            unreachable(s603, s604, 862);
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
            unreachable(s605, s606, 870);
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
            unreachable(s607, s608, 888);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t2->_6;
            unreachable(s609, s610, 889);
            break;
        }
        case 7: {
            Type_Custom* t = &t2->_7;
            break;
        }
        case 8: {
            Type_Unknown* t = &t2->_8;
            assert(t->resolved, s611, s612, 892);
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
            unreachable(s613, s614, 916);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t1->_6;
            unreachable(s615, s616, 917);
            break;
        }
        case 7: {
            Type_Custom* t = &t1->_7;
            memcpy(t1, t2, sizeof(Type));
            break;
        }
        case 8: {
            Type_Unknown* t = &t1->_8;
            unreachable(s617, s618, 922);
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
            unreachable(s619, s620, 935);
            break;
        }
        case 0: {
            Type_Builtin* pt = &proc_type->_0;
            unreachable(s621, s622, 936);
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
            unreachable(s623, s624, 947);
            break;
        }
        case 4: {
            Type_Dynamic_Array* pt = &proc_type->_4;
            unreachable(s625, s626, 948);
            break;
        }
        case 5: {
            Type_Choice* pt = &proc_type->_5;
            unreachable(s627, s628, 949);
            break;
        }
        case 6: {
            Type_Custom_Decl* pt = &proc_type->_6;
            unreachable(s629, s630, 950);
            break;
        }
        case 7: {
            Type_Custom* pt = &proc_type->_7;
            unreachable(s631, s632, 951);
            break;
        }
        case 8: {
            Type_Unknown* pt = &proc_type->_8;
            unreachable(s633, s634, 952);
            break;
        }
        }
        unreachable(s635, s636, 954);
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
                return 0;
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
            match_expression(s, e->rhs);
            return 0;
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
                if (strcmp(name, s637))
                {
                    return create_type_builtin(TYPE_BOOL);
                }
                if (strcmp(name, s638))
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
                printf(s639.ptr, name.ptr);
                panic(s640, s641, 1183);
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
                    compile_error(name_tok, s642, s643, 1218);
                }
                else
                {
                    for(int i = 0;
(i < default_vals_len);(i = (i + 1)))
                    {
                        array_append(e->args, default_vals[i]);
                    }
                }
            }
            else
if ((provided_args < 0))
            {
                compile_error(name_tok, s644, s645, 1225);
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
                assert((array_size(e->exprs) <= array_size(t->fields)), s646, s647, 1284);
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
                todo(s648, s649, 1318);
                break;
            }
            case 2: {
                Type_Proc* t = &t_->_2;
                todo(s650, s651, 1321);
                break;
            }
            case 3: {
                Type_Array* t = &t_->_3;
                todo(s652, s653, 1324);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &t_->_4;
                todo(s654, s655, 1327);
                break;
            }
            case 5: {
                Type_Choice* t = &t_->_5;
                todo(s656, s657, 1330);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &t_->_6;
                panic(s658, s659, 1333);
                break;
            }
            case 7: {
                Type_Custom* t = &t_->_7;
                todo(s660, s661, 1336);
                break;
            }
            case 8: {
                Type_Unknown* t = &t_->_8;
                panic(s662, s663, 1339);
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
            unreachable(s664, s665, 1368);
            break;
        }
        case 7: {
            Type_Custom* t = &var_type->_7;
            Type* type_declaration = lookup_type(s, t->name);
            if ((type_declaration == 0))
            {
                unknown_type_name_error(t->name);
            }
            break;
        }
        case 8: {
            Type_Unknown* t = &var_type->_8;
            Type* resolved_type = match_expression(s, v->rhs);
            if ((resolved_type == 0))
            {
                compile_error(v->symbol, s666, s667, 1381);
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
            panic(s668, s669, 1435);
            break;
        }
        case 1: {
            Type_Pointer* subject_type = &subject_type_container._1;
            panic(s670, s671, 1436);
            break;
        }
        case 2: {
            Type_Proc* subject_type = &subject_type_container._2;
            panic(s672, s673, 1437);
            break;
        }
        case 3: {
            Type_Array* subject_type = &subject_type_container._3;
            panic(s674, s675, 1438);
            break;
        }
        case 4: {
            Type_Dynamic_Array* subject_type = &subject_type_container._4;
            panic(s676, s677, 1439);
            break;
        }
        case 5: {
            Type_Choice* subject_type = &subject_type_container._5;
            panic(s678, s679, 1440);
            break;
        }
        case 6: {
            Type_Custom_Decl* subject_type = &subject_type_container._6;
            panic(s680, s681, 1441);
            break;
        }
        case 7: {
            Type_Custom* subject_type = &subject_type_container._7;
            panic(s682, s683, 1442);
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
            unreachable(s684, s685, 1463);
            break;
        }
        case 1: {
            Type_Pointer* t = &type_unknown->_1;
            unreachable(s686, s687, 1464);
            break;
        }
        case 2: {
            Type_Proc* t = &type_unknown->_2;
            unreachable(s688, s689, 1465);
            break;
        }
        case 3: {
            Type_Array* t = &type_unknown->_3;
            unreachable(s690, s691, 1466);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &type_unknown->_4;
            unreachable(s692, s693, 1467);
            break;
        }
        case 5: {
            Type_Choice* t = &type_unknown->_5;
            unreachable(s694, s695, 1468);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_unknown->_6;
            unreachable(s696, s697, 1469);
            break;
        }
        case 7: {
            Type_Custom* t = &type_unknown->_7;
            unreachable(s698, s699, 1470);
            break;
        }
        case 8: {
            Type_Unknown* t = &type_unknown->_8;
            assert(t->resolved, s700, s701, 1472);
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
            panic(s702, s703, 1481);
            break;
        }
        case 1: {
            Type_Pointer* t = &type_choice->_1;
            panic(s704, s705, 1482);
            break;
        }
        case 2: {
            Type_Proc* t = &type_choice->_2;
            panic(s706, s707, 1483);
            break;
        }
        case 3: {
            Type_Array* t = &type_choice->_3;
            panic(s708, s709, 1484);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &type_choice->_4;
            panic(s710, s711, 1485);
            break;
        }
        case 5: {
            Type_Choice* t = &type_choice->_5;
            return t;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &type_choice->_6;
            panic(s712, s713, 1490);
            break;
        }
        case 7: {
            Type_Custom* t = &type_choice->_7;
            unreachable(s714, s715, 1492);
            break;
        }
        case 8: {
            Type_Unknown* t = &type_choice->_8;
            unreachable(s716, s717, 1493);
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
            panic(s718, s719, 1502);
            break;
        }
        case 1: {
            Type_Pointer* t = &t_inner->_1;
            panic(s720, s721, 1503);
            break;
        }
        case 2: {
            Type_Proc* t = &t_inner->_2;
            panic(s722, s723, 1504);
            break;
        }
        case 3: {
            Type_Array* t = &t_inner->_3;
            panic(s724, s725, 1505);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t_inner->_4;
            panic(s726, s727, 1506);
            break;
        }
        case 5: {
            Type_Choice* t = &t_inner->_5;
            panic(s728, s729, 1508);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_inner->_6;
            panic(s730, s731, 1511);
            break;
        }
        case 7: {
            Type_Custom* t = &t_inner->_7;
            return t;
            break;
        }
        case 8: {
            Type_Unknown* t = &t_inner->_8;
            unreachable(s732, s733, 1516);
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
            panic(s734, s735, 1525);
            break;
        }
        case 1: {
            Type_Pointer* t = &t_inner->_1;
            panic(s736, s737, 1526);
            break;
        }
        case 2: {
            Type_Proc* t = &t_inner->_2;
            panic(s738, s739, 1527);
            break;
        }
        case 3: {
            Type_Array* t = &t_inner->_3;
            panic(s740, s741, 1528);
            break;
        }
        case 4: {
            Type_Dynamic_Array* t = &t_inner->_4;
            panic(s742, s743, 1529);
            break;
        }
        case 5: {
            Type_Choice* t = &t_inner->_5;
            return t;
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &t_inner->_6;
            panic(s744, s745, 1534);
            break;
        }
        case 7: {
            Type_Custom* t = &t_inner->_7;
            unreachable(s746, s747, 1536);
            break;
        }
        case 8: {
            Type_Unknown* t = &t_inner->_8;
            unreachable(s748, s749, 1537);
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
                panic(s750, s751, 1548);
                break;
            }
            case 1: {
                Type_Pointer* t_inner = &type_declaration->_1;
                panic(s752, s753, 1551);
                break;
            }
            case 2: {
                Type_Proc* t_inner = &type_declaration->_2;
                panic(s754, s755, 1554);
                break;
            }
            case 3: {
                Type_Array* t_inner = &type_declaration->_3;
                panic(s756, s757, 1557);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t_inner = &type_declaration->_4;
                panic(s758, s759, 1560);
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
                panic(s760, s761, 1579);
                break;
            }
            case 8: {
                Type_Unknown* t_inner = &type_declaration->_8;
                panic(s762, s763, 1582);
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
        Token tag_token_tmp = create_token((0 - 1), (0 - 1), tag_name, s764);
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
                    compile_error(field.name, s765, s766, 1664);
                }
                (var_type = payload_type[0]);
            }
            else
            {
                bool exists = sa_check_custom_type_exists(ast, field.name);
                if (!exists)
                {
                    compile_error(field.name, s767, s768, 1671);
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
            array_append(scope->map, var_decl);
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
            panic(s769, s770, 1725);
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
                panic(s771, s772, 1792);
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
                panic(s773, s774, 1799);
                break;
            }
            case 3: {
                Type_Array* subject_type = &subject_type_container->_3;
                panic(s775, s776, 1800);
                break;
            }
            case 4: {
                Type_Dynamic_Array* subject_type = &subject_type_container->_4;
                panic(s777, s778, 1801);
                break;
            }
            case 5: {
                Type_Choice* subject_type = &subject_type_container->_5;
                panic(s779, s780, 1802);
                break;
            }
            case 6: {
                Type_Custom_Decl* subject_type = &subject_type_container->_6;
                panic(s781, s782, 1803);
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
                unreachable(s783, s784, 1809);
                break;
            }
            }
            assert(((choice_type != 0) && (subject_type_def != 0)), s785, s786, 1814);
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
                            compile_error(arm_name, s787, s788, 1830);
                        }
                        int new_tag = array_size(choice_type->fields);
                        Field new_field = (Field){arm_name,arm_type[0],new_tag};
                        array_append(choice_type->fields, new_field);
                    }
                }
            }
            if ((array_size(eswb->blocks) != array_size(choice_type->fields)))
            {
                if (choice_type->is_variadic)
                {
                    compile_error(eswb->token, s789, s790, 1840);
                }
                compile_error(eswb->token, s791, s792, 1842);
            }
            if ((array_size(eswb->fields) != array_size(choice_type->fields)))
            {
                compile_error(eswb->token, s793, s794, 1848);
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
                    compile_error(field_name, s795, s796, 1864);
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
                printf(s797.ptr, name.ptr);
                panic(s798, s799, 1893);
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
                printf(s800.ptr, filename.ptr, name_tok->y, name_tok->x, name.ptr);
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
                panic(s801, s802, 1974);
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
            return s803;
        }
        string label = s804;
        switch(nt->_tag) {
        case 0: {
            Type_Builtin* tt = &nt->_0;
            unsigned char kind = tt->kind;
            if ((kind == TYPE_U8))
            {
                (label = s805);
            }
            else
if ((kind == TYPE_U16))
            {
                (label = s806);
            }
            else
if ((kind == TYPE_U32))
            {
                (label = s807);
            }
            else
if ((kind == TYPE_U64))
            {
                (label = s808);
            }
            else
if ((kind == TYPE_I8))
            {
                (label = s809);
            }
            else
if ((kind == TYPE_I16))
            {
                (label = s810);
            }
            else
if ((kind == TYPE_I32))
            {
                (label = s811);
            }
            else
if ((kind == TYPE_I64))
            {
                (label = s812);
            }
            else
if ((kind == TYPE_BOOL))
            {
                (label = s813);
            }
            else
if ((kind == TYPE_STRING))
            {
                (label = s814);
            }
            else
if ((kind == TYPE_VOID_PTR))
            {
                (label = s815);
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
        if (strcmp(name, s816))
        {
            return create_type_builtin(TYPE_U8);
        }
        else
if (strcmp(name, s817))
        {
            return create_type_builtin(TYPE_U16);
        }
        else
if (strcmp(name, s818))
        {
            return create_type_builtin(TYPE_U32);
        }
        else
if (strcmp(name, s819))
        {
            return create_type_builtin(TYPE_U64);
        }
        else
if (strcmp(name, s820))
        {
            return create_type_builtin(TYPE_I8);
        }
        else
if (strcmp(name, s821))
        {
            return create_type_builtin(TYPE_I16);
        }
        else
if (strcmp(name, s822))
        {
            return create_type_builtin(TYPE_I32);
        }
        else
if (strcmp(name, s823))
        {
            return create_type_builtin(TYPE_I64);
        }
        else
if (strcmp(name, s824))
        {
            return create_type_builtin(TYPE_BOOL);
        }
        else
if (strcmp(name, s825))
        {
            return create_type_builtin(TYPE_STRING);
        }
        else
if (strcmp(name, s826))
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
            compile_error(err_tok, s827, s828, 2106);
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
        Token tok_tmp = create_token((0 - 1), (0 - 1), label, s829);
        Token* label_tok = calloc(1, sizeof(Token));
        memcpy(label_tok, &tok_tmp, sizeof(Token));
        int new_tag = array_size(ct->fields);
        Type* norm_type = normalize_variadic_type(arg_type);
        Field new_field = (Field){label_tok,norm_type[0],new_tag};
        array_append(ct->fields, new_field);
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
            panic(s830, s831, 2140);
        }
        Variable_Decl_Node* proc_args = proc_type->args;
        int fixed_count = array_size(proc_args);
        int call_count = array_size(e->args);
        if ((call_count < fixed_count))
        {
            compile_error(name_tok, s832, s833, 2146);
        }
        Token* choice_tok = proc_type->variadic_choice_name;
        Type* choice_def = lookup_type(s, choice_tok);
        if ((choice_def == 0))
        {
            panic(s834, s835, 2151);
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
                compile_error(name_tok, s836, s837, 2165);
            }
            int tag = get_or_add_variadic_variant(s, ct, arg_type, name_tok);
            array_append(e->variadic_tags, tag);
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
                                array_append(ast->types, choice_wrapped);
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
void start_analysis(Ast* ast)
    {
        State s = (State){0,ast};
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
                unreachable(s838, s839, 26);
                break;
            }
            case 1: {
                Type_Pointer* t = &new_type._1;
                unreachable(s840, s841, 29);
                break;
            }
            case 2: {
                Type_Proc* t = &new_type._2;
                unreachable(s842, s843, 32);
                break;
            }
            case 3: {
                Type_Array* t = &new_type._3;
                unreachable(s844, s845, 35);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &new_type._4;
                unreachable(s846, s847, 38);
                break;
            }
            case 5: {
                Type_Choice* t = &new_type._5;
                if ((array_size(t->attributes) > 0))
                {
                    todo(s848, s849, 42);
                }
                sb_push_str(g->output, s850);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push(g->output, 32);
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s851);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &new_type._6;
                if ((array_size(t->attributes) > 0))
                {
                    todo(s852, s853, 55);
                }
                sb_push_str(g->output, s854);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push(g->output, 32);
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s855);
                break;
            }
            case 7: {
                Type_Custom* t = &new_type._7;
                unreachable(s856, s857, 66);
                break;
            }
            case 8: {
                Type_Unknown* t = &new_type._8;
                unreachable(s858, s859, 69);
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
                unreachable(s860, s861, 78);
                break;
            }
            case 1: {
                Type_Pointer* t = &new_type._1;
                unreachable(s862, s863, 81);
                break;
            }
            case 2: {
                Type_Proc* t = &new_type._2;
                unreachable(s864, s865, 84);
                break;
            }
            case 3: {
                Type_Array* t = &new_type._3;
                unreachable(s866, s867, 87);
                break;
            }
            case 4: {
                Type_Dynamic_Array* t = &new_type._4;
                unreachable(s868, s869, 90);
                break;
            }
            case 5: {
                Type_Choice* t = &new_type._5;
                if ((array_size(t->attributes) > 0))
                {
                    todo(s870, s871, 94);
                }
                sb_push_str(g->output, s872);
                Token* choice_name = t->name;
                string choice_name_str = choice_name->tok;
                sb_push_str(g->output, choice_name_str);
                sb_push_str(g->output, s873);
                (g->indentation_level = (g->indentation_level + 1));
                output_indentations(g);
                sb_push_str(g->output, s874);
                output_indentations(g);
                sb_push_str(g->output, s875);
                (g->indentation_level = (g->indentation_level + 1));
                for(int i = 0;
(i < array_size(t->fields));(i = (i + 1)))
                {
                    output_indentations(g);
                    Field field = t->fields[i];
                    string c_type = get_c_type(field.type_name, false);
                    Token* field_name = field.name;
                    sb_push_str(g->output, c_type);
                    sb_push_str(g->output, s876);
                    sb_push_int(g->output, i);
                    sb_push_str(g->output, s877);
                }
                (g->indentation_level = (g->indentation_level - 1));
                output_indentations(g);
                sb_push_str(g->output, s878);
                (g->indentation_level = (g->indentation_level - 1));
                sb_push_str(g->output, s879);
                break;
            }
            case 6: {
                Type_Custom_Decl* t = &new_type._6;
                if ((array_size(t->attributes) > 0))
                {
                    todo(s880, s881, 126);
                }
                sb_push_str(g->output, s882);
                Token* struct_name = t->name;
                string struct_name_str = struct_name->tok;
                sb_push_str(g->output, struct_name_str);
                sb_push_str(g->output, s883);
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
                    sb_push_str(g->output, s884);
                }
                (g->indentation_level = (g->indentation_level - 1));
                sb_push_str(g->output, s885);
                break;
            }
            case 7: {
                Type_Custom* t = &new_type._7;
                unreachable(s886, s887, 148);
                break;
            }
            case 8: {
                Type_Unknown* t = &new_type._8;
                unreachable(s888, s889, 151);
                break;
            }
            }
        }
    }
void write_start(Generator* g)
    {
        sb_push_str(g->output, s890);
        sb_push_str(g->output, s891);
        sb_push_str(g->output, s892);
        sb_push_str(g->output, s893);
        sb_push_str(g->output, s894);
        sb_push_str(g->output, s895);
        sb_push_str(g->output, s896);
        sb_push_str(g->output, s897);
        sb_push_str(g->output, s898);
        sb_push_str(g->output, s899);
        sb_push_str(g->output, s900);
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
            if (strcmp(procedure_name->tok, s901))
            {
                String_Builder sb_sig = {0};
                String_Builder sb_call = {0};
                int arg_count = array_size(procedure->args);
                sb_push_str(&sb_sig, s902);
                sb_push_str(&sb_call, s903);
                for(int j = 0;
(j < arg_count);(j = (j + 1)))
                {
                    Variable_Decl_Node* main_arg = &procedure->args[j];
                    Token* main_arg_sym = main_arg->symbol;
                    string main_arg_type = get_c_type(main_arg->var_type, false);
                    if (strcmp(main_arg_sym->tok, s904))
                    {
                        (main_arg_type = s905);
                    }
                    sb_push_str(&sb_sig, main_arg_type);
                    sb_push(&sb_sig, 32);
                    sb_push_str(&sb_sig, main_arg_sym->tok);
                    sb_push_str(&sb_call, main_arg_sym->tok);
                    if ((j != (arg_count - 1)))
                    {
                        sb_push_str(&sb_sig, s906);
                        sb_push_str(&sb_call, s907);
                    }
                }
                sb_push(&sb_sig, 41);
                sb_push_str(&sb_call, s908);
                (g->main_declaration = sb_to_string(&sb_sig));
                sb_push_str(g->output, g->main_declaration);
                sb_push_str(g->output, s909);
                (cel_main_call = sb_to_string(&sb_call));
                continue;
            }
            string attr_string = attributes_to_string(procedure->attributes);
            sb_push_str(g->output, attr_string);
            if ((procedure->return_type == 0))
            {
                sb_push_str(g->output, s910);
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
                    sb_push_str(g->output, s911);
                }
            }
            if (procedure->is_variadic)
            {
                if ((array_size(procedure->args) > 0))
                {
                    sb_push_str(g->output, s912);
                }
                Token* v_choice = procedure->variadic_choice_name;
                Token* v_param = procedure->variadic_param;
                sb_push_str(g->output, v_choice->tok);
                sb_push_str(g->output, s913);
                sb_push_str(g->output, v_param->tok);
                sb_push_str(g->output, s914);
                sb_push_str(g->output, v_param->tok);
            }
            sb_push_str(g->output, s915);
        }
        for(int i = 0;
(i < array_size(g->strings));(i = (i + 1)))
        {
            sb_push_str(g->output, s916);
            string index = itostr(i);
            sb_push(g->output, 115);
            sb_push_str(g->output, index);
            String_Literal string_literal = g->strings[i];
            string str = string_literal.str;
            sb_push_str(g->output, s917);
            string length_str = itostr(str.length);
            sb_push_str(g->output, length_str);
            sb_push_str(g->output, s918);
            sb_push_str(g->output, length_str);
            sb_push_str(g->output, s919);
            for(int j = 0;
(j < str.length);(j = (j + 1)))
            {
                unsigned char ch = str.ptr[j];
                sb_push_str(g->output, s920);
                if ((ch == 92))
                {
                    sb_push(g->output, ch);
                    (j = (j + 1));
                    sb_push(g->output, str.ptr[j]);
                }
                else
if ((ch == 39))
                {
                    sb_push(g->output, 92);
                    sb_push(g->output, 39);
                }
                else
                {
                    sb_push(g->output, ch);
                }
                sb_push_str(g->output, s921);
                if ((j < (str.length - 1)))
                {
                    sb_push_str(g->output, s922);
                }
            }
            sb_push_str(g->output, s923);
        }
        sb_push_str(g->output, s924);
        sb_push_str(g->output, cel_main_call);
        sb_push_str(g->output, s925);
        write_runtime(g);
    }
void compile(int _x)
    {
        int args_len = 7;
        unsigned char* args[8] = {s926.ptr,s927.ptr,s928.ptr,s929.ptr,s930.ptr,s931.ptr,s932.ptr,0};
        int res = run_process(s933, args);
    }
void output_indentations(Generator* g)
    {
        for(int i = 0;
(i < g->indentation_level);(i = (i + 1)))
        {
            sb_push_str(g->output, s934);
        }
    }
string get_attribute_string(Attribute* attribute)
    {
        if ((attribute->kind == ATTRIBUTE_EXTERN))
        {
            return s935;
        }
        else
if ((attribute->kind == ATTRIBUTE_STATIC))
        {
            return s936;
        }
        else
if ((attribute->kind == ATTRIBUTE_CONST))
        {
            return s937;
        }
        else
        {
            unreachable(s938, s939, 319);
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
        sb_push_str(g->output, s954);
        sb_push_str(g->output, s955);
        sb_push_str(g->output, s956);
        sb_push_str(g->output, s957);
        sb_push_str(g->output, s958);
        sb_push_str(g->output, s959);
        sb_push_str(g->output, s960);
        sb_push_str(g->output, s961);
        sb_push_str(g->output, s962);
        sb_push_str(g->output, s963);
        sb_push_str(g->output, s964);
        sb_push_str(g->output, s965);
        sb_push_str(g->output, s966);
        sb_push_str(g->output, s967);
        sb_push_str(g->output, s968);
        sb_push_str(g->output, s969);
        sb_push_str(g->output, s970);
        sb_push_str(g->output, s971);
        sb_push_str(g->output, s972);
        sb_push_str(g->output, s973);
        sb_push_str(g->output, s974);
        sb_push_str(g->output, s975);
        sb_push_str(g->output, s976);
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
        if (strcmp(name->tok, s977))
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
                sb_push_str(g->output, s978);
            }
            sb_push_str(g->output, name->tok);
            sb_push_str(g->output, s979);
            for(int i = 0;
(i < array_size(proc_->args));(i = (i + 1)))
            {
                Variable_Decl_Node* arg = &proc_->args[i];
                walk_variable_decl(g, arg);
                if ((i != (array_size(proc_->args) - 1)))
                {
                    sb_push_str(g->output, s980);
                }
            }
            if (proc_->is_variadic)
            {
                if ((array_size(proc_->args) > 0))
                {
                    sb_push_str(g->output, s981);
                }
                Token* v_choice = proc_->variadic_choice_name;
                Token* v_param = proc_->variadic_param;
                sb_push_str(g->output, v_choice->tok);
                sb_push_str(g->output, s982);
                sb_push_str(g->output, v_param->tok);
                sb_push_str(g->output, s983);
                sb_push_str(g->output, v_param->tok);
            }
            if ((proc_->block != 0))
            {
                sb_push_str(g->output, s984);
            }
            else
            {
                sb_push_str(g->output, s985);
            }
        }
        if ((proc_->block != 0))
        {
            walk_block(g, proc_->block, false);
        }
        else
        {
            sb_push_str(g->output, s986);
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
            return s987;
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
                    sb_push_str(g->output, s988);
                }
                else
                {
                    sb_push_str(g->output, s989);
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
                    sb_push_str(g->output, s990);
                }
                else
                {
                    sb_push_str(g->output, s991);
                }
                walk_member_rhs(g, e->rhs);
                return;            }
            sb_push_str(g->output, s992);
            walk_expression(g, e->lhs);
            if ((e->op == OP_ADD))
            {
                sb_push_str(g->output, s993);
            }
            else
if ((e->op == OP_SUB))
            {
                sb_push_str(g->output, s994);
            }
            else
if ((e->op == OP_MUL))
            {
                sb_push_str(g->output, s995);
            }
            else
if ((e->op == OP_DIV))
            {
                sb_push_str(g->output, s996);
            }
            else
if ((e->op == OP_OR))
            {
                sb_push_str(g->output, s997);
            }
            else
if ((e->op == OP_LOGICAL_OR))
            {
                sb_push_str(g->output, s998);
            }
            else
if ((e->op == OP_LOGICAL_AND))
            {
                sb_push_str(g->output, s999);
            }
            else
if ((e->op == OP_GT))
            {
                sb_push_str(g->output, s1000);
            }
            else
if ((e->op == OP_GTE))
            {
                sb_push_str(g->output, s1001);
            }
            else
if ((e->op == OP_LT))
            {
                sb_push_str(g->output, s1002);
            }
            else
if ((e->op == OP_LTE))
            {
                sb_push_str(g->output, s1003);
            }
            else
if ((e->op == OP_EQUAL))
            {
                sb_push_str(g->output, s1004);
            }
            else
if ((e->op == OP_NOT_EQUAL))
            {
                sb_push_str(g->output, s1005);
            }
            else
if ((e->op == OP_REFERENCE))
            {
                sb_push_str(g->output, s1006);
            }
            else
if ((e->op == OP_ASSIGN))
            {
                sb_push_str(g->output, s1007);
            }
            else
if ((e->op == OP_ACCESS))
            {
                if (e->needs_ptr_deref)
                {
                    sb_push_str(g->output, s1008);
                }
                else
                {
                    sb_push_str(g->output, s1009);
                }
            }
            else
if ((e->op == OP_ARRAY_INDEX))
            {
                unreachable(s1010, s1011, 559);
            }
            else
if ((e->op == OP_NOT))
            {
                unreachable(s1012, s1013, 561);
            }
            else
if ((e->op == OP_AND))
            {
                unreachable(s1014, s1015, 563);
            }
            else
if ((e->op == OP_LEFT_SHIFT))
            {
                sb_push_str(g->output, s1016);
            }
            else
if ((e->op == OP_RIGHT_SHIFT))
            {
                sb_push_str(g->output, s1017);
            }
            else
if ((e->op == OP_BITWISE_XOR))
            {
                sb_push_str(g->output, s1018);
            }
            else
if ((e->op == OP_ADD_ASSIGN))
            {
                sb_push_str(g->output, s1019);
            }
            else
if ((e->op == OP_SUB_ASSIGN))
            {
                sb_push_str(g->output, s1020);
            }
            else
if ((e->op == OP_MOD))
            {
                sb_push_str(g->output, s1021);
            }
            else
            {
                panic(s1022, s1023, 577);
            }
            walk_expression(g, e->rhs);
            sb_push_str(g->output, s1024);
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
            if ((g->in_variadic_proc && (strcmp(str, s1025) && (array_size(e->args) == 1))))
            {
                Expression* first_arg = &e->args[0];
                switch(first_arg->_tag) {
                case 2: {
                    Variable_Node* fa = &first_arg->_2;
                    Token* sym_tok = fa->symbol;
                    if (strcmp(sym_tok->tok, g->variadic_param_name))
                    {
                        sb_push_str(g->output, s1026);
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
            sb_push_str(g->output, str);
            sb_push_str(g->output, s1027);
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
                    sb_push_str(g->output, s1028);
                }
                if ((total_count > fixed_count))
                {
                    sb_push_str(g->output, s1029);
                    sb_push_str(g->output, choice_name);
                    sb_push_str(g->output, s1030);
                    for(int i = fixed_count;
(i < total_count);(i = (i + 1)))
                    {
                        int tag_i = e->variadic_tags[(i - fixed_count)];
                        sb_push_str(g->output, s1031);
                        sb_push_str(g->output, choice_name);
                        sb_push_str(g->output, s1032);
                        sb_push_int(g->output, tag_i);
                        sb_push_str(g->output, s1033);
                        sb_push_int(g->output, tag_i);
                        sb_push_str(g->output, s1034);
                        walk_expression(g, &e->args[i]);
                        sb_push_str(g->output, s1035);
                        if ((i != (total_count - 1)))
                        {
                            sb_push_str(g->output, s1036);
                        }
                    }
                    sb_push_str(g->output, s1037);
                    sb_push_int(g->output, (total_count - fixed_count));
                }
                else
                {
                    sb_push_str(g->output, s1038);
                    sb_push_str(g->output, choice_name);
                    sb_push_str(g->output, s1039);
                }
            }
            else
            {
                for(int i = 0;
(i < array_size(e->args));(i = (i + 1)))
                {
                    walk_expression(g, &e->args[i]);
                    if ((i != (array_size(e->args) - 1)))
                    {
                        sb_push_str(g->output, s1040);
                    }
                }
            }
            sb_push_str(g->output, s1041);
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
            if ((e->op == OP_BITWISE_XOR))
            {
                sb_push_str(g->output, s1042);
            }
            else
if ((e->op == OP_AND))
            {
                sb_push_str(g->output, s1043);
            }
            else
if ((e->op == OP_NOT))
            {
                sb_push_str(g->output, s1044);
            }
            else
if ((e->op == OP_BITWISE_NOT))
            {
                sb_push_str(g->output, s1045);
            }
            else
if ((e->op == OP_REFERENCE))
            {
                sb_push_str(g->output, s1046);
            }
            else
if ((e->op == OP_ARRAY_INDEX))
            {
                walk_expression(g, e->base);
                sb_push_str(g->output, s1047);
                walk_expression(g, e->expr);
                sb_push_str(g->output, s1048);
                return;            }
            else
if ((e->op == OP_DEREF))
            {
                sb_push_str(g->output, s1049);
            }
            else
if ((e->op == OP_CAST))
            {
                string cast_to = get_c_type(e->cast_to[0], false);
                sb_push_str(g->output, s1050);
                sb_push_str(g->output, cast_to);
                sb_push_str(g->output, s1051);
            }
            else
            {
                printf(s1052.ptr, e->op);
                panic(s1053, s1054, 696);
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
                assert((array_size(e->exprs) == 1), s1055, s1056, 707);
                sb_push_str(g->output, s1057);
                sb_push_int(g->output, e->tag);
                sb_push(g->output, 44);
                sb_push_str(g->output, s1058);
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
            todo(s1059, s1060, 785);
            break;
        }
        case 6: {
            Type_Custom_Decl* t = &var_type._6;
            unreachable(s1061, s1062, 788);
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
            assert(t->resolved, s1063, s1064, 797);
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
                    sb_push_str(g->output, s1065);
                    walk_expression(g, variable_decl->rhs);
                }
                else
                {
                    if (is_arr)
                    {
                        sb_push_str(g->output, s1066);
                    }
                    else
if (is_dyn_arr)
                    {
                        string inner_type_str = get_c_type(dyn_inner_type[0], false);
                        sb_push_str(g->output, s1067);
                        sb_push_str(g->output, inner_type_str);
                        sb_push(g->output, 41);
                    }
                    else
if (is_type_custom)
                    {
                        sb_push_str(g->output, s1068);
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
                sb_push_str(g->output, s1069);
                break;
            }
            case 1: {
                Type_Pointer* _n = &var_type._1;
                sb_push_str(g->output, s1070);
                break;
            }
            case 2: {
                Type_Proc* _n = &var_type._2;
                break;
            }
            case 3: {
                Type_Array* _n = &var_type._3;
                sb_push_str(g->output, s1071);
                break;
            }
            case 4: {
                Type_Dynamic_Array* _n = &var_type._4;
                sb_push_str(g->output, s1072);
                break;
            }
            case 5: {
                Type_Choice* _n = &var_type._5;
                sb_push_str(g->output, s1073);
                break;
            }
            case 6: {
                Type_Custom_Decl* _n = &var_type._6;
                sb_push_str(g->output, s1074);
                break;
            }
            case 7: {
                Type_Custom* _n = &var_type._7;
                sb_push_str(g->output, s1075);
                break;
            }
            case 8: {
                Type_Unknown* _n = &var_type._8;
                sb_push_str(g->output, s1076);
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
            sb_push_str(g->output, s1077);
        }
        if ((if_node->condition != 0))
        {
            sb_push_str(g->output, s1078);
            walk_expression(g, if_node->condition);
            sb_push_str(g->output, s1079);
            walk_block(g, &if_node->block, false);
        }
        else
        {
            assert(if_node->is_else, s1080, s1081, 883);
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
            sb_push_str(g->output, s1082);
            assert((for_node->init != 0), s1083, s1084, 894);
            assert((for_node->condition != 0), s1085, s1086, 895);
            assert((for_node->post != 0), s1087, s1088, 896);
            walk_statement(g, for_node->init);
            walk_expression(g, for_node->condition);
            sb_push_str(g->output, s1089);
            walk_expression(g, for_node->post);
            sb_push_str(g->output, s1090);
            walk_block(g, &for_node->block, false);
        }
        else
        {
            sb_push_str(g->output, s1091);
            if ((for_node->condition == 0))
            {
                sb_push_str(g->output, s1092);
            }
            else
            {
                walk_expression(g, for_node->condition);
            }
            sb_push_str(g->output, s1093);
            walk_block(g, &for_node->block, false);
        }
    }
void walk_match_node(Generator* g, Match_Node* m)
    {
        Variable_Decl_Node* subject = m->subject;
        Token* subject_symbol = subject->symbol;
        sb_push_str(g->output, s1094);
        walk_expression(g, subject->rhs);
        if (m->needs_deref)
        {
            sb_push_str(g->output, s1095);
        }
        else
        {
            sb_push_str(g->output, s1096);
        }
        for(int i = 0;
(i < array_size(m->blocks));(i = (i + 1)))
        {
            Field* field = &m->fields[i];
            Token* field_name = field->name;
            output_indentations(g);
            sb_push_str(g->output, s1097);
            sb_push_int(g->output, field->tag);
            sb_push_str(g->output, s1098);
            walk_block(g, &m->blocks[i], true);
            (g->indentation_level = (g->indentation_level + 1));
            output_indentations(g);
            sb_push_str(g->output, s1099);
            (g->indentation_level = (g->indentation_level - 1));
            output_indentations(g);
            sb_push_str(g->output, s1100);
        }
        output_indentations(g);
        sb_push_str(g->output, s1101);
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
                sb_push_str(g->output, s1102);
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
                sb_push_str(g->output, s1103);
            }
            else
            {
                sb_push_str(g->output, s1104);
                walk_expression(g, n->expr);
                sb_push_str(g->output, s1105);
            }
            break;
        }
        case 3: {
            Continue_Node* n = &statement->_3;
            sb_push_str(g->output, s1106);
            break;
        }
        case 4: {
            Break_Node* n = &statement->_4;
            sb_push_str(g->output, s1107);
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
            sb_push_str(g->output, s1108);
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
            sb_push_str(g->output, s1109);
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
        write_string_builder_to_file(sb, s1110);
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
        assert((source_files_count < MAX_SOURCE_FILES), s1111, s1112, 15);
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
        unsigned char* env = getenv(s1113.ptr);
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
            sb_push_str(&sb, s1114);
        }
        sb_push_str(&sb, s1115);
        sb_push_str(&sb, msg);
        if (on)
        {
            sb_push(&sb, 27);
            sb_push_str(&sb, s1116);
        }
        sb_push(&sb, 10);
        string error_line = get_line(src, line_no);
        if ((error_line.ptr == 0))
        {
            string out = sb_to_string(&sb);
            printf(s1117.ptr, out.ptr);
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
                    sb_push_str(&sb, s1118);
                }
            }
            sb_push_int(&sb, n);
            if (on)
            {
                if ((n == line_no))
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1119);
                }
            }
            sb_push_str(&sb, s1120);
            if ((n == line_no))
            {
                int ctx_len = ctx_line.length;
                sb_push_range(&sb, ctx_line, 0, start);
                if (on)
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1121);
                }
                sb_push_range(&sb, ctx_line, start, end);
                if (on)
                {
                    sb_push(&sb, 27);
                    sb_push_str(&sb, s1122);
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
        printf(s1123.ptr, out.ptr);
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
            printf(s1124.ptr, file.ptr, line, msg.ptr);
        }
        string token_str = token->tok;
        report_error_at(token->filename, token->y, token->x, token_str.length, msg);
        exit(1);
    }
void print_usage(int i)
    {
        string PROGRAM_NAME = s1125;
        printf(s1126.ptr, PROGRAM_NAME.ptr);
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
