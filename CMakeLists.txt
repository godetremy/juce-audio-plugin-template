cmake_minimum_required(VERSION 3.22)

project(AUDIO_PLUGIN_NAME VERSION 0.0.1)

# If you've installed JUCE somehow (via a package manager, or directly using the CMake install
# target), you'll need to tell this project that it depends on the installed copy of JUCE. If you've
# included JUCE directly in your source tree (perhaps as a submodule), you'll need to tell CMake to
# include that subdirectory as part of the build.

# If you've installed JUCE to your system
find_package(JUCE CONFIG REQUIRED)
# or if you've put JUCE in a subdirectory called JUCE
# add_subdirectory(JUCE)

# If you are building a VST2 or AAX plugin, CMake needs to be told where to find these SDKs on your
# system. This setup should be done before calling `juce_add_plugin`.

# juce_set_vst2_sdk_path(...)
# juce_set_aax_sdk_path(...)

juce_add_plugin(AUDIO_PLUGIN_NAME
	VERSION                         0.0.1                       # Set this if the plugin version is different to the project version
	#ICON_BIG                       ...                         # ICON_* arguments specify a path to an image file to use as an icon for the Standalone
	#ICON_SMALL                     ...
	COMPANY_NAME                    "MyAwesomePluginCompany"    # Specify the name of the plugin's author
	IS_SYNTH                        TRUE                        # Is this a synth or an effect?
	NEEDS_MIDI_INPUT                TRUE                        # Does the plugin need midi input?
	NEEDS_MIDI_OUTPUT               FALSE                       # Does the plugin need midi output?
	IS_MIDI_EFFECT                  FALSE                       # Is this plugin a MIDI effect?
	#EDITOR_WANTS_KEYBOARD_FOCUS    TRUE/FALSE                  # Does the editor need keyboard focus?
	#COPY_PLUGIN_AFTER_BUILD        TRUE/FALSE                  # Should the plugin be installed to a default location after building?
	PLUGIN_MANUFACTURER_CODE        Juce                        # A four-character manufacturer id with at least one upper-case character
	PLUGIN_CODE                     Dem0                        # A unique four-character plugin id with exactly one upper-case character
																# GarageBand 10.3 requires the first letter to be upper-case, and the remaining letters to be lower-case
	FORMATS                         AU VST3 Standalone          # The formats to build. Other valid formats are: AAX Unity VST AU AUv3
	PRODUCT_NAME                    "My Audio Plugin"			# The name of the final executable, which can differ from the target name
)


juce_generate_juce_header(AUDIO_PLUGIN_NAME)

# `target_sources` adds source files to a target. We pass the target that needs the sources as the
# first argument, then a visibility parameter for the sources which should normally be PRIVATE.
# Finally, we supply a list of source files that will be built into the target. This is a standard
# CMake command.

target_sources(AUDIO_PLUGIN_NAME
	PRIVATE
		srcs/PluginEditor.cpp
		srcs/PluginProcessor.cpp
)

# `target_compile_definitions` adds some preprocessor definitions to our target. In a Projucer
# project, these might be passed in the 'Preprocessor Definitions' field. JUCE modules also make use
# of compile definitions to switch certain features on/off, so if there's a particular feature you
# need that's not on by default, check the module header for the correct flag to set here. These
# definitions will be visible both to your code, and also the JUCE module code, so for new
# definitions, pick unique names that are unlikely to collide! This is a standard CMake command.

target_compile_definitions(AUDIO_PLUGIN_NAME
	PUBLIC
		# JUCE_WEB_BROWSER and JUCE_USE_CURL would be on by default, but you might not need them.
		JUCE_WEB_BROWSER=0  # If you remove this, add `NEEDS_WEB_BROWSER TRUE` to the `juce_add_plugin` call
		JUCE_USE_CURL=0     # If you remove this, add `NEEDS_CURL TRUE` to the `juce_add_plugin` call
		JUCE_VST3_CAN_REPLACE_VST2=0
)

# If your target needs extra binary assets, you can add them here. The first argument is the name of
# a new static library target that will include all the binary resources. There is an optional
# `NAMESPACE` argument that can specify the namespace of the generated binary data class. Finally,
# the SOURCES argument should be followed by a list of source files that should be built into the
# static library. These source files can be of any kind (wav data, images, fonts, icons etc.).
# Conversion to binary-data will happen when your target is built.

juce_add_binary_data(AUDIO_PLUGIN_NAME_ASSETS
	SOURCES
		assets/whitenoise.wav
)

# `target_include_directories` specifies additional include paths that will be used when compiling this target.
# In this case, we're adding the project's `include` directory so that headers located there can be found by
# the compiler. The `PRIVATE` keyword means that this include path will only be used when compiling this
# target itself, and will not be propagated to targets that depend on it. This is a standard CMake command.

target_include_directories(AUDIO_PLUGIN_NAME
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/includes
)

# `target_link_libraries` links libraries and JUCE modules to other libraries or executables. Here,
# we're linking our executable target to the `juce::juce_audio_utils` module. Inter-module
# dependencies are resolved automatically, so `juce_core`, `juce_events` and so on will also be
# linked automatically. If we'd generated a binary data target above, we would need to link to it
# here too. This is a standard CMake command.

target_link_libraries(AUDIO_PLUGIN_NAME
	PRIVATE
		AUDIO_PLUGIN_NAME_ASSETS
		juce::juce_audio_utils
	PUBLIC
		juce::juce_recommended_config_flags
		juce::juce_recommended_lto_flags
		juce::juce_recommended_warning_flags
)
