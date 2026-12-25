
/* This file was generated automatically by Zephir do not modify it! */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <php.h>

#include "php_ext.h"
#include "stub.h"

#include <ext/standard/info.h>

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/globals.h"
#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/memory.h"



zend_class_entry *stub_testinterface_ce;
zend_class_entry *stub_issue2635_inner_ce;
zend_class_entry *stub_issue2165_issueextendinterface_ce;
zend_class_entry *stub_issue2635_outer_ce;
zend_class_entry *stub_interfaces_interfaceint_ce;
zend_class_entry *stub_interfaces_interfaceintsignature_ce;
zend_class_entry *stub_issue1824interface_ce;
zend_class_entry *stub_issue2165_issueinterface_ce;
zend_class_entry *stub_issue609returninterface_ce;
zend_class_entry *stub_methodinterface_ce;
zend_class_entry *stub_oo_scopes_scopetesterinterface_ce;
zend_class_entry *stub_ooimpl_zbeginning_ce;
zend_class_entry *stub_attributes_contract_ce;
zend_class_entry *stub_attributes_counter_ce;
zend_class_entry *stub_diinterface_ce;
zend_class_entry *stub_extendedinterface_ce;
zend_class_entry *stub_integration_psr_http_message_messageinterfaceex_ce;
zend_class_entry *stub_interfaces_interfacestaticmethod_ce;
zend_class_entry *stub_issue1824trait_ce;
zend_class_entry *stub_issue2796trait_ce;
zend_class_entry *stub_issue609returntrait_ce;
zend_class_entry *stub_issue822trait_ce;
zend_class_entry *stub_issue941trait_ce;
zend_class_entry *stub_ooimpl_abeginning_ce;
zend_class_entry *stub_traits_counter_ce;
zend_class_entry *stub_traits_nameable_ce;
zend_class_entry *stub_invokes_abstractprotected_ce;
zend_class_entry *stub_oo_extend_exception_ce;
zend_class_entry *stub_issue2784base_ce;
zend_class_entry *stub_issue2824pair_ce;
zend_class_entry *stub_oo_extend_db_exception_ce;
zend_class_entry *stub_scallparent_ce;
zend_class_entry *stub_bench_ce;
zend_class_entry *stub_constantsparent_ce;
zend_class_entry *stub_globals_session_base_ce;
zend_class_entry *stub_invokes_abstractinvoker_ce;
zend_class_entry *stub_invokes_abstractinvokercomplex_ce;
zend_class_entry *stub_issue1628abstract_ce;
zend_class_entry *stub_issue1824base_ce;
zend_class_entry *stub_issue2275base_ce;
zend_class_entry *stub_issue2324_ce;
zend_class_entry *stub_issue2505_ce;
zend_class_entry *stub_issue2537_ce;
zend_class_entry *stub_issue2635_base_ce;
zend_class_entry *stub_issue2723base_ce;
zend_class_entry *stub_issue2785_ce;
zend_class_entry *stub_issue2799_ce;
zend_class_entry *stub_issue2831base_ce;
zend_class_entry *stub_issue941_ce;
zend_class_entry *stub_oo_abstractstatic_ce;
zend_class_entry *stub_oo_extend_db_query_exception_ce;
zend_class_entry *stub_oo_oodynamica_ce;
zend_class_entry *stub_oo_scopes_hasprivatemethod_ce;
zend_class_entry *stub_properties_publicproperties_ce;
zend_class_entry *stub_propertycache_ce;
zend_class_entry *stub_0__closure_ce;
zend_class_entry *stub_100__closure_ce;
zend_class_entry *stub_101__closure_ce;
zend_class_entry *stub_102__closure_ce;
zend_class_entry *stub_103__closure_ce;
zend_class_entry *stub_104__closure_ce;
zend_class_entry *stub_105__closure_ce;
zend_class_entry *stub_106__closure_ce;
zend_class_entry *stub_107__closure_ce;
zend_class_entry *stub_108__closure_ce;
zend_class_entry *stub_109__closure_ce;
zend_class_entry *stub_10__closure_ce;
zend_class_entry *stub_110__closure_ce;
zend_class_entry *stub_111__closure_ce;
zend_class_entry *stub_112__closure_ce;
zend_class_entry *stub_113__closure_ce;
zend_class_entry *stub_114__closure_ce;
zend_class_entry *stub_115__closure_ce;
zend_class_entry *stub_116__closure_ce;
zend_class_entry *stub_11__closure_ce;
zend_class_entry *stub_12__closure_ce;
zend_class_entry *stub_13__closure_ce;
zend_class_entry *stub_14__closure_ce;
zend_class_entry *stub_15__closure_ce;
zend_class_entry *stub_16__closure_ce;
zend_class_entry *stub_17__closure_ce;
zend_class_entry *stub_18__closure_ce;
zend_class_entry *stub_19__closure_ce;
zend_class_entry *stub_1__closure_ce;
zend_class_entry *stub_20__closure_ce;
zend_class_entry *stub_21__closure_ce;
zend_class_entry *stub_22__closure_ce;
zend_class_entry *stub_23__closure_ce;
zend_class_entry *stub_24__closure_ce;
zend_class_entry *stub_25__closure_ce;
zend_class_entry *stub_26__closure_ce;
zend_class_entry *stub_27__closure_ce;
zend_class_entry *stub_28__closure_ce;
zend_class_entry *stub_29__closure_ce;
zend_class_entry *stub_2__closure_ce;
zend_class_entry *stub_30__closure_ce;
zend_class_entry *stub_31__closure_ce;
zend_class_entry *stub_32__closure_ce;
zend_class_entry *stub_33__closure_ce;
zend_class_entry *stub_34__closure_ce;
zend_class_entry *stub_35__closure_ce;
zend_class_entry *stub_36__closure_ce;
zend_class_entry *stub_37__closure_ce;
zend_class_entry *stub_38__closure_ce;
zend_class_entry *stub_39__closure_ce;
zend_class_entry *stub_3__closure_ce;
zend_class_entry *stub_40__closure_ce;
zend_class_entry *stub_41__closure_ce;
zend_class_entry *stub_42__closure_ce;
zend_class_entry *stub_43__closure_ce;
zend_class_entry *stub_44__closure_ce;
zend_class_entry *stub_45__closure_ce;
zend_class_entry *stub_46__closure_ce;
zend_class_entry *stub_47__closure_ce;
zend_class_entry *stub_48__closure_ce;
zend_class_entry *stub_49__closure_ce;
zend_class_entry *stub_4__closure_ce;
zend_class_entry *stub_50__closure_ce;
zend_class_entry *stub_51__closure_ce;
zend_class_entry *stub_52__closure_ce;
zend_class_entry *stub_53__closure_ce;
zend_class_entry *stub_54__closure_ce;
zend_class_entry *stub_55__closure_ce;
zend_class_entry *stub_56__closure_ce;
zend_class_entry *stub_57__closure_ce;
zend_class_entry *stub_58__closure_ce;
zend_class_entry *stub_59__closure_ce;
zend_class_entry *stub_5__closure_ce;
zend_class_entry *stub_60__closure_ce;
zend_class_entry *stub_61__closure_ce;
zend_class_entry *stub_62__closure_ce;
zend_class_entry *stub_63__closure_ce;
zend_class_entry *stub_64__closure_ce;
zend_class_entry *stub_65__closure_ce;
zend_class_entry *stub_66__closure_ce;
zend_class_entry *stub_67__closure_ce;
zend_class_entry *stub_68__closure_ce;
zend_class_entry *stub_69__closure_ce;
zend_class_entry *stub_6__closure_ce;
zend_class_entry *stub_70__closure_ce;
zend_class_entry *stub_71__closure_ce;
zend_class_entry *stub_72__closure_ce;
zend_class_entry *stub_73__closure_ce;
zend_class_entry *stub_74__closure_ce;
zend_class_entry *stub_75__closure_ce;
zend_class_entry *stub_76__closure_ce;
zend_class_entry *stub_77__closure_ce;
zend_class_entry *stub_78__closure_ce;
zend_class_entry *stub_79__closure_ce;
zend_class_entry *stub_7__closure_ce;
zend_class_entry *stub_80__closure_ce;
zend_class_entry *stub_81__closure_ce;
zend_class_entry *stub_82__closure_ce;
zend_class_entry *stub_83__closure_ce;
zend_class_entry *stub_84__closure_ce;
zend_class_entry *stub_85__closure_ce;
zend_class_entry *stub_86__closure_ce;
zend_class_entry *stub_87__closure_ce;
zend_class_entry *stub_88__closure_ce;
zend_class_entry *stub_89__closure_ce;
zend_class_entry *stub_8__closure_ce;
zend_class_entry *stub_90__closure_ce;
zend_class_entry *stub_91__closure_ce;
zend_class_entry *stub_92__closure_ce;
zend_class_entry *stub_93__closure_ce;
zend_class_entry *stub_94__closure_ce;
zend_class_entry *stub_95__closure_ce;
zend_class_entry *stub_96__closure_ce;
zend_class_entry *stub_97__closure_ce;
zend_class_entry *stub_98__closure_ce;
zend_class_entry *stub_99__closure_ce;
zend_class_entry *stub_9__closure_ce;
zend_class_entry *stub_args_single_integer_ce;
zend_class_entry *stub_args_single_str_ce;
zend_class_entry *stub_args_single_strmixed_ce;
zend_class_entry *stub_arithmetic_ce;
zend_class_entry *stub_arrayaccessarr_ce;
zend_class_entry *stub_arrayaccessobj_ce;
zend_class_entry *stub_arrayaccessproperty_ce;
zend_class_entry *stub_arrayaccesstest_ce;
zend_class_entry *stub_arrayisset_ce;
zend_class_entry *stub_arrayiterator_ce;
zend_class_entry *stub_arrayiteratortest_ce;
zend_class_entry *stub_arraymanipulation_ce;
zend_class_entry *stub_arrayobject_ce;
zend_class_entry *stub_arrayread_ce;
zend_class_entry *stub_arraysearch_ce;
zend_class_entry *stub_arraywrite_ce;
zend_class_entry *stub_assign_ce;
zend_class_entry *stub_attributes_counteruser_ce;
zend_class_entry *stub_attributes_demo_ce;
zend_class_entry *stub_attributes_marker_ce;
zend_class_entry *stub_attributes_tools_ce;
zend_class_entry *stub_bench_foo_ce;
zend_class_entry *stub_bench_sitechild_ce;
zend_class_entry *stub_bitwise_ce;
zend_class_entry *stub_branchprediction_ce;
zend_class_entry *stub_bufferops_ce;
zend_class_entry *stub_builtin_arraymethods_ce;
zend_class_entry *stub_builtin_charmethods_ce;
zend_class_entry *stub_builtin_intmethods_ce;
zend_class_entry *stub_builtin_stringmethods_ce;
zend_class_entry *stub_cast_ce;
zend_class_entry *stub_cblock_ce;
zend_class_entry *stub_chars_ce;
zend_class_entry *stub_closures_ce;
zend_class_entry *stub_compare_ce;
zend_class_entry *stub_concat_ce;
zend_class_entry *stub_constantparameterdefault_ce;
zend_class_entry *stub_constants_ce;
zend_class_entry *stub_constantsinterface_ce;
zend_class_entry *stub_constantsinterfacea_ce;
zend_class_entry *stub_constantsinterfaceb_ce;
zend_class_entry *stub_constructors_issue1803_ce;
zend_class_entry *stub_declaretest_ce;
zend_class_entry *stub_destructure_ce;
zend_class_entry *stub_echoes_ce;
zend_class_entry *stub_emptytest_ce;
zend_class_entry *stub_evaltest_ce;
zend_class_entry *stub_exception_ce;
zend_class_entry *stub_exceptions_ce;
zend_class_entry *stub_exists_ce;
zend_class_entry *stub_exitdie_ce;
zend_class_entry *stub_factorial_ce;
zend_class_entry *stub_fannkuch_ce;
zend_class_entry *stub_fasta_ce;
zend_class_entry *stub_fcall_ce;
zend_class_entry *stub_fetchtest_ce;
zend_class_entry *stub_fibonnaci_ce;
zend_class_entry *stub_flow_ce;
zend_class_entry *stub_flow_switchflow_ce;
zend_class_entry *stub_fortytwo_ce;
zend_class_entry *stub_functional_ce;
zend_class_entry *stub_functionexists_ce;
zend_class_entry *stub_functions_ce;
zend_class_entry *stub_generators_ce;
zend_class_entry *stub_geometry_ce;
zend_class_entry *stub_globals_ce;
zend_class_entry *stub_globals_env_ce;
zend_class_entry *stub_globals_post_ce;
zend_class_entry *stub_globals_server_ce;
zend_class_entry *stub_globals_serverrequestfactory_ce;
zend_class_entry *stub_globals_session_child_ce;
zend_class_entry *stub_instance_ce;
zend_class_entry *stub_instanceoff_ce;
zend_class_entry *stub_integration_psr_extendexternal_ce;
zend_class_entry *stub_interfaces_implementint_ce;
zend_class_entry *stub_interfaces_implementinterface_ce;
zend_class_entry *stub_internalclasses_ce;
zend_class_entry *stub_internalinterfaces_ce;
zend_class_entry *stub_invoke_ce;
zend_class_entry *stub_invokes_invokeprotected_ce;
zend_class_entry *stub_invokes_invokeprotectedcomplex_ce;
zend_class_entry *stub_issettest_ce;
zend_class_entry *stub_issue1097_ce;
zend_class_entry *stub_issue1134_ce;
zend_class_entry *stub_issue1404_ce;
zend_class_entry *stub_issue1521_ce;
zend_class_entry *stub_issue1628_ce;
zend_class_entry *stub_issue1629_ce;
zend_class_entry *stub_issue1634_ce;
zend_class_entry *stub_issue1704_ce;
zend_class_entry *stub_issue1706_ce;
zend_class_entry *stub_issue1790_ce;
zend_class_entry *stub_issue1824_ce;
zend_class_entry *stub_issue1824assign_ce;
zend_class_entry *stub_issue1824defaults_ce;
zend_class_entry *stub_issue1824related_ce;
zend_class_entry *stub_issue2030_ce;
zend_class_entry *stub_issue2061_ce;
zend_class_entry *stub_issue2063_ce;
zend_class_entry *stub_issue2165_issue_ce;
zend_class_entry *stub_issue2167_ce;
zend_class_entry *stub_issue2275_ce;
zend_class_entry *stub_issue2324extended_ce;
zend_class_entry *stub_issue2385_ce;
zend_class_entry *stub_issue2394_ce;
zend_class_entry *stub_issue2409_ce;
zend_class_entry *stub_issue2428_ce;
zend_class_entry *stub_issue2469_ce;
zend_class_entry *stub_issue2505crosschain_ce;
zend_class_entry *stub_issue2505extended_ce;
zend_class_entry *stub_issue2522_ce;
zend_class_entry *stub_issue2533_ce;
zend_class_entry *stub_issue2537child_ce;
zend_class_entry *stub_issue2542_ce;
zend_class_entry *stub_issue2543_ce;
zend_class_entry *stub_issue2546_ce;
zend_class_entry *stub_issue2564_ce;
zend_class_entry *stub_issue2564padfactory_ce;
zend_class_entry *stub_issue2565_ce;
zend_class_entry *stub_issue2635_caller_ce;
zend_class_entry *stub_issue2635_impl_ce;
zend_class_entry *stub_issue2651_ce;
zend_class_entry *stub_issue2654_ce;
zend_class_entry *stub_issue2656_ce;
zend_class_entry *stub_issue2666_ce;
zend_class_entry *stub_issue2670_ce;
zend_class_entry *stub_issue2674_ce;
zend_class_entry *stub_issue2675_ce;
zend_class_entry *stub_issue2676_ce;
zend_class_entry *stub_issue2676operands_ce;
zend_class_entry *stub_issue2679_ce;
zend_class_entry *stub_issue2682_ce;
zend_class_entry *stub_issue2684_ce;
zend_class_entry *stub_issue2691_ce;
zend_class_entry *stub_issue2698_ce;
zend_class_entry *stub_issue2699_ce;
zend_class_entry *stub_issue2702_ce;
zend_class_entry *stub_issue2705_ce;
zend_class_entry *stub_issue2706_ce;
zend_class_entry *stub_issue2706keys_ce;
zend_class_entry *stub_issue2708_ce;
zend_class_entry *stub_issue2715_ce;
zend_class_entry *stub_issue2716_ce;
zend_class_entry *stub_issue2723_ce;
zend_class_entry *stub_issue2723magic_ce;
zend_class_entry *stub_issue2738_ce;
zend_class_entry *stub_issue2739_ce;
zend_class_entry *stub_issue2744_ce;
zend_class_entry *stub_issue2746_ce;
zend_class_entry *stub_issue2747_ce;
zend_class_entry *stub_issue2761_accessors_ce;
zend_class_entry *stub_issue2761_collaborator_ce;
zend_class_entry *stub_issue2773_ce;
zend_class_entry *stub_issue2774_ce;
zend_class_entry *stub_issue2784_ce;
zend_class_entry *stub_issue2784child_ce;
zend_class_entry *stub_issue2784magic_ce;
zend_class_entry *stub_issue2785child_ce;
zend_class_entry *stub_issue2786_ce;
zend_class_entry *stub_issue2790_ce;
zend_class_entry *stub_issue2792_ce;
zend_class_entry *stub_issue2793_ce;
zend_class_entry *stub_issue2793functions_ce;
zend_class_entry *stub_issue2794_ce;
zend_class_entry *stub_issue2794escapes_ce;
zend_class_entry *stub_issue2795_ce;
zend_class_entry *stub_issue2796_ce;
zend_class_entry *stub_issue2797_ce;
zend_class_entry *stub_issue2798_ce;
zend_class_entry *stub_issue2799arrayobject_ce;
zend_class_entry *stub_issue2799child_ce;
zend_class_entry *stub_issue2799exception_ce;
zend_class_entry *stub_issue2799multiline_ce;
zend_class_entry *stub_issue2800_ce;
zend_class_entry *stub_issue2803_ce;
zend_class_entry *stub_issue2803props_ce;
zend_class_entry *stub_issue2804_ce;
zend_class_entry *stub_issue2805_ce;
zend_class_entry *stub_issue2805request_ce;
zend_class_entry *stub_issue2808_ce;
zend_class_entry *stub_issue2808counter_ce;
zend_class_entry *stub_issue2824_ce;
zend_class_entry *stub_issue2824callbacks_ce;
zend_class_entry *stub_issue2824child_ce;
zend_class_entry *stub_issue2824ctor_ce;
zend_class_entry *stub_issue2824renamed_ce;
zend_class_entry *stub_issue2825_ce;
zend_class_entry *stub_issue2826_ce;
zend_class_entry *stub_issue2831_ce;
zend_class_entry *stub_issue2831child_ce;
zend_class_entry *stub_issue2832_ce;
zend_class_entry *stub_issue2832base_ce;
zend_class_entry *stub_issue2839_ce;
zend_class_entry *stub_issue2839pair_ce;
zend_class_entry *stub_issue2869_ce;
zend_class_entry *stub_issue2869connection_ce;
zend_class_entry *stub_issue2869directory_ce;
zend_class_entry *stub_issue2890_ce;
zend_class_entry *stub_issue2892_ce;
zend_class_entry *stub_issue2921_ce;
zend_class_entry *stub_issue2921locals_ce;
zend_class_entry *stub_issue2924_ce;
zend_class_entry *stub_issue609_ce;
zend_class_entry *stub_issue609binding_ce;
zend_class_entry *stub_issue609holder_ce;
zend_class_entry *stub_issue609lifetime_ce;
zend_class_entry *stub_issue609loop_ce;
zend_class_entry *stub_issue609return_ce;
zend_class_entry *stub_issue663_ce;
zend_class_entry *stub_issue760_ce;
zend_class_entry *stub_issue808_ce;
zend_class_entry *stub_issue820_ce;
zend_class_entry *stub_issue822_ce;
zend_class_entry *stub_issue882_ce;
zend_class_entry *stub_issue887_ce;
zend_class_entry *stub_issue893_ce;
zend_class_entry *stub_issue914_ce;
zend_class_entry *stub_issue941child_ce;
zend_class_entry *stub_issue941seconduser_ce;
zend_class_entry *stub_issue941user_ce;
zend_class_entry *stub_issues_ce;
zend_class_entry *stub_json_ce;
zend_class_entry *stub_logical_ce;
zend_class_entry *stub_mcall_caller_ce;
zend_class_entry *stub_mcall_ce;
zend_class_entry *stub_mcallchained_ce;
zend_class_entry *stub_mcalldynamic_ce;
zend_class_entry *stub_mcallinternal_ce;
zend_class_entry *stub_methodabstract_ce;
zend_class_entry *stub_methodargs_ce;
zend_class_entry *stub_methodswithdefaultvalues_ce;
zend_class_entry *stub_multidimarray_ce;
zend_class_entry *stub_namespaces_a_b_sub_ce;
zend_class_entry *stub_namespaces_classentry_ce;
zend_class_entry *stub_nativearray_ce;
zend_class_entry *stub_oo_abstractclass_ce;
zend_class_entry *stub_oo_ce;
zend_class_entry *stub_oo_concretestatic_ce;
zend_class_entry *stub_oo_constantsinterface_ce;
zend_class_entry *stub_oo_deprecatedmethods_ce;
zend_class_entry *stub_oo_dynamicprop_ce;
zend_class_entry *stub_oo_extend_db_query_placeholder_exception_ce;
zend_class_entry *stub_oo_extend_spl_arrayobject_ce;
zend_class_entry *stub_oo_extend_spl_directoryiterator_ce;
zend_class_entry *stub_oo_extend_spl_doublylinkedlist_ce;
zend_class_entry *stub_oo_extend_spl_fileinfo_ce;
zend_class_entry *stub_oo_extend_spl_fileobject_ce;
zend_class_entry *stub_oo_extend_spl_filesystemiterator_ce;
zend_class_entry *stub_oo_extend_spl_fixedarray_ce;
zend_class_entry *stub_oo_extend_spl_globiterator_ce;
zend_class_entry *stub_oo_extend_spl_heap_ce;
zend_class_entry *stub_oo_extend_spl_maxheap_ce;
zend_class_entry *stub_oo_extend_spl_minheap_ce;
zend_class_entry *stub_oo_extend_spl_priorityqueue_ce;
zend_class_entry *stub_oo_extend_spl_queue_ce;
zend_class_entry *stub_oo_extend_spl_recursivedirectoryiterator_ce;
zend_class_entry *stub_oo_extend_spl_stack_ce;
zend_class_entry *stub_oo_extend_spl_tempfileobject_ce;
zend_class_entry *stub_oo_extendpdoclass_ce;
zend_class_entry *stub_oo_ooconstruct_ce;
zend_class_entry *stub_oo_ooconstructparams_ce;
zend_class_entry *stub_oo_oodestruct_ce;
zend_class_entry *stub_oo_oodynamicb_ce;
zend_class_entry *stub_oo_oonativeimplements_ce;
zend_class_entry *stub_oo_oonoconstruct_ce;
zend_class_entry *stub_oo_ooparams_ce;
zend_class_entry *stub_oo_param_ce;
zend_class_entry *stub_oo_propertyaccess_ce;
zend_class_entry *stub_oo_scopes_abstractclass_ce;
zend_class_entry *stub_oo_scopes_abstractclassmagic_ce;
zend_class_entry *stub_oo_scopes_privatescopetester_ce;
zend_class_entry *stub_openssl_ce;
zend_class_entry *stub_operator_ce;
zend_class_entry *stub_optimizers_acos_ce;
zend_class_entry *stub_optimizers_arraymerge_ce;
zend_class_entry *stub_optimizers_asin_ce;
zend_class_entry *stub_optimizers_cos_ce;
zend_class_entry *stub_optimizers_createarray_ce;
zend_class_entry *stub_optimizers_isscalar_ce;
zend_class_entry *stub_optimizers_ldexp_ce;
zend_class_entry *stub_optimizers_sin_ce;
zend_class_entry *stub_optimizers_sqrt_ce;
zend_class_entry *stub_optimizers_strreplace_ce;
zend_class_entry *stub_optimizers_substr_ce;
zend_class_entry *stub_optimizers_tan_ce;
zend_class_entry *stub_pdostatement_ce;
zend_class_entry *stub_pregmatch_ce;
zend_class_entry *stub_properties_app_ce;
zend_class_entry *stub_properties_extendspublicproperties_ce;
zend_class_entry *stub_properties_getobjectvars_ce;
zend_class_entry *stub_properties_nestedproperty_ce;
zend_class_entry *stub_properties_nestedpropertytarget_ce;
zend_class_entry *stub_properties_privateproperties_ce;
zend_class_entry *stub_properties_propertyarray_ce;
zend_class_entry *stub_properties_propertyupdate_ce;
zend_class_entry *stub_properties_protectedproperties_ce;
zend_class_entry *stub_properties_readonlyproperties_ce;
zend_class_entry *stub_properties_staticprivateproperties_ce;
zend_class_entry *stub_properties_staticpropertyarray_ce;
zend_class_entry *stub_properties_staticprotectedproperties_ce;
zend_class_entry *stub_properties_staticpublicproperties_ce;
zend_class_entry *stub_properties_typedproperties_ce;
zend_class_entry *stub_propertycachechild_ce;
zend_class_entry *stub_propertycachemagic_ce;
zend_class_entry *stub_quantum_ce;
zend_class_entry *stub_range_ce;
zend_class_entry *stub_references_ce;
zend_class_entry *stub_reflection_ce;
zend_class_entry *stub_regexdna_ce;
zend_class_entry *stub_requires_ce;
zend_class_entry *stub_requires_external3_ce;
zend_class_entry *stub_resourcetest_ce;
zend_class_entry *stub_returns_ce;
zend_class_entry *stub_router_ce;
zend_class_entry *stub_router_exception_ce;
zend_class_entry *stub_router_route_ce;
zend_class_entry *stub_scall_ce;
zend_class_entry *stub_scalldynamic_ce;
zend_class_entry *stub_scallexternal_ce;
zend_class_entry *stub_scalllateconstruct_ce;
zend_class_entry *stub_scope_ce;
zend_class_entry *stub_sort_ce;
zend_class_entry *stub_spectralnorm_ce;
zend_class_entry *stub_spl_ce;
zend_class_entry *stub_spropertyaccess_ce;
zend_class_entry *stub_statements_ce;
zend_class_entry *stub_strings_ce;
zend_class_entry *stub_stubs_ce;
zend_class_entry *stub_ternary_ce;
zend_class_entry *stub_traits_counteruser_ce;
zend_class_entry *stub_trytest_ce;
zend_class_entry *stub_typehinting_testabstract_ce;
zend_class_entry *stub_typeinstances_ce;
zend_class_entry *stub_typeoff_ce;
zend_class_entry *stub_types_maybe_ce;
zend_class_entry *stub_types_mixedtype_ce;
zend_class_entry *stub_types_obj_ce;
zend_class_entry *stub_types_unionparams_ce;
zend_class_entry *stub_types_unions_ce;
zend_class_entry *stub_unknownclass_ce;
zend_class_entry *stub_unreachableloop_ce;
zend_class_entry *stub_unsettest_ce;
zend_class_entry *stub_unspacedminus_ce;
zend_class_entry *stub_usetest_ce;
zend_class_entry *stub_variadic_ce;
zend_class_entry *stub_vars_ce;

