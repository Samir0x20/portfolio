#!/bin/bash
# Parameters for convert
READ_PARAMETERS='-auto-orient -colorspace RGB'
WRITE_PARAMETERS='-quality 85% -colorspace sRGB -interlace Plane -define jpeg:dct-method=float -sampling-factor 4:2:0'

# Return values
BAD_USAGE=1
CONVERT_ERR=2
NO_EXIST=3

# Formatted usage messages
MESSAGE_NO_EXIST="Fichier ou Dossier introuvable,veuillez entrée fichier ou dossier existant, si votre fichier contient des espaces, veuillez ajouté des guillemet autour de votre fichier"
SHORT_USAGE="\e[1mUSAGE\e[0m
    \e[1m${0}\e[0m [\e[1m-c\e[0m] [\e[1m-r\e[0m] [\e[1m-e\e[0m \e[4mextension\e[0m] \e[4mresolution\e[0m [\e[4mfilename_or_directory\e[0m]
or
    \e[1m${0} --help\e[0m
for detailed help."
USAGE="$SHORT_USAGE

The order of the options does not matter. However, if \e[4mfilename_or_directory\e[0m is given and is a number, it must appear after \e[4mresolution\e[0m.

  \e[1m-c\e[0m, \e[1m--strip\e[0m
    Compress more by removing metadata from the file.

  \e[1m-r\e[0m, \e[1m--recursive\e[0m
    If \e[4mfilename_or_directory\e[0m is a directory, recursively compress JPEG in subdirectories.
    Has no effect if \e[4mfilename_or_directory\e[0m is a regular file.
    This option has the same effect when file and directories are given on stdin.

  \e[1m-e\e[0m \e[4mextension\e[0m, \e[1m--ext\e[0m \e[4mextension\e[0m
    Change the extension of processed files to \e[4mextension\e[0m, even if the compression fails or does not actually happen.
    Renaming does not take place if it gives a filename that already exists, nor if the file being processed is not a JPEG file.

  \e[4mresolution\e[0m
    A number indicating the size in pixels of the smallest side.
    Smaller images will not be enlarged, but they will still be potentially compressed.

  \e[4mfilename_or_directory\e[0m
    If a filename is given, the file is compressed. If a directory is given, all the JPEG files in it are compressed.
    Can't begins with a dash (-).
    If it is not given at all, ${0} process files and directories whose name are given on stdin, one by line.

\e[1mDESCRIPTION\e[0m
    Compress the given picture or the jpeg located in the given directory. If none is given, read filenames from stdin, one by line.

\e[1mCOMPRESSION\e[0m
    The file written is a JPEG with quality of 85% and chroma halved. This is a lossy compression to reduce file size. However, it is calculated with precision (so it is not suitable for creating thumbnail collections of large images). The steps of the compression are:

      1. The entire file is read in.
      2. Its color space is converted to a linear space (RGB). This avoids a color shift usually seen when resizing images.
      3. If the smallest side of the image is larger than the given resolution (in pixels), the image is resized so that this side has this size.
      4. The image is converted (back) to the standard sRGB color space.
      5. The image is converted to the frequency domain according to the JPEG algorithm using an accurate Discrete Cosine Transform (DCT is calculated with the float method) and encoded in JPEG 85% quality, chroma halved. (The JPEG produced is progressive: the loading is done on the whole image by improving the quality gradually)."

extension=""
resolution="NULL"
recursive="false"
args=""
global_new_file=""

function print_without_formatting () {
    # Output the value of "$1" without formatting
    echo "$1" | sed 's/\\e\[[0-9;]\+m//g'
}

function parse_args () {
    #fonction qui initialise les parametres
    check_for_help "$@"   
    count=0
    val=("$@")
    type_image='jpg jpeg jpe jif jfif jfi JPEG JPE JIF JFIF PFI'
    
    while ((count<$#)) # parcours les parametres 
    do
    	case "${val[$count]}" in 
    		"-r"|"--recursive") 
    			recursive="true"
    			;;
    			
		"-e"|"--ext")
			((count++))			
			if [[ $type_image =~ "${val[$count]}" ]];then # verifie si l'extension est bon
				extension=${val[$count]}
			else
				echo -e "-e argument must be one of the $type_image"
				echo -e "$SHORT_USAGE" 
				return $BAD_USAGE
			fi
			;;
		
		"-c"|"--strip")		
			additional_write_parameters="-strip"
			;;
			
		*)
			
			if ! [[ "${val[$count]}" =~ [a-z] ]];then
				resolution=${val[$count]}
			else
				args=${val[$count]} 
			fi
			;;
	esac  
	((count++))	 			 	  			
    	    
    done
    
    if [ $# = 0 ] || [ $resolution = "NULL" ];then #verifie s'il y a une resolution
        echo "Missing resolution"
        echo -e "$SHORT_USAGE" 
        return $BAD_USAGE 
    fi
    convertie "$args"	
}

function convertie () {
    #Fonction qui gére le fichier/dossier en entrée
    if [ "$@"  = "" ];then # partie input

        read FILE
        if [ -d "$FILE" ] || [ -f "$FILE" ];then
                args=$FILE
                compresse "$args"                     
        else
                echo $MESSAGE_NO_EXIST>&2
                return $NO_EXIST
        fi
        
    else #partie passer en parametre
        if [ -e "$@" ];then
                if ! [[ "$@" =~ "-" ]];then
                        compresse "$@"
                else 
                        echo $MESSAGE_NO_EXIST>&2
                        return $NO_EXIST
                fi

        else
                echo $MESSAGE_NO_EXIST>&2
                return $NO_EXIST
        fi
    fi
}

function check_for_help () {
    #Fonction qui verifie si help est appelé en paramtre 
    for i in "$@"
    do  
    	if [ "$i" = "--help" ] || [ "$i" = "-h" ] || [ "$i" = "-help" ];then
    		echo -e "$USAGE"
    		exit 0
    	fi
    done
    
}

function is_jpeg () {
    #Fonction qui verifie si le fichier est un jpeg
    mon_fichier=$(file -i "$1")
    if  [[ "$mon_fichier" =~ "image/jpeg" ]];then
    	return 0
    fi
    return 1
}

function normalize () {     
    global_new_file="${1%.*}.$extension"
    if [ -n "$extension" ] && is_jpeg "$1" && ! [ -e "$global_new_file" ] ; then
    	# verifie si le fichier qu'on converti existe deja ou pas 
    	mv "$1" "${1%.*}.$extension" # renomme le fichier 
    else
    	global_new_file="$@"
    fi 
}

function compresse() {
    #Fonction qui converti le fichier 
    if [ -f "$@" ];then
    	my_file="temp_file" 
    	#echo $READ_PARAMETERS $1 -resize "$resolution"x"$resolution^>" $additional_write_parameters $WRITE_PARAMETERS $my_file
        convert $READ_PARAMETERS "$@" -resize "$resolution"x"$resolution^>" $additional_write_parameters $WRITE_PARAMETERS $my_file       
        file0=$(mktemp )
        if [ -e $my_file ];then #verifie si convert a bien crée une imagine
        	cp -f $my_file $file0
        	file1=$(stat -c %s "$1")
        	file2=$(stat -c %s "$file0")
        	if [ "$file1" -gt "$file2" ];then
        		#verifie si le nouveau fichier est plus petit (octet)
        		cp -f "$file0" "$@" #on copie le fichier
        	else
        		echo "Pas compressé. $@ pas modifié." 
        	fi
        	rm $my_file
        else
        	return $CONVERT_ERR
        fi
        
        normalize "$@"
        echo $global_new_file
        rm $file0 #supprimé le fichier  
        return 0
     
    elif [ -d $1 ] && [ $recursive = "false" ] ;then #partie no recusive
        for line in `ls $1`
        do
                if  is_jpeg "$1/$line" && ! [ -d "$1/$line" ];then
                	compresse "$1/$line"
                fi 
        done

    elif [ -d $1 ] && [ $recursive = "true" ];then #partie recusive
        for line in `ls $1`
        do 
                if is_jpeg "$1/$line" || [ -d "$1/$line" ];then
                	compresse $1/$line
        	fi
        done
    fi
 
}
parse_args "$@"
