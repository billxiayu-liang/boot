/*
 * Allwinner do disp param update from ini in uboot
 *
 * (C) Copyright 2023  <liujuan1@allwinnertech.com>
 *
 * SPDX-License-Identifier:	GPL-2.0+
 */

#include <fs.h>
#include <common.h>
#include <environment.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <linux/ctype.h>
#include <sunxi_disp_param_from_ini.h>
#include <sunxi_display2.h>

#if defined(CONFIG_AIOT_DISP_PARAM_UPDATE)
#define PARAM_SIZE  10240
#define TEST_KEY_COUNT 1000
#define MAX_KEY_COUNT 1000
#define MAX_GROUP_LENGTH 50

struct key_info group_info[MAX_KEY_COUNT];
extern int sunxi_partition_get_partno_byname(const char *part_name);

void remove_spaces(char *str)
{
	char *src = str;
	char *dst = str;
	while (*src) {
		if (!isspace((unsigned char)*src)) {
			*dst = *src;
			dst++;
		}
		src++;
	}

	*dst = '\0';
}

int parse_group_string(const char *group_string)
{
	int count = 0;
	const char *delimiter = "\n";

	memset(group_info, '\0', sizeof(group_info));
	char *line = strtok((char *)group_string, delimiter);

	while (line != NULL && count < MAX_KEY_COUNT) {
		char *equal_sign = strchr(line, '=');
		if (equal_sign != NULL) {
			strncpy(group_info[count].key_name, line, equal_sign - line);
			group_info[count].key_name[equal_sign - line] = '\0';
			strcpy(group_info[count].key_value, equal_sign + 1);

			remove_spaces(group_info[count].key_name);
			remove_spaces(group_info[count].key_value);

			count++;
		}
		line = strtok(NULL, delimiter);
	}
	return count;
}

int new_parse_group_string(const char *group_string, struct key_info *group_info)
{
	int value_len = 0;
	const char *delimiter = "\n";
	struct key_info *tmp_info = group_info;

	/*
	 * sunxi standard example:
	 * panel-init-sequence=[
	   39 01 04 B9 FF 83 94
	   39 01 03 BA 73 83
	   ];
	 * reset-on-sequence = <1 10>, <0 20>, <1 100>;
	 */
	if (strstr(group_string, ";"))
		delimiter = ";";

	char *line = strtok((char *)group_string, delimiter);

	while (line != NULL) {
		char *equal_sign = strchr(line, '=');
		if (equal_sign != NULL) {
			strncpy(tmp_info->key_name, line, equal_sign - line);
			tmp_info->key_name[equal_sign - line] = '\0';

			value_len = strlen(equal_sign + 1);
			if (value_len > MAX_VALUE_SIZE)
				tick_printf("parse_group_string: key value size[%d] exceed max size[%d]!\n",
							value_len, MAX_VALUE_SIZE);
			strcpy(tmp_info->key_value, equal_sign + 1);

			remove_spaces(tmp_info->key_name);

			tmp_info++;
		}
		line = strtok(NULL, delimiter);
	}
	return 0;
}

static bool ini_update_value(struct ini_option *input, char *original_data, char **new_data)
{
	char *line;
	int in_target_group = 0;
	int key_found = 0;
	char *output;
	const char *sp = "\n";
	char saved_char;

	if (strstr(original_data, "\r\n"))
		sp = "\r\n";

	output = malloc(PARAM_SIZE);
	if (!output) {
		printf("ini_update_value: fail to malloc!\n");
		return false;
	}

	output[0] = '\0';

	char *data_copy = strdup(original_data);
	line = strtok(data_copy, sp);
	while (line) {
		char processed_line[256];
		strncpy(processed_line, line, sizeof(processed_line)-1);

		if (processed_line[0] == '[') {
			in_target_group = 0;
			char *end = strchr(processed_line, ']');
			if (end) {
				saved_char = *end;
				*end = '\0';
				remove_spaces(processed_line+1);
				if (strcmp(processed_line+1, input->group_name) == 0)
					in_target_group = 1;
				*end = saved_char;
			}
		} else if (in_target_group) {
			char *eq_pos = strchr(processed_line, '=');
			if (eq_pos) {
				char current_key[1024];
				strncpy(current_key, processed_line, eq_pos - processed_line);
				current_key[eq_pos - processed_line] = '\0';
				remove_spaces(current_key);

				if (strcmp(current_key, input->key) == 0) {
					snprintf(processed_line, sizeof(processed_line),
							"%s=%s;", input->key, input->value);
					in_target_group = 0;
					key_found = 1;
				}
			}
		}
		strcat(output, processed_line);
		strcat(output, sp);

		line = strtok(NULL, sp);
	}
	free(data_copy);

	if (!key_found) {
		pr_err("Key %s not found in group %s\n", input->key, input->group_name);
		free(output);
		return false;
	}

	*new_data = output;
	return true;
}