ZEND_DECLARE_MODULE_GLOBALS(stub)

PHP_INI_BEGIN()
	STD_PHP_INI_BOOLEAN("stub.db.my_setting_1", "0", PHP_INI_ALL, OnUpdateBool, db.my_setting_1, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.db.my_setting_2", "100", PHP_INI_ALL, OnUpdateLong, db.my_setting_2, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.db.my_setting_3", "7.5", PHP_INI_ALL, OnUpdateReal, db.my_setting_3, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.orm.cache_level", "3", PHP_INI_ALL, OnUpdateLong, orm.cache_level, zend_stub_globals, stub_globals)
	STD_PHP_INI_BOOLEAN("stub.orm.cache_enable", "1", PHP_INI_ALL, OnUpdateBool, orm.cache_enable, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.orm.cache_prefix", "prefix-string-", PHP_INI_ALL, OnUpdateString, orm.cache_prefix, zend_stub_globals, stub_globals)
	STD_PHP_INI_BOOLEAN("extension.test_ini_variable", "1", PHP_INI_ALL, OnUpdateBool, extension.test_ini_variable, zend_stub_globals, stub_globals)
	STD_PHP_INI_BOOLEAN("ini-entry.my_setting_1", "1", PHP_INI_ALL, OnUpdateBool, my_setting_1, zend_stub_globals, stub_globals)
	STD_PHP_INI_BOOLEAN("stub.test_setting_1", "1", PHP_INI_ALL, OnUpdateBool, test_setting_1, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.my_setting_2", "10", PHP_INI_ALL, OnUpdateLong, my_setting_2, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.my_setting_3", "15.2", PHP_INI_ALL, OnUpdateReal, my_setting_3, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.my_setting_4", "A", PHP_INI_ALL, zephir_OnUpdateChar, my_setting_4, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.my_setting_5", "custom_value", PHP_INI_ALL, OnUpdateString, my_setting_5, zend_stub_globals, stub_globals)
	STD_PHP_INI_ENTRY("stub.my_setting_6", "64", PHP_INI_ALL, OnUpdateLongGEZero, my_setting_6, zend_stub_globals, stub_globals)
	STD_PHP_INI_BOOLEAN("stub.module_setting", "1", PHP_INI_ALL, OnUpdateBool, module_setting, zend_stub_globals, stub_globals)
PHP_INI_END()

static PHP_MINIT_FUNCTION(stub)
{
	REGISTER_INI_ENTRIES();
	zephir_module_init();
	ZEPHIR_INIT(Stub_TestInterface);
	ZEPHIR_INIT(Stub_Issue2635_Inner);
	ZEPHIR_INIT(Stub_Issue2165_IssueExtendInterface);
	ZEPHIR_INIT(Stub_Issue2635_Outer);
	ZEPHIR_INIT(Stub_Interfaces_InterfaceInt);
	ZEPHIR_INIT(Stub_Interfaces_InterfaceIntSignature);
	ZEPHIR_INIT(Stub_Issue1824Interface);
	ZEPHIR_INIT(Stub_Issue2165_IssueInterface);
	ZEPHIR_INIT(Stub_Issue609ReturnInterface);
	ZEPHIR_INIT(Stub_MethodInterface);
	ZEPHIR_INIT(Stub_OoImpl_ZBeginning);
	ZEPHIR_INIT(Stub_Oo_Scopes_ScopeTesterInterface);
	ZEPHIR_INIT(Stub_Attributes_Contract);
	ZEPHIR_INIT(Stub_Attributes_Counter);
	ZEPHIR_INIT(Stub_DiInterface);
	ZEPHIR_INIT(Stub_ExtendedInterface);
	ZEPHIR_INIT(Stub_Integration_Psr_Http_Message_MessageInterfaceEx);
	ZEPHIR_INIT(Stub_Interfaces_InterfaceStaticMethod);
	ZEPHIR_INIT(Stub_Issue1824Trait);
	ZEPHIR_INIT(Stub_Issue2796Trait);
	ZEPHIR_INIT(Stub_Issue609ReturnTrait);
	ZEPHIR_INIT(Stub_Issue822Trait);
	ZEPHIR_INIT(Stub_Issue941Trait);
	ZEPHIR_INIT(Stub_OoImpl_ABeginning);
	ZEPHIR_INIT(Stub_Traits_Counter);
	ZEPHIR_INIT(Stub_Traits_Nameable);
	ZEPHIR_INIT(Stub_Invokes_AbstractProtected);
	ZEPHIR_INIT(Stub_Oo_Extend_Exception);
	ZEPHIR_INIT(Stub_Issue2784Base);
	ZEPHIR_INIT(Stub_Issue2824Pair);
	ZEPHIR_INIT(Stub_Oo_Extend_Db_Exception);
	ZEPHIR_INIT(Stub_ScallParent);
	ZEPHIR_INIT(Stub_Bench);
	ZEPHIR_INIT(Stub_ConstantsParent);
	ZEPHIR_INIT(Stub_Globals_Session_Base);
	ZEPHIR_INIT(Stub_Invokes_AbstractInvoker);
	ZEPHIR_INIT(Stub_Invokes_AbstractInvokerComplex);
	ZEPHIR_INIT(Stub_Issue1628Abstract);
	ZEPHIR_INIT(Stub_Issue1824Base);
	ZEPHIR_INIT(Stub_Issue2275Base);
	ZEPHIR_INIT(Stub_Issue2324);
	ZEPHIR_INIT(Stub_Issue2505);
	ZEPHIR_INIT(Stub_Issue2537);
	ZEPHIR_INIT(Stub_Issue2635_Base);
	ZEPHIR_INIT(Stub_Issue2723Base);
	ZEPHIR_INIT(Stub_Issue2785);
	ZEPHIR_INIT(Stub_Issue2799);
	ZEPHIR_INIT(Stub_Issue2831Base);
	ZEPHIR_INIT(Stub_Issue941);
	ZEPHIR_INIT(Stub_Oo_AbstractStatic);
	ZEPHIR_INIT(Stub_Oo_Extend_Db_Query_Exception);
	ZEPHIR_INIT(Stub_Oo_OoDynamicA);
	ZEPHIR_INIT(Stub_Oo_Scopes_HasPrivateMethod);
	ZEPHIR_INIT(Stub_Properties_PublicProperties);
	ZEPHIR_INIT(Stub_PropertyCache);
	ZEPHIR_INIT(Stub_Args_Single_Integer);
	ZEPHIR_INIT(Stub_Args_Single_Str);
	ZEPHIR_INIT(Stub_Args_Single_StrMixed);
	ZEPHIR_INIT(Stub_Arithmetic);
	ZEPHIR_INIT(Stub_ArrayAccessArr);
	ZEPHIR_INIT(Stub_ArrayAccessObj);
	ZEPHIR_INIT(Stub_ArrayAccessProperty);
	ZEPHIR_INIT(Stub_ArrayAccessTest);
	ZEPHIR_INIT(Stub_ArrayIsset);
	ZEPHIR_INIT(Stub_ArrayIterator);
	ZEPHIR_INIT(Stub_ArrayIteratorTest);
	ZEPHIR_INIT(Stub_ArrayManipulation);
	ZEPHIR_INIT(Stub_ArrayObject);
	ZEPHIR_INIT(Stub_ArrayRead);
	ZEPHIR_INIT(Stub_ArraySearch);
	ZEPHIR_INIT(Stub_ArrayWrite);
	ZEPHIR_INIT(Stub_Assign);
	ZEPHIR_INIT(Stub_Attributes_CounterUser);
	ZEPHIR_INIT(Stub_Attributes_Demo);
	ZEPHIR_INIT(Stub_Attributes_Marker);
	ZEPHIR_INIT(Stub_Attributes_Tools);
	ZEPHIR_INIT(Stub_Bench_Foo);
	ZEPHIR_INIT(Stub_Bench_SiteChild);
	ZEPHIR_INIT(Stub_Bitwise);
	ZEPHIR_INIT(Stub_BranchPrediction);
	ZEPHIR_INIT(Stub_BufferOps);
	ZEPHIR_INIT(Stub_BuiltIn_ArrayMethods);
	ZEPHIR_INIT(Stub_BuiltIn_CharMethods);
	ZEPHIR_INIT(Stub_BuiltIn_IntMethods);
	ZEPHIR_INIT(Stub_BuiltIn_StringMethods);
	ZEPHIR_INIT(Stub_Cast);
	ZEPHIR_INIT(Stub_Cblock);
	ZEPHIR_INIT(Stub_Chars);
	ZEPHIR_INIT(Stub_Closures);
	ZEPHIR_INIT(Stub_Compare);
	ZEPHIR_INIT(Stub_Concat);
	ZEPHIR_INIT(Stub_ConstantParameterDefault);
	ZEPHIR_INIT(Stub_Constants);
	ZEPHIR_INIT(Stub_ConstantsInterface);
	ZEPHIR_INIT(Stub_ConstantsInterfaceA);
	ZEPHIR_INIT(Stub_ConstantsInterfaceB);
	ZEPHIR_INIT(Stub_Constructors_Issue1803);
	ZEPHIR_INIT(Stub_DeclareTest);
	ZEPHIR_INIT(Stub_Destructure);
	ZEPHIR_INIT(Stub_Echoes);
	ZEPHIR_INIT(Stub_EmptyTest);
	ZEPHIR_INIT(Stub_EvalTest);
	ZEPHIR_INIT(Stub_Exception);
	ZEPHIR_INIT(Stub_Exceptions);
	ZEPHIR_INIT(Stub_Exists);
	ZEPHIR_INIT(Stub_ExitDie);
	ZEPHIR_INIT(Stub_Factorial);
	ZEPHIR_INIT(Stub_Fannkuch);
	ZEPHIR_INIT(Stub_Fasta);
	ZEPHIR_INIT(Stub_Fcall);
	ZEPHIR_INIT(Stub_FetchTest);
	ZEPHIR_INIT(Stub_Fibonnaci);
	ZEPHIR_INIT(Stub_Flow);
	ZEPHIR_INIT(Stub_Flow_SwitchFlow);
	ZEPHIR_INIT(Stub_FortyTwo);
	ZEPHIR_INIT(Stub_FunctionExists);
	ZEPHIR_INIT(Stub_Functional);
	ZEPHIR_INIT(Stub_Functions);
	ZEPHIR_INIT(Stub_Generators);
	ZEPHIR_INIT(Stub_Geometry);
	ZEPHIR_INIT(Stub_Globals);
	ZEPHIR_INIT(Stub_Globals_Env);
	ZEPHIR_INIT(Stub_Globals_Post);
	ZEPHIR_INIT(Stub_Globals_Server);
	ZEPHIR_INIT(Stub_Globals_ServerRequestFactory);
	ZEPHIR_INIT(Stub_Globals_Session_Child);
	ZEPHIR_INIT(Stub_Instance);
	ZEPHIR_INIT(Stub_Instanceoff);
	ZEPHIR_INIT(Stub_Integration_Psr_ExtendExternal);
	ZEPHIR_INIT(Stub_Interfaces_ImplementInt);
	ZEPHIR_INIT(Stub_Interfaces_ImplementInterface);
	ZEPHIR_INIT(Stub_InternalClasses);
	ZEPHIR_INIT(Stub_InternalInterfaces);
	ZEPHIR_INIT(Stub_Invoke);
	ZEPHIR_INIT(Stub_Invokes_InvokeProtected);
	ZEPHIR_INIT(Stub_Invokes_InvokeProtectedComplex);
	ZEPHIR_INIT(Stub_IssetTest);
	ZEPHIR_INIT(Stub_Issue1097);
	ZEPHIR_INIT(Stub_Issue1134);
	ZEPHIR_INIT(Stub_Issue1404);
	ZEPHIR_INIT(Stub_Issue1521);
	ZEPHIR_INIT(Stub_Issue1628);
	ZEPHIR_INIT(Stub_Issue1629);
	ZEPHIR_INIT(Stub_Issue1634);
	ZEPHIR_INIT(Stub_Issue1704);
	ZEPHIR_INIT(Stub_Issue1706);
	ZEPHIR_INIT(Stub_Issue1790);
	ZEPHIR_INIT(Stub_Issue1824);
	ZEPHIR_INIT(Stub_Issue1824Assign);
	ZEPHIR_INIT(Stub_Issue1824Defaults);
	ZEPHIR_INIT(Stub_Issue1824Related);
	ZEPHIR_INIT(Stub_Issue2030);
	ZEPHIR_INIT(Stub_Issue2061);
	ZEPHIR_INIT(Stub_Issue2063);
	ZEPHIR_INIT(Stub_Issue2165_Issue);
	ZEPHIR_INIT(Stub_Issue2167);
	ZEPHIR_INIT(Stub_Issue2275);
	ZEPHIR_INIT(Stub_Issue2324Extended);
	ZEPHIR_INIT(Stub_Issue2385);
	ZEPHIR_INIT(Stub_Issue2394);
	ZEPHIR_INIT(Stub_Issue2409);
	ZEPHIR_INIT(Stub_Issue2428);
	ZEPHIR_INIT(Stub_Issue2469);
	ZEPHIR_INIT(Stub_Issue2505CrossChain);
	ZEPHIR_INIT(Stub_Issue2505Extended);
	ZEPHIR_INIT(Stub_Issue2522);
	ZEPHIR_INIT(Stub_Issue2533);
	ZEPHIR_INIT(Stub_Issue2537Child);
	ZEPHIR_INIT(Stub_Issue2542);
	ZEPHIR_INIT(Stub_Issue2543);
	ZEPHIR_INIT(Stub_Issue2546);
	ZEPHIR_INIT(Stub_Issue2564);
	ZEPHIR_INIT(Stub_Issue2564PadFactory);
	ZEPHIR_INIT(Stub_Issue2565);
	ZEPHIR_INIT(Stub_Issue2635_Caller);
	ZEPHIR_INIT(Stub_Issue2635_Impl);
	ZEPHIR_INIT(Stub_Issue2651);
	ZEPHIR_INIT(Stub_Issue2654);
	ZEPHIR_INIT(Stub_Issue2656);
	ZEPHIR_INIT(Stub_Issue2666);
	ZEPHIR_INIT(Stub_Issue2670);
	ZEPHIR_INIT(Stub_Issue2674);
	ZEPHIR_INIT(Stub_Issue2675);
	ZEPHIR_INIT(Stub_Issue2676);
	ZEPHIR_INIT(Stub_Issue2676Operands);
	ZEPHIR_INIT(Stub_Issue2679);
	ZEPHIR_INIT(Stub_Issue2682);
	ZEPHIR_INIT(Stub_Issue2684);
	ZEPHIR_INIT(Stub_Issue2691);
	ZEPHIR_INIT(Stub_Issue2698);
	ZEPHIR_INIT(Stub_Issue2699);
	ZEPHIR_INIT(Stub_Issue2702);
	ZEPHIR_INIT(Stub_Issue2705);
	ZEPHIR_INIT(Stub_Issue2706);
	ZEPHIR_INIT(Stub_Issue2706Keys);
	ZEPHIR_INIT(Stub_Issue2708);
	ZEPHIR_INIT(Stub_Issue2715);
	ZEPHIR_INIT(Stub_Issue2716);
	ZEPHIR_INIT(Stub_Issue2723);
	ZEPHIR_INIT(Stub_Issue2723Magic);
	ZEPHIR_INIT(Stub_Issue2738);
	ZEPHIR_INIT(Stub_Issue2739);
	ZEPHIR_INIT(Stub_Issue2744);
	ZEPHIR_INIT(Stub_Issue2746);
	ZEPHIR_INIT(Stub_Issue2747);
	ZEPHIR_INIT(Stub_Issue2761_Accessors);
	ZEPHIR_INIT(Stub_Issue2761_Collaborator);
	ZEPHIR_INIT(Stub_Issue2773);
	ZEPHIR_INIT(Stub_Issue2774);
	ZEPHIR_INIT(Stub_Issue2784);
	ZEPHIR_INIT(Stub_Issue2784Child);
	ZEPHIR_INIT(Stub_Issue2784Magic);
	ZEPHIR_INIT(Stub_Issue2785Child);
	ZEPHIR_INIT(Stub_Issue2786);
	ZEPHIR_INIT(Stub_Issue2790);
	ZEPHIR_INIT(Stub_Issue2792);
	ZEPHIR_INIT(Stub_Issue2793);
	ZEPHIR_INIT(Stub_Issue2793Functions);
	ZEPHIR_INIT(Stub_Issue2794);
	ZEPHIR_INIT(Stub_Issue2794Escapes);
	ZEPHIR_INIT(Stub_Issue2795);
	ZEPHIR_INIT(Stub_Issue2796);
	ZEPHIR_INIT(Stub_Issue2797);
	ZEPHIR_INIT(Stub_Issue2798);
	ZEPHIR_INIT(Stub_Issue2799ArrayObject);
	ZEPHIR_INIT(Stub_Issue2799Child);
	ZEPHIR_INIT(Stub_Issue2799Exception);
	ZEPHIR_INIT(Stub_Issue2799Multiline);
	ZEPHIR_INIT(Stub_Issue2800);
	ZEPHIR_INIT(Stub_Issue2803);
	ZEPHIR_INIT(Stub_Issue2803Props);
	ZEPHIR_INIT(Stub_Issue2804);
	ZEPHIR_INIT(Stub_Issue2805);
	ZEPHIR_INIT(Stub_Issue2805Request);
	ZEPHIR_INIT(Stub_Issue2808);
	ZEPHIR_INIT(Stub_Issue2808Counter);
	ZEPHIR_INIT(Stub_Issue2824);
	ZEPHIR_INIT(Stub_Issue2824Callbacks);
	ZEPHIR_INIT(Stub_Issue2824Child);
	ZEPHIR_INIT(Stub_Issue2824Ctor);
	ZEPHIR_INIT(Stub_Issue2824Renamed);
	ZEPHIR_INIT(Stub_Issue2825);
	ZEPHIR_INIT(Stub_Issue2826);
	ZEPHIR_INIT(Stub_Issue2831);
	ZEPHIR_INIT(Stub_Issue2831Child);
	ZEPHIR_INIT(Stub_Issue2832);
	ZEPHIR_INIT(Stub_Issue2832Base);
	ZEPHIR_INIT(Stub_Issue2839);
	ZEPHIR_INIT(Stub_Issue2839Pair);
	ZEPHIR_INIT(Stub_Issue2869);
	ZEPHIR_INIT(Stub_Issue2869Connection);
	ZEPHIR_INIT(Stub_Issue2869Directory);
	ZEPHIR_INIT(Stub_Issue2890);
	ZEPHIR_INIT(Stub_Issue2892);
	ZEPHIR_INIT(Stub_Issue2921);
	ZEPHIR_INIT(Stub_Issue2921Locals);
	ZEPHIR_INIT(Stub_Issue2924);
	ZEPHIR_INIT(Stub_Issue609);
	ZEPHIR_INIT(Stub_Issue609Binding);
	ZEPHIR_INIT(Stub_Issue609Holder);
	ZEPHIR_INIT(Stub_Issue609Lifetime);
	ZEPHIR_INIT(Stub_Issue609Loop);
	ZEPHIR_INIT(Stub_Issue609Return);
	ZEPHIR_INIT(Stub_Issue663);
	ZEPHIR_INIT(Stub_Issue760);
	ZEPHIR_INIT(Stub_Issue808);
	ZEPHIR_INIT(Stub_Issue820);
	ZEPHIR_INIT(Stub_Issue822);
	ZEPHIR_INIT(Stub_Issue882);
	ZEPHIR_INIT(Stub_Issue887);
	ZEPHIR_INIT(Stub_Issue893);
	ZEPHIR_INIT(Stub_Issue914);
	ZEPHIR_INIT(Stub_Issue941Child);
	ZEPHIR_INIT(Stub_Issue941SecondUser);
	ZEPHIR_INIT(Stub_Issue941User);
	ZEPHIR_INIT(Stub_Issues);
	ZEPHIR_INIT(Stub_Json);
	ZEPHIR_INIT(Stub_Logical);
	ZEPHIR_INIT(Stub_Mcall);
	ZEPHIR_INIT(Stub_McallChained);
	ZEPHIR_INIT(Stub_McallDynamic);
	ZEPHIR_INIT(Stub_McallInternal);
	ZEPHIR_INIT(Stub_Mcall_Caller);
	ZEPHIR_INIT(Stub_MethodAbstract);
	ZEPHIR_INIT(Stub_MethodArgs);
	ZEPHIR_INIT(Stub_MethodsWithDefaultValues);
	ZEPHIR_INIT(Stub_MultiDimArray);
	ZEPHIR_INIT(Stub_Namespaces_A_B_Sub);
	ZEPHIR_INIT(Stub_Namespaces_ClassEntry);
	ZEPHIR_INIT(Stub_NativeArray);
	ZEPHIR_INIT(Stub_Oo);
	ZEPHIR_INIT(Stub_Oo_AbstractClass);
	ZEPHIR_INIT(Stub_Oo_ConcreteStatic);
	ZEPHIR_INIT(Stub_Oo_ConstantsInterface);
	ZEPHIR_INIT(Stub_Oo_DeprecatedMethods);
	ZEPHIR_INIT(Stub_Oo_DynamicProp);
	ZEPHIR_INIT(Stub_Oo_ExtendPdoClass);
	ZEPHIR_INIT(Stub_Oo_Extend_Db_Query_Placeholder_Exception);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_ArrayObject);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_DirectoryIterator);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_DoublyLinkedList);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_FileInfo);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_FileObject);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_FilesystemIterator);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_FixedArray);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_GlobIterator);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_Heap);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_MaxHeap);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_MinHeap);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_PriorityQueue);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_Queue);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_RecursiveDirectoryIterator);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_Stack);
	ZEPHIR_INIT(Stub_Oo_Extend_Spl_TempFileObject);
	ZEPHIR_INIT(Stub_Oo_OoConstruct);
	ZEPHIR_INIT(Stub_Oo_OoConstructParams);
	ZEPHIR_INIT(Stub_Oo_OoDestruct);
	ZEPHIR_INIT(Stub_Oo_OoDynamicB);
	ZEPHIR_INIT(Stub_Oo_OoNativeImplements);
	ZEPHIR_INIT(Stub_Oo_OoNoConstruct);
	ZEPHIR_INIT(Stub_Oo_OoParams);
	ZEPHIR_INIT(Stub_Oo_Param);
	ZEPHIR_INIT(Stub_Oo_PropertyAccess);
	ZEPHIR_INIT(Stub_Oo_Scopes_AbstractClass);
	ZEPHIR_INIT(Stub_Oo_Scopes_AbstractClassMagic);
	ZEPHIR_INIT(Stub_Oo_Scopes_PrivateScopeTester);
	ZEPHIR_INIT(Stub_Openssl);
	ZEPHIR_INIT(Stub_Operator);
	ZEPHIR_INIT(Stub_Optimizers_ACos);
	ZEPHIR_INIT(Stub_Optimizers_ASin);
	ZEPHIR_INIT(Stub_Optimizers_ArrayMerge);
	ZEPHIR_INIT(Stub_Optimizers_Cos);
	ZEPHIR_INIT(Stub_Optimizers_CreateArray);
	ZEPHIR_INIT(Stub_Optimizers_IsScalar);
	ZEPHIR_INIT(Stub_Optimizers_Ldexp);
	ZEPHIR_INIT(Stub_Optimizers_Sin);
	ZEPHIR_INIT(Stub_Optimizers_Sqrt);
	ZEPHIR_INIT(Stub_Optimizers_StrReplace);
	ZEPHIR_INIT(Stub_Optimizers_Substr);
	ZEPHIR_INIT(Stub_Optimizers_Tan);
	ZEPHIR_INIT(Stub_PdoStatement);
	ZEPHIR_INIT(Stub_Pregmatch);
	ZEPHIR_INIT(Stub_Properties_App);
	ZEPHIR_INIT(Stub_Properties_ExtendsPublicProperties);
	ZEPHIR_INIT(Stub_Properties_GetObjectVars);
	ZEPHIR_INIT(Stub_Properties_NestedProperty);
	ZEPHIR_INIT(Stub_Properties_NestedPropertyTarget);
	ZEPHIR_INIT(Stub_Properties_PrivateProperties);
	ZEPHIR_INIT(Stub_Properties_PropertyArray);
	ZEPHIR_INIT(Stub_Properties_PropertyUpdate);
	ZEPHIR_INIT(Stub_Properties_ProtectedProperties);
	ZEPHIR_INIT(Stub_Properties_ReadonlyProperties);
	ZEPHIR_INIT(Stub_Properties_StaticPrivateProperties);
	ZEPHIR_INIT(Stub_Properties_StaticPropertyArray);
	ZEPHIR_INIT(Stub_Properties_StaticProtectedProperties);
	ZEPHIR_INIT(Stub_Properties_StaticPublicProperties);
	ZEPHIR_INIT(Stub_Properties_TypedProperties);
	ZEPHIR_INIT(Stub_PropertyCacheChild);
	ZEPHIR_INIT(Stub_PropertyCacheMagic);
	ZEPHIR_INIT(Stub_Quantum);
	ZEPHIR_INIT(Stub_Range);
	ZEPHIR_INIT(Stub_References);
	ZEPHIR_INIT(Stub_Reflection);
	ZEPHIR_INIT(Stub_RegexDNA);
	ZEPHIR_INIT(Stub_Requires);
	ZEPHIR_INIT(Stub_Requires_External3);
	ZEPHIR_INIT(Stub_ResourceTest);
	ZEPHIR_INIT(Stub_Returns);
	ZEPHIR_INIT(Stub_Router);
	ZEPHIR_INIT(Stub_Router_Exception);
	ZEPHIR_INIT(Stub_Router_Route);
	ZEPHIR_INIT(Stub_SPropertyAccess);
	ZEPHIR_INIT(Stub_Scall);
	ZEPHIR_INIT(Stub_ScallDynamic);
	ZEPHIR_INIT(Stub_ScallExternal);
	ZEPHIR_INIT(Stub_ScallLateConstruct);
	ZEPHIR_INIT(Stub_Scope);
	ZEPHIR_INIT(Stub_Sort);
	ZEPHIR_INIT(Stub_SpectralNorm);
	ZEPHIR_INIT(Stub_Spl);
	ZEPHIR_INIT(Stub_Statements);
	ZEPHIR_INIT(Stub_Strings);
	ZEPHIR_INIT(Stub_Stubs);
	ZEPHIR_INIT(Stub_Ternary);
	ZEPHIR_INIT(Stub_Traits_CounterUser);
	ZEPHIR_INIT(Stub_TryTest);
	ZEPHIR_INIT(Stub_TypeHinting_TestAbstract);
	ZEPHIR_INIT(Stub_TypeInstances);
	ZEPHIR_INIT(Stub_Typeoff);
	ZEPHIR_INIT(Stub_Types_MayBe);
	ZEPHIR_INIT(Stub_Types_MixedType);
	ZEPHIR_INIT(Stub_Types_Obj);
	ZEPHIR_INIT(Stub_Types_UnionParams);
	ZEPHIR_INIT(Stub_Types_Unions);
	ZEPHIR_INIT(Stub_UnknownClass);
	ZEPHIR_INIT(Stub_UnreachableLoop);
	ZEPHIR_INIT(Stub_Unsettest);
	ZEPHIR_INIT(Stub_UnspacedMinus);
	ZEPHIR_INIT(Stub_UseTest);
	ZEPHIR_INIT(Stub_Variadic);
	ZEPHIR_INIT(Stub_Vars);
	ZEPHIR_INIT(stub_0__closure);
	ZEPHIR_INIT(stub_100__closure);
	ZEPHIR_INIT(stub_101__closure);
	ZEPHIR_INIT(stub_102__closure);
	ZEPHIR_INIT(stub_103__closure);
	ZEPHIR_INIT(stub_104__closure);
	ZEPHIR_INIT(stub_105__closure);
	ZEPHIR_INIT(stub_106__closure);
	ZEPHIR_INIT(stub_107__closure);
	ZEPHIR_INIT(stub_108__closure);
	ZEPHIR_INIT(stub_109__closure);
	ZEPHIR_INIT(stub_10__closure);
	ZEPHIR_INIT(stub_110__closure);
	ZEPHIR_INIT(stub_111__closure);
	ZEPHIR_INIT(stub_112__closure);
	ZEPHIR_INIT(stub_113__closure);
	ZEPHIR_INIT(stub_114__closure);
	ZEPHIR_INIT(stub_115__closure);
	ZEPHIR_INIT(stub_116__closure);
	ZEPHIR_INIT(stub_11__closure);
	ZEPHIR_INIT(stub_12__closure);
	ZEPHIR_INIT(stub_13__closure);
	ZEPHIR_INIT(stub_14__closure);
	ZEPHIR_INIT(stub_15__closure);
	ZEPHIR_INIT(stub_16__closure);
	ZEPHIR_INIT(stub_17__closure);
	ZEPHIR_INIT(stub_18__closure);
	ZEPHIR_INIT(stub_19__closure);
	ZEPHIR_INIT(stub_1__closure);
	ZEPHIR_INIT(stub_20__closure);
	ZEPHIR_INIT(stub_21__closure);
	ZEPHIR_INIT(stub_22__closure);
	ZEPHIR_INIT(stub_23__closure);
	ZEPHIR_INIT(stub_24__closure);
	ZEPHIR_INIT(stub_25__closure);
	ZEPHIR_INIT(stub_26__closure);
	ZEPHIR_INIT(stub_27__closure);
	ZEPHIR_INIT(stub_28__closure);
	ZEPHIR_INIT(stub_29__closure);
	ZEPHIR_INIT(stub_2__closure);
	ZEPHIR_INIT(stub_30__closure);
	ZEPHIR_INIT(stub_31__closure);
	ZEPHIR_INIT(stub_32__closure);
	ZEPHIR_INIT(stub_33__closure);
	ZEPHIR_INIT(stub_34__closure);
	ZEPHIR_INIT(stub_35__closure);
	ZEPHIR_INIT(stub_36__closure);
	ZEPHIR_INIT(stub_37__closure);
	ZEPHIR_INIT(stub_38__closure);
	ZEPHIR_INIT(stub_39__closure);
	ZEPHIR_INIT(stub_3__closure);
	ZEPHIR_INIT(stub_40__closure);
	ZEPHIR_INIT(stub_41__closure);
	ZEPHIR_INIT(stub_42__closure);
	ZEPHIR_INIT(stub_43__closure);
	ZEPHIR_INIT(stub_44__closure);
	ZEPHIR_INIT(stub_45__closure);
	ZEPHIR_INIT(stub_46__closure);
	ZEPHIR_INIT(stub_47__closure);
	ZEPHIR_INIT(stub_48__closure);
	ZEPHIR_INIT(stub_49__closure);
	ZEPHIR_INIT(stub_4__closure);
	ZEPHIR_INIT(stub_50__closure);
	ZEPHIR_INIT(stub_51__closure);
	ZEPHIR_INIT(stub_52__closure);
	ZEPHIR_INIT(stub_53__closure);
	ZEPHIR_INIT(stub_54__closure);
	ZEPHIR_INIT(stub_55__closure);
	ZEPHIR_INIT(stub_56__closure);
	ZEPHIR_INIT(stub_57__closure);
	ZEPHIR_INIT(stub_58__closure);
	ZEPHIR_INIT(stub_59__closure);
	ZEPHIR_INIT(stub_5__closure);
	ZEPHIR_INIT(stub_60__closure);
	ZEPHIR_INIT(stub_61__closure);
	ZEPHIR_INIT(stub_62__closure);
	ZEPHIR_INIT(stub_63__closure);
	ZEPHIR_INIT(stub_64__closure);
	ZEPHIR_INIT(stub_65__closure);
	ZEPHIR_INIT(stub_66__closure);
	ZEPHIR_INIT(stub_67__closure);
	ZEPHIR_INIT(stub_68__closure);
	ZEPHIR_INIT(stub_69__closure);
	ZEPHIR_INIT(stub_6__closure);
	ZEPHIR_INIT(stub_70__closure);
	ZEPHIR_INIT(stub_71__closure);
	ZEPHIR_INIT(stub_72__closure);
	ZEPHIR_INIT(stub_73__closure);
	ZEPHIR_INIT(stub_74__closure);
	ZEPHIR_INIT(stub_75__closure);
	ZEPHIR_INIT(stub_76__closure);
	ZEPHIR_INIT(stub_77__closure);
	ZEPHIR_INIT(stub_78__closure);
	ZEPHIR_INIT(stub_79__closure);
	ZEPHIR_INIT(stub_7__closure);
	ZEPHIR_INIT(stub_80__closure);
	ZEPHIR_INIT(stub_81__closure);
	ZEPHIR_INIT(stub_82__closure);
	ZEPHIR_INIT(stub_83__closure);
	ZEPHIR_INIT(stub_84__closure);
	ZEPHIR_INIT(stub_85__closure);
	ZEPHIR_INIT(stub_86__closure);
	ZEPHIR_INIT(stub_87__closure);
	ZEPHIR_INIT(stub_88__closure);
	ZEPHIR_INIT(stub_89__closure);
	ZEPHIR_INIT(stub_8__closure);
	ZEPHIR_INIT(stub_90__closure);
	ZEPHIR_INIT(stub_91__closure);
	ZEPHIR_INIT(stub_92__closure);
	ZEPHIR_INIT(stub_93__closure);
	ZEPHIR_INIT(stub_94__closure);
	ZEPHIR_INIT(stub_95__closure);
	ZEPHIR_INIT(stub_96__closure);
	ZEPHIR_INIT(stub_97__closure);
	ZEPHIR_INIT(stub_98__closure);
	ZEPHIR_INIT(stub_99__closure);
	ZEPHIR_INIT(stub_9__closure);
	{
		zend_attribute *_za = zephir_add_function_attribute(SL("stub\\attributes\\tagged"), SL("Stub\\Attributes\\Marker"), 2);
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "on-a-function", sizeof("on-a-function") - 1);
		zephir_attribute_set_arg(_za, 0, NULL, 0, &_zc0);
		zval _zc1;
		ZVAL_LONG(&_zc1, 7);
		zephir_attribute_set_arg(_za, 1, SL("number"), &_zc1);
	}
	{
		zend_attribute *_za = zephir_add_function_parameter_attribute(SL("stub\\attributes\\tagged"), 0, SL("Stub\\Attributes\\Marker"), 1);
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "on-a-function-parameter", sizeof("on-a-function-parameter") - 1);
		zephir_attribute_set_arg(_za, 0, NULL, 0, &_zc0);
	}
	
	return SUCCESS;
}

