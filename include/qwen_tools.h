#ifndef SCHIPIA_QWEN_TOOLS_H
#define SCHIPIA_QWEN_TOOLS_H
/* Chamada de ferramentas (tool calling) no formato da API OpenAI para modelos Qwen.
 *
 * - qw_tools: o array "tools" de uma requisição de chat, compilado para restrição.
 * - qw_constraint: autômato por byte que só aceita JSON válido para o esquema. No modo
 *   de ferramenta aceita exatamente {"name": <ferramenta>, "arguments": <objeto>}, com os
 *   argumentos restritos ao JSON Schema da ferramenta escolhida.
 * - qw_constraint_select: escolhe os tokens de maior logit cujo texto o autômato aceita.
 * - qw_chat_render: aplica o template de chat do Qwen3 ou do Qwen2.5 (com ferramentas).
 *
 * Subconjunto de JSON Schema suportado: type (string ou lista), properties, required,
 * items, enum/const de strings. Objetos com "properties" aceitam só as chaves declaradas,
 * cada uma no máximo uma vez, e exigem as de "required" (como o modo strict da OpenAI).
 * anyOf/oneOf/allOf/$ref/not e palavras desconhecidas viram "qualquer JSON válido".
 */
#include <stddef.h>
#include <stdint.h>

typedef struct qw_tools qw_tools;
typedef struct qw_constraint qw_constraint;

/* Lê o campo "tools" de uma requisição JSON. Sem ferramentas: devolve NULL com err vazio.
 * Erro: NULL, errno=EINVAL e mensagem em err. Até 64 ferramentas, nomes [A-Za-z0-9_.-]{1,64}. */
qw_tools *qw_tools_parse(const char *request_json, size_t length, char *err, size_t errlen);
void qw_tools_close(qw_tools *tools);
size_t qw_tools_count(const qw_tools *tools);
const char *qw_tools_name(const qw_tools *tools, size_t index);
int qw_tools_find(const qw_tools *tools, const char *name); /* índice ou -1 */

/* Chamada de ferramenta: "only" restringe a uma ferramenta (índice), -1 libera todas. */
qw_constraint *qw_constraint_tool_call(const qw_tools *tools, int only);
/* Valor JSON restrito a um esquema (texto JSON Schema); schema NULL = qualquer JSON. */
qw_constraint *qw_constraint_schema(const char *schema_json, size_t length, char *err, size_t errlen);
/* "response_format" de uma requisição: {"type":"json_object"} ou
 * {"type":"json_schema","json_schema":{"schema":{...}}}. Ausente ou "text": NULL com err vazio. */
qw_constraint *qw_constraint_response_format(const char *request_json, size_t length, char *err, size_t errlen);
void qw_constraint_reset(qw_constraint *c);
/* Consome bytes. 0 = aceitos; -1 = rejeitados, e o estado fica como estava. */
int qw_constraint_feed(qw_constraint *c, const char *bytes, size_t length);
/* Valor completo (no modo ferramenta: objeto externo fechado). */
int qw_constraint_done(const qw_constraint *c);
/* Ferramenta escolhida no modo ferramenta (-1 enquanto o nome não terminou). */
int qw_constraint_tool(const qw_constraint *c);
void qw_constraint_close(qw_constraint *c);

/* Texto de um token. */
typedef const char *(*qw_piece_fn)(void *context, uint32_t token, size_t *length);
/* Até "max" tokens de maior logit, em ordem decrescente, aceitáveis agora:
 * IDs >= special_from só entram se estiverem em "specials"; os demais precisam ter texto
 * aceito pela restrição (c NULL = qualquer texto). Logits -inf são ignorados.
 * Devolve quantos foram escritos em ids/values (0 = nenhum token possível). */
size_t qw_constraint_select(const qw_constraint *c, qw_piece_fn piece, void *context,
                            const float *logits, unsigned vocab, uint32_t special_from,
                            const uint32_t *specials, size_t nspecials,
                            uint32_t *ids, float *values, size_t max);

enum { QW_CHAT_QWEN3 = 3, QW_CHAT_QWEN25 = 25 };
/* Prompt a partir de "messages" (roles system/user/assistant/tool, content string, null ou
 * partes {"type":"text"}), com as ferramentas quando tools != NULL, terminando em
 * "<|im_start|>assistant\n". Igual ao apply_chat_template do Transformers, exceto que no
 * Qwen2.5 arguments em string é renderizado como objeto (o formato do treinamento).
 * Devolve string alocada com malloc, ou NULL com errno e mensagem em err. */
char *qw_chat_render(const char *request_json, size_t length, const qw_tools *tools,
                     int family, char *err, size_t errlen);

/* Texto entre <tool_call> e </tool_call> -> nome e argumentos (JSON alocado com malloc). */
int qw_tool_call_split(const char *json, size_t length, char *name, size_t namelen,
                       char **arguments);
#endif