int set_file_to_partiton(struct ini_option *input)
{
	int partno = -1;
	loff_t actwrite;
	char part_info[16] = { 0 };
	char *data;
	char *modified_data = NULL;
	int ret;

	partno = sunxi_partition_get_partno_byname(input->part_name);
	if (partno < 0) {
		pr_err("boot-resource is not found!\n");
		return -1;
	}
	snprintf(part_info, 16, "0:%x", partno);

	data = get_file_from_partiton(input->file_name, input->part_name);
	ret = ini_update_value(input, data, &modified_data);
	if (!ret) {
		pr_err("Failed to modify INI content\n");
		free(data);
		return -1;
	}

	fs_set_blk_dev("sunxi_flash", part_info, FS_TYPE_FAT);
	fs_write(input->file_name, (ulong)modified_data, 0, strlen(modified_data) + 1, &actwrite);

	free(modified_data);
	return 0;
}

extern int do_fat_size(cmd_tbl_t *cmdtp, int flag, int argc, char * const argv[]);
char *get_file_from_partiton(char *file_name, char *part_name)
{

	char *data;
	int partno = -1;
	char part_info[16] = { 0 };
	loff_t read = 0;

	partno = sunxi_partition_get_partno_byname(part_name);
	if (partno < 0) {
		pr_err("%s is not found!\n", part_name);
		return NULL;
	}
	snprintf(part_info, 16, "0:%x", partno);

	/* must free after use by user */
	data = memalign(4096, PARAM_SIZE);

	fs_set_blk_dev("sunxi_flash", part_info, FS_TYPE_FAT);
	fs_read(file_name, (ulong)data, 0, 0, &read);
	if (read > PARAM_SIZE || !read) {
		pr_warn("Read %d size is wrong!\n", read);
		free(data);
		return NULL;
	}
	return data;
}

struct key_info *ini_get_group_info(char *group_name, const char *data)
{
	char *line;
	char *temp;
	char *mark;
	char *sp = "\n";
	char *group_string;
	int found_group = 0;
	char current_group[MAX_GROUP_LENGTH] = "";

	if (!data) {
		pr_err("input file is NULL!\n");
		return NULL;
	}

	group_string = malloc(PARAM_SIZE);
	if (!group_string) {
		pr_err("fail to malloc!\n");
		return NULL;
	}

	mark = malloc(PARAM_SIZE);
	if (!mark) {
		pr_err("fail to malloc!\n");
		free(group_string);
		return NULL;
	}
	strcpy(mark, data);
	line = strtok(mark, sp);
	if (line[strlen(line)-1] == '\r')
		sp = "\r\n";

	memset(group_string, 0, strlen(group_string));
	while (line != NULL) {
		if (line[0] == '[') {
			if (found_group) {
				break;
			}
			memset(current_group, 0, sizeof(current_group));
			strncpy(current_group, line + 1, strcspn(line + 1, "]"));
			current_group[strcspn(current_group, "\r")] = '\0';
			if (strcmp(current_group, group_name) == 0) {
				found_group = 1;
			} else {
				found_group = 0;
			}
		} else if (found_group) {
			temp = group_string;
			sprintf(group_string, "%s\n%s", temp, line);
		}

		line = strtok(NULL, sp);
	}
	if (found_group) {
		found_group = parse_group_string(group_string);
		free(group_string);
		free(mark);
		return group_info;
	} else {
		pr_warn("Group [%s] not found\n", group_name);
		memset(group_info, '\0', sizeof(group_info));
		free(group_string);
		free(mark);
		return NULL;
	}
	return NULL;
}