static PHP_MSHUTDOWN_FUNCTION(stub)
{
#ifndef ZEPHIR_RELEASE
	
	zephir_deinitialize_memory();
#endif
	/**
	 * Both of these have to run in every build, release included.
	 *
	 * module_destructor() unregisters a module's INI entries for it only when
	 * the module has no MSHUTDOWN of its own, so declaring one takes over that
	 * duty; skipping it leaves zend_ini_entry records pointing into an
	 * unloaded extension. And the kernel installs process-wide hooks that
	 * point into this extension and must not outlive it.
	 */
	UNREGISTER_INI_ENTRIES();
	zephir_module_shutdown();
	return SUCCESS;
}

/**
 * Initialize globals on each request or each thread started
 */
static void php_zephir_init_globals(zend_stub_globals *stub_globals)
{
	stub_globals->initialized = 0;

	/* Cache Enabled */
	stub_globals->cache_enabled = 1;

	/* Recursive Lock */
	stub_globals->recursive_lock = 0;

	/* Static variables */
	stub_globals->static_variables = NULL;

	/* Static cache */
	memset(stub_globals->scache, '\0', sizeof(zephir_fcall_cache_entry*) * ZEPHIR_MAX_CACHE_SLOTS);

	/* Inline property cache (per-request reset defeats stale-ce/ABA reuse) */
	memset(stub_globals->pcache, '\0', sizeof(void*) * ZEPHIR_MAX_PROPERTY_CACHE_SLOTS * ZEPHIR_PROPERTY_CACHE_SLOT_SIZE);

	stub_globals->orm.ast_cache = NULL;
	stub_globals->my_setting_7 = NULL;
	
}

