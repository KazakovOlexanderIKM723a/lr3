idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "." 
    PRIV_REQUIRES driver esp_driver_gpio soc
)

set(ulp_app_name ulp_sum)
set(ulp_sources "asm_sum.S")
set(ulp_exp_dep_srcs "main.c")

ulp_embed_binary(${ulp_app_name} "${ulp_sources}" "${ulp_exp_dep_srcs}")