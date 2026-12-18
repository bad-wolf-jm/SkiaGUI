#include <iostream>
#include <list>

#include <codecvt>
#include <direct.h>
#include <dwrite.h>

std::list<std::string> get_font_paths( std::wstring const &family_name, bool is_bold, bool is_italic )
{
    std::list<std::string> fonts_filename_list;
    HRESULT                hr;

    IDWriteFactory *dwrite_factory;
    hr = DWriteCreateFactory( DWRITE_FACTORY_TYPE_ISOLATED, __uuidof( IDWriteFactory ),
                              reinterpret_cast<IUnknown **>( &dwrite_factory ) );
    if( FAILED( hr ) )
        return fonts_filename_list;

    IDWriteFontCollection *sys_collection;
    hr = dwrite_factory->GetSystemFontCollection( &sys_collection, false );
    if( FAILED( hr ) )
    {
        dwrite_factory->Release();
        return fonts_filename_list;
    }

    UINT32 index;
    BOOL   exists;
    sys_collection->FindFamilyName( family_name.c_str(), &index, &exists );
    if( FAILED( hr ) )
    {
        sys_collection->Release();
        dwrite_factory->Release();

        return fonts_filename_list;
    }

    if( !exists )
    {
        std::wcout << L"The font '" << family_name << L"' does not exist" << std::endl;

        sys_collection->Release();
        dwrite_factory->Release();
        return fonts_filename_list;
    }

    IDWriteFontFamily *font_family;
    hr = sys_collection->GetFontFamily( index, &font_family );
    if( FAILED( hr ) )
    {
        sys_collection->Release();
        dwrite_factory->Release();
        return fonts_filename_list;
    }

    IDWriteFont       *matching_font;
    DWRITE_FONT_WEIGHT weight = is_bold ? DWRITE_FONT_WEIGHT_BOLD : DWRITE_FONT_WEIGHT_REGULAR;
    DWRITE_FONT_STYLE  style  = is_italic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL;

    hr = font_family->GetFirstMatchingFont( weight, DWRITE_FONT_STRETCH_NORMAL, style, &matching_font );
    if( FAILED( hr ) )
    {
        font_family->Release();
        sys_collection->Release();
        dwrite_factory->Release();

        return fonts_filename_list;
    }

    IDWriteFontFace *font_face;
    hr = matching_font->CreateFontFace( &font_face );
    if( FAILED( hr ) )
    {
        matching_font->Release();
        font_family->Release();
        sys_collection->Release();
        dwrite_factory->Release();

        return fonts_filename_list;
    }

    UINT file_count;
    hr = font_face->GetFiles( &file_count, NULL );
    if( FAILED( hr ) )
    {
        font_face->Release();
        matching_font->Release();
        font_family->Release();
        sys_collection->Release();
        dwrite_factory->Release();

        return fonts_filename_list;
    }

    IDWriteFontFile **font_files = new IDWriteFontFile *[file_count];
    hr                           = font_face->GetFiles( &file_count, font_files );
    if( FAILED( hr ) )
    {
        font_face->Release();
        matching_font->Release();
        font_family->Release();
        sys_collection->Release();
        dwrite_factory->Release();

        return fonts_filename_list;
    }

    for( int i = 0; i < file_count; i++ )
    {
        LPCVOID font_file_reference_key;
        UINT    font_file_reference_key_size;
        hr = font_files[i]->GetReferenceKey( &font_file_reference_key, &font_file_reference_key_size );
        if( FAILED( hr ) )
        {
            font_files[i]->Release();
            continue;
        }

        IDWriteFontFileLoader *loader;
        hr = font_files[i]->GetLoader( &loader );
        if( FAILED( hr ) )
        {
            font_files[i]->Release();
            continue;
        }

        IDWriteLocalFontFileLoader *local_loader;
        hr = loader->QueryInterface( __uuidof( IDWriteLocalFontFileLoader ), (void **)&local_loader );
        if( FAILED( hr ) )
        {
            loader->Release();
            font_files[i]->Release();
            continue;
        }

        UINT32 path_length;
        hr = local_loader->GetFilePathLengthFromKey( font_file_reference_key, font_file_reference_key_size, &path_length );
        if( FAILED( hr ) )
        {
            local_loader->Release();
            loader->Release();
            font_files[i]->Release();
            continue;
        }

        WCHAR *path = new WCHAR[path_length + 1];
        hr          = local_loader->GetFilePathFromKey( font_file_reference_key, font_file_reference_key_size, path, path_length + 1 );
        if( FAILED( hr ) )
        {
            local_loader->Release();
            loader->Release();
            font_files[i]->Release();
            continue;
        }

        std::wstring wstr( path );

        std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> converter;

        fonts_filename_list.push_back( converter.to_bytes( wstr ) );

        local_loader->Release();
        loader->Release();
        font_files[i]->Release();
    }

    font_face->Release();
    matching_font->Release();
    font_family->Release();
    sys_collection->Release();
    dwrite_factory->Release();

    return fonts_filename_list;
}