/**
 * Initialize globals only on each thread started
 */
static void php_zephir_init_module_globals(zend_stub_globals *stub_globals)
{
	/* No request yet: a call site's inline cache starts zeroed, so it never matches */
	stub_globals->request_number = 0;
	stub_globals->db.zephir_ini_my_setting_1 = NULL;
	stub_globals->db.zephir_ini_my_setting_2 = NULL;
	stub_globals->db.zephir_ini_my_setting_3 = NULL;
	stub_globals->orm.zephir_ini_cache_level = NULL;
	stub_globals->orm.zephir_ini_cache_enable = NULL;
	stub_globals->orm.zephir_owned_cache_prefix = NULL;
	stub_globals->orm.zephir_ini_cache_prefix = NULL;
	stub_globals->extension.zephir_ini_test_ini_variable = NULL;
	stub_globals->zephir_ini_my_setting_1 = NULL;
	stub_globals->zephir_ini_test_setting_1 = NULL;
	stub_globals->zephir_ini_my_setting_2 = NULL;
	stub_globals->zephir_ini_my_setting_3 = NULL;
	stub_globals->zephir_ini_my_setting_4 = NULL;
	stub_globals->zephir_owned_my_setting_5 = NULL;
	stub_globals->zephir_ini_my_setting_5 = NULL;
	stub_globals->zephir_ini_my_setting_6 = NULL;
}

