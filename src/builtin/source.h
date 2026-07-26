static int builtin_source(char** args) {
    FILE* fp;
    char* line;
    size_t len;
    ssize_t nread;
    int lastexit;
    if (!args[1]) {
        fprintf(stderr, "source: usage: source <filename>\n");
        return 1;
    }
    fp = fopen(args[1], "r");
    if (!fp) {
        fprintf(stderr, "source: %s: ", args[1]);
        perror("");
        return 1;
    }
    lastexit = 0;
    line = NULL;
    len = 0;
    while ((nread = getline(&line, &len, fp)) != -1) {
        char **tokens;
        int *quote_flags;
        naesh_pipeline *pipeline;
        char *p;
        int start;
        if (nread > 0 && line[nread - 1] == '\n') line[nread - 1] = '\0';
        p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (!*p || *p == '#') continue;
        start = (int)(p - line);
        {
            int i;
            for (i = start; line[i]; i++) {
                if (line[i] == '#') {
                    line[i] = '\0';
                    break;
                }
            }
        }
        tokens = naesh_parse_line(line, &quote_flags);
        {
            int i;
            for (i = 0; tokens[i]; i++) {
                char *expanded = expand_env(tokens[i], lastexit, quote_flags[i]);
                free(tokens[i]);
                tokens[i] = expanded;
            }
        }
        {
            int i;
            for (i = 0; tokens[i]; i++) {
                if (quote_flags[i] == 2) {
                    char *escaped = esc(tokens[i]);
                    if (escaped) {
                        free(tokens[i]);
                        tokens[i] = escaped;
                    }
                }
            }
        }
        naesh_quote_flags_free(quote_flags);
        pipeline = naesh_parse(tokens);
        if (pipeline) {
            if (pipeline->count > 0) {
                lastexit = naesh_exec_pipeline(pipeline);
            }
            naesh_pipeline_free(pipeline);
        }
        {
            int i;
            for (i = 0; tokens[i]; i++) free(tokens[i]);
        }
        free(tokens);
    }
    free(line);
    fclose(fp);
    return lastexit;
}

static int builtin_source_dot(char **args) {return builtin_source(args);} /*neo: dont ever ask why. remove this and `_dot` from the macro and you'll see why. */
REGISTER_BUILTIN(".", builtin_source_dot)
REGISTER_BUILTIN("source", builtin_source)