int ini_new_get_group_info(char *group_name, const char *data, struct key_info *group_info)
{
	char *line;
	char *temp;
	char *mark;
	char *sp = "\n";
	char *group_string;
	int found_group = 0;
	char current_group[MAX_GROUP_LENGTH] = "";

	if (!data) {
		printf("ini_get_group_info: input file is NULL!\n");
		return -1;
	}

	group_string = malloc(PARAM_SIZE);
	if (!group_string) {
		printf("ini_get_group_info: fail to malloc!\n");
		return -1;
	}

	mark = malloc(PARAM_SIZE);
	if (!mark) {
		printf("ini_get_group_info: fail to malloc!\n");
		free(group_string);
		return -1;
	}
	strcpy(mark, data);
	line = strtok(mark, sp);
	if (line[strlen(line)-1] == '\r')
		sp = "\r\n";

	memset(group_string, 0, strlen(group_string));
	while (line != NULL) {
		if (line[0] == '[') {
			if (found_group) {
				break;
			}
			memset(current_group, 0, sizeof(current_group));
			strncpy(current_group, line + 1, strcspn(line + 1, "]"));
			current_group[strcspn(current_group, "\r")] = '\0';
			if (strcmp(current_group, group_name) == 0) {
				found_group = 1;
			} else {
				found_group = 0;
			}
		} else if (found_group) {
			temp = group_string;
			sprintf(group_string, "%s\n%s", temp, line);
		}

		line = strtok(NULL, sp);
	}
	if (found_group) {
		new_parse_group_string(group_string, group_info);
		free(group_string);
		free(mark);
	} else {
		pr_warn("Group [%s] not found\n", group_name);
		free(group_string);
		free(mark);
	}
	return 0;
}

char *ini_get_string(struct key_info *p, char *key_name)
{
	struct key_info *info = p;

	while (strlen(info->key_name)) {
		printf("key_name: %s p_key_name: %s\n", info->key_name, key_name);
		if (strcmp(info->key_name, key_name) == 0)
			return info->key_value;
		info++;
	}

	pr_err("can not find key:%s\n", key_name);
	return NULL;
}

int ini_get_int(struct key_info *p, char *key_name)
{
	const char *ret;

	ret = ini_get_string(p, key_name);
	if (ret)
		return simple_strtol(ret, NULL, 10);
	else
		return -1;
}

int get_struct_count(struct key_info *group_info)
{
	int valid_count = 0;
	for (int i = 0; i < MAX_KEY_COUNT; i++) {
		if (group_info[i].key_name[0] != '\0' || group_info[i].key_value[0] != '\0') {
			valid_count++;
		} else {
			break;
		}
	}
	return valid_count;
}

static int do_disp_param(cmd_tbl_t *cmdtp, int flag, int argc, char * const argv[])
{
	if (argc < 4)
		return -1;
	char *temp;
	char *data = NULL;
	int i;
	struct key_info *info = malloc(sizeof(struct key_info) * TEST_KEY_COUNT);

	memset(info, 0, sizeof(struct key_info) * TEST_KEY_COUNT);
	if (strcmp(argv[1], "get_group") == 0 && argc == 4) {
		printf("get group info from ini...\n");
		data = get_file_from_partiton(argv[2], "boot-resource");
		ini_new_get_group_info(argv[3], data, info);
		struct key_info *tmp_info = info;
		while (strlen(tmp_info->key_name)) {
			printf("Key: %s, key_Value: %s\n", tmp_info->key_name, tmp_info->key_value);
			tmp_info++;
		}
	} else if (strcmp(argv[1], "get_int") == 0 && argc == 5) {
		printf("get int from ini...\n");
		data = get_file_from_partiton(argv[2], "boot-resource");
		ini_new_get_group_info(argv[3], data, info);
		i = ini_get_int(info, argv[4]);
		printf("value:%d\n", i);
	} else if (strcmp(argv[1], "get_string") == 0 && argc == 5) {
		printf("get string from ini...\n");
		data = get_file_from_partiton(argv[2], "boot-resource");
		ini_new_get_group_info(argv[3], data, info);
		temp = ini_get_string(info, argv[4]);
		printf("value:%s\n", temp);
	} else if (strcmp(argv[1], "set_key") == 0 && argc == 7) {
		struct ini_option ini_get_option;
		ini_get_option.file_name = argv[2];
		ini_get_option.part_name = argv[3];
		ini_get_option.group_name = argv[4];
		ini_get_option.key = argv[5];
		ini_get_option.value = argv[6];
		set_file_to_partiton(&ini_get_option);
	} else {
		printf("do not support this command!\n");
		free(info);
		return 0;
	}
	free(data);
	free(info);
	return 0;
}

U_BOOT_CMD(
		disp_param_ini,	7,	1,	do_disp_param,
		"some test function for sunxi display param from ini",
		"get_group/get_int/get_string/set_key"
);

#endif