void zephir_init_static_properties_Stub_Issue1629();
void zephir_init_static_properties_Stub_Issue1824();
void zephir_init_static_properties_Stub_Issue1824Assign();
void zephir_init_static_properties_Stub_Issue1824Related();
void zephir_init_static_properties_Stub_Issue2691();
void zephir_init_static_properties_Stub_Issue2705();
void zephir_init_static_properties_Stub_Issue2706();
void zephir_init_static_properties_Stub_Issue2706Keys();
void zephir_init_static_properties_Stub_Issue2747();
void zephir_init_static_properties_Stub_Issue2794();
void zephir_init_static_properties_Stub_Issue2794Escapes();
void zephir_init_static_properties_Stub_Issue2795();
void zephir_init_static_properties_Stub_Issue2797();
void zephir_init_static_properties_Stub_Issue2805();
void zephir_init_static_properties_Stub_Issue2890();
void zephir_init_static_properties_Stub_Issue2921();
void zephir_init_static_properties_Stub_Issue609();
void zephir_init_static_properties_Stub_Issue609Binding();
void zephir_init_static_properties_Stub_Issue609Lifetime();
void zephir_init_static_properties_Stub_Issue609Loop();
void zephir_init_static_properties_Stub_Properties_StaticPropertyArray();
void zephir_init_static_properties_Stub_SPropertyAccess();
static PHP_RINIT_FUNCTION(stub)
{
	zend_stub_globals *stub_globals_ptr;
	stub_globals_ptr = ZEPHIR_VGLOBAL;

	php_zephir_init_globals(stub_globals_ptr);
	stub_globals_ptr->request_number++;
	zephir_initialize_memory(stub_globals_ptr);

		zephir_init_static_properties_Stub_Issue1629();
		zephir_init_static_properties_Stub_Issue1824();
		zephir_init_static_properties_Stub_Issue1824Assign();
		zephir_init_static_properties_Stub_Issue1824Related();
		zephir_init_static_properties_Stub_Issue2691();
		zephir_init_static_properties_Stub_Issue2705();
		zephir_init_static_properties_Stub_Issue2706();
		zephir_init_static_properties_Stub_Issue2706Keys();
		zephir_init_static_properties_Stub_Issue2747();
		zephir_init_static_properties_Stub_Issue2794();
		zephir_init_static_properties_Stub_Issue2794Escapes();
		zephir_init_static_properties_Stub_Issue2795();
		zephir_init_static_properties_Stub_Issue2797();
		zephir_init_static_properties_Stub_Issue2805();
		zephir_init_static_properties_Stub_Issue2890();
		zephir_init_static_properties_Stub_Issue2921();
		zephir_init_static_properties_Stub_Issue609();
		zephir_init_static_properties_Stub_Issue609Binding();
		zephir_init_static_properties_Stub_Issue609Lifetime();
		zephir_init_static_properties_Stub_Issue609Loop();
		zephir_init_static_properties_Stub_Properties_StaticPropertyArray();
		zephir_init_static_properties_Stub_SPropertyAccess();
	
	return SUCCESS;
}

