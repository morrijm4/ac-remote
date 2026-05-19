#include "handlers.h"
#include "stdlib.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_check.h"
#include "uri.h"
#include "ir.h"

#define MAX_PARAM_LEN 16

static const char *TAG = "transmit";

static esp_err_t handler(httpd_req_t *req) {
    char *buf;
    size_t buf_len;
    char param[MAX_PARAM_LEN], dec_param[MAX_PARAM_LEN];
    uint16_t addr = 0, cmd = 0;
    
    buf_len = httpd_req_get_url_query_len(req) + 1;

    if (buf_len <= 1) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Bad Request");
        ESP_LOGW(TAG, "No query parameters found");
        return ESP_FAIL;
    }

    buf = malloc(buf_len * sizeof(char));
    if (buf == NULL) {
        ESP_LOGE(TAG, "buffer aloc failed");
        ESP_RETURN_ON_ERROR(httpd_resp_send_500(req), TAG, "Failed to send 500");
        return ESP_ERR_NO_MEM;
    }

    if (httpd_req_get_url_query_str(req, buf, buf_len) == ESP_OK) {
        ESP_LOGI(TAG, "Found URL query => %s", buf);

        if (httpd_query_key_value(buf, "addr", param, sizeof(param)) == ESP_OK) {
            uri_decode(dec_param, param, strnlen(param, MAX_PARAM_LEN));
            addr = strtol(dec_param, NULL, 16); // TODO: handler strtol errors
        }
        if (httpd_query_key_value(buf, "cmd", param, sizeof(param)) == ESP_OK) {
            uri_decode(dec_param, param, strnlen(param, MAX_PARAM_LEN));
            cmd = strtol(dec_param, NULL, 16); // TODO: handler strtol errors
        }
    }

    if (addr == 0 || cmd == 0) {
        free(buf);
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Bad Request");
        ESP_LOGW(TAG, "Not all query parameters were found");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Address => 0x%04X | Command => 0x%04X", addr, cmd);

    ir_transmitter_handle_t *transmitter = req->user_ctx;

    esp_err_t err;
    if ((err = ir_transmit(transmitter, addr, cmd)) != ESP_OK) {
        free(buf);
        ESP_LOGE(TAG, "Failed to transmit IR");
        ESP_RETURN_ON_ERROR(httpd_resp_send_500(req), TAG, "Failed to send 500");
        return err;
    };

    httpd_resp_set_status(req, "204 No Content");
    httpd_resp_send(req, NULL, 0);

    free(buf);
    return ESP_OK;
}

httpd_uri_t transmit = {
    .uri = "/transmit",
    .method = HTTP_GET,
    .handler = handler,
    .user_ctx = NULL,
};