static PHP_RSHUTDOWN_FUNCTION(stub)
{
	zephir_globals_release_hash(&ZEPHIR_GLOBAL(orm).ast_cache);
	zephir_globals_release_hash(&ZEPHIR_GLOBAL(my_setting_7));
	zephir_deinitialize_memory();
	return SUCCESS;
}



static PHP_MINFO_FUNCTION(stub)
{
	php_info_print_box_start(0);
	php_printf("%s", PHP_STUB_DESCRIPTION);
	php_info_print_box_end();

	php_info_print_table_start();
	php_info_print_table_header(2, PHP_STUB_NAME, "enabled");
	php_info_print_table_row(2, "Author", PHP_STUB_AUTHOR);
	php_info_print_table_row(2, "Version", PHP_STUB_VERSION);
	php_info_print_table_row(2, "Build Date", __DATE__ " " __TIME__ );
	php_info_print_table_row(2, "Powered by Zephir", "Version " PHP_STUB_ZEPVERSION);
	php_info_print_table_end();
		php_info_print_table_start();
	php_info_print_table_header(2, "Test Extension support", "Value");
	php_info_print_table_row(2, "Lifecycle hooks", "PHP provides several lifecycle events, which extensions can use to perform common initialization or shutdown tasks.");
	php_info_print_table_row(2, "Static Analysis", "Test extensions&#039; compiler provides static analysis of the compiled code.");
	php_info_print_table_end();
	php_info_print_table_start();
	php_info_print_table_header(2, "Test variable", "Value");
	php_info_print_table_row(2, "Extension", "Installed");
	php_info_print_table_row(2, "NFR", "Contributions are welcome!");
	php_info_print_table_end();

	DISPLAY_INI_ENTRIES();
}

static PHP_GINIT_FUNCTION(stub)
{
#if defined(COMPILE_DL_STUB) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif

	php_zephir_init_globals(stub_globals);
	php_zephir_init_module_globals(stub_globals);
}

static PHP_GSHUTDOWN_FUNCTION(stub)
{
	zephir_globals_release_string(&stub_globals->orm.zephir_owned_cache_prefix);
	zephir_globals_release_string(&stub_globals->zephir_owned_my_setting_5);
}

PHP_FUNCTION(f_Stub_Attributes_tagged);
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_f_stub_attributes_tagged, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_FUNCTION(g_stub_zephir_global_method_test);
ZEND_BEGIN_ARG_INFO_EX(arginfo_g_stub_zephir_global_method_test, 0, 0, 1)
	ZEND_ARG_INFO(0, str)
ZEND_END_ARG_INFO()

PHP_FUNCTION(g_stub_zephir_global_method_with_type_casting);
ZEND_BEGIN_ARG_INFO_EX(arginfo_g_stub_zephir_global_method_with_type_casting, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, variable, stdClass, 0)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_zephir_namespaced_method_test);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_zephir_namespaced_method_test, 0, 0, 1)
	ZEND_ARG_INFO(0, str)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_test_call_relative_object_hint);
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_f_stub_test_call_relative_object_hint, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, a, Stub\\Oo\\PropertyAccess, 0)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_zephir_namespaced_method_with_type_casting);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_zephir_namespaced_method_with_type_casting, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, variable, stdClass, 0)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_test_call_object_hint);
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_f_stub_test_call_object_hint, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, a, Stub\\Oo\\PropertyAccess, 0)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue1824_defaults);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue1824_defaults, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "3")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, q, "PHP_VERSION_ID")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, n, IS_STRING, 0, "'in Stub\\\\issue1824_defaults'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue2275_check);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue2275_check, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_TYPE_INFO(0, b, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue2275_numbers);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue2275_numbers, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue2784_read);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue2784_read, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue2784_write);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue2784_write, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue2784_unset);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue2784_unset, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue2784_isset);
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_f_stub_issue2784_isset, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue2824_pair);
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_f_stub_issue2824_pair, 0, 2, IS_STRING, 0)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue2890_items);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue2890_items, 0, 0, 1)
	ZEND_ARG_INFO(0, subject)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue609_assign);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue609_assign, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_issue609_counter);
ZEND_BEGIN_ARG_INFO_EX(arginfo_f_stub_issue609_counter, 0, 1, 0)
ZEND_END_ARG_INFO()

PHP_FUNCTION(f_Stub_variadicSum);
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_f_stub_variadicsum, 0, 0, IS_LONG, 0)
	ZEND_ARG_VARIADIC_INFO(0, numbers)
ZEND_END_ARG_INFO()


zend_function_entry php_stub_functions[] = {
	ZEND_NS_NAMED_FE("Stub\\Attributes", tagged, ZEND_FN(f_Stub_Attributes_tagged), arginfo_f_stub_attributes_tagged)
ZEND_NAMED_FE(zephir_global_method_test, ZEND_FN(g_stub_zephir_global_method_test), arginfo_g_stub_zephir_global_method_test)
ZEND_NAMED_FE(zephir_global_method_with_type_casting, ZEND_FN(g_stub_zephir_global_method_with_type_casting), arginfo_g_stub_zephir_global_method_with_type_casting)
ZEND_NS_NAMED_FE("Stub", zephir_namespaced_method_test, ZEND_FN(f_Stub_zephir_namespaced_method_test), arginfo_f_stub_zephir_namespaced_method_test)
ZEND_NS_NAMED_FE("Stub", test_call_relative_object_hint, ZEND_FN(f_Stub_test_call_relative_object_hint), arginfo_f_stub_test_call_relative_object_hint)
ZEND_NS_NAMED_FE("Stub", zephir_namespaced_method_with_type_casting, ZEND_FN(f_Stub_zephir_namespaced_method_with_type_casting), arginfo_f_stub_zephir_namespaced_method_with_type_casting)
ZEND_NS_NAMED_FE("Stub", test_call_object_hint, ZEND_FN(f_Stub_test_call_object_hint), arginfo_f_stub_test_call_object_hint)
ZEND_NS_NAMED_FE("Stub", issue1824_defaults, ZEND_FN(f_Stub_issue1824_defaults), arginfo_f_stub_issue1824_defaults)
ZEND_NS_NAMED_FE("Stub", issue2275_check, ZEND_FN(f_Stub_issue2275_check), arginfo_f_stub_issue2275_check)
ZEND_NS_NAMED_FE("Stub", issue2275_numbers, ZEND_FN(f_Stub_issue2275_numbers), arginfo_f_stub_issue2275_numbers)
ZEND_NS_NAMED_FE("Stub", issue2784_read, ZEND_FN(f_Stub_issue2784_read), arginfo_f_stub_issue2784_read)
ZEND_NS_NAMED_FE("Stub", issue2784_write, ZEND_FN(f_Stub_issue2784_write), arginfo_f_stub_issue2784_write)
ZEND_NS_NAMED_FE("Stub", issue2784_unset, ZEND_FN(f_Stub_issue2784_unset), arginfo_f_stub_issue2784_unset)
ZEND_NS_NAMED_FE("Stub", issue2784_isset, ZEND_FN(f_Stub_issue2784_isset), arginfo_f_stub_issue2784_isset)
ZEND_NS_NAMED_FE("Stub", issue2824_pair, ZEND_FN(f_Stub_issue2824_pair), arginfo_f_stub_issue2824_pair)
ZEND_NS_NAMED_FE("Stub", issue2890_items, ZEND_FN(f_Stub_issue2890_items), arginfo_f_stub_issue2890_items)
ZEND_NS_NAMED_FE("Stub", issue609_assign, ZEND_FN(f_Stub_issue609_assign), arginfo_f_stub_issue609_assign)
ZEND_NS_NAMED_FE("Stub", issue609_counter, ZEND_FN(f_Stub_issue609_counter), arginfo_f_stub_issue609_counter)
ZEND_NS_NAMED_FE("Stub", variadicSum, ZEND_FN(f_Stub_variadicSum), arginfo_f_stub_variadicsum)
ZEND_FE_END

};

static const zend_module_dep php_stub_deps[] = {
	ZEND_MOD_REQUIRED("pdo")
	ZEND_MOD_REQUIRED("spl")
	ZEND_MOD_REQUIRED("standard")
	ZEND_MOD_REQUIRED("hash")
	ZEND_MOD_REQUIRED("json")
	ZEND_MOD_END
};

zend_module_entry stub_module_entry = {
	STANDARD_MODULE_HEADER_EX,
	NULL,
	php_stub_deps,
	PHP_STUB_EXTNAME,
	php_stub_functions,
	PHP_MINIT(stub),
	PHP_MSHUTDOWN(stub),
	PHP_RINIT(stub),
	PHP_RSHUTDOWN(stub),
	PHP_MINFO(stub),
	PHP_STUB_VERSION,
	ZEND_MODULE_GLOBALS(stub),
	PHP_GINIT(stub),
	PHP_GSHUTDOWN(stub),
#ifdef ZEPHIR_POST_REQUEST
	PHP_PRSHUTDOWN(stub),
#else
	NULL,
#endif
	STANDARD_MODULE_PROPERTIES_EX
};

/* implement standard "stub" routine to introduce ourselves to Zend */
#ifdef COMPILE_DL_STUB
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(stub)
#endif
