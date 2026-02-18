#include <iostream>
#include <vector>
#include <wx/wx.h>
#include <wx/filedlg.h>
#include <wx/filename.h>
#include <wx/dir.h>
// Library for cross platform audio playing
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

// GUI Frame
class MyFrame : public wxFrame
{
public:
    // Listing of the files/songs
    std::vector<std::string> playlist;
    int currentIndex = -1;

    // Audio variables
    ma_engine engine;
    ma_sound currentSound;
    bool soundLoaded = false;
    float volume = 1.0f;

    // GUI elements
    wxTextCtrl* folderPath;
    wxListBox* fileList;
    wxStaticText* nextLabel;
    wxButton* nextButton;
    wxButton* prevButton;
    wxButton* startStopButton;
    wxSlider* volumeSlider;
    wxTimer* playTimer; 
    bool isPlaying = false;

    MyFrame() : wxFrame(nullptr, wxID_ANY, "Music Player", wxDefaultPosition, wxSize(850, 750))
    {
        // Initialize audio engine
        if (ma_engine_init(NULL, &engine) != MA_SUCCESS){
            wxMessageBox("Failed to initialize audio engine!");
        }

        // Panel + Layout
        wxPanel* panel = new wxPanel(this);
        wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

        // Folder selection
        wxBoxSizer* folderSizer = new wxBoxSizer(wxVERTICAL);
        folderPath = new wxTextCtrl(panel, wxID_ANY);
        wxButton* browseButton = new wxButton(panel, wxID_ANY, "Browse Folder");

        folderSizer->Add(folderPath, 1, wxEXPAND | wxALL, 5);
        folderSizer->Add(browseButton, 0, wxALL, 5);
        mainSizer->Add(folderSizer, 0, wxEXPAND);

        // File list
        fileList = new wxListBox(panel, wxID_ANY);
        mainSizer->Add(fileList, 1, wxEXPAND | wxALL, 5);

        // Next label
        nextLabel = new wxStaticText(panel, wxID_ANY, "Next: None");
        mainSizer->Add(nextLabel, 0, wxALIGN_CENTER | wxALL, 5);

        // Controls row
        wxBoxSizer* controls = new wxBoxSizer(wxHORIZONTAL);
        prevButton = new wxButton(panel, wxID_ANY, "Previous");
        nextButton = new wxButton(panel, wxID_ANY, "Next");
        // Start/Stop button
        startStopButton = new wxButton(panel, wxID_ANY, "Start");

        controls->Add(prevButton, 1, wxALL, 5);
        controls->Add(startStopButton, 1, wxALL, 5);
        controls->Add(nextButton, 1, wxALL, 5);
        mainSizer->Add(controls, 0, wxEXPAND);

        panel->SetSizer(mainSizer);

        // Volume slider
        volumeSlider = new wxSlider(panel, wxID_ANY, 100, 0, 100, wxDefaultPosition, wxDefaultSize, wxSL_HORIZONTAL | wxSL_LABELS);
        mainSizer->Add(volumeSlider, 0, wxEXPAND | wxALL, 5);

        // Auto-loop timer in 200ms
        playTimer = new wxTimer(this);
        playTimer->Start(200);

        // Bind events
        browseButton->Bind(wxEVT_BUTTON, &MyFrame::OnBrowse, this);
        startStopButton->Bind(wxEVT_BUTTON, &MyFrame::OnStartStop, this);
        nextButton->Bind(wxEVT_BUTTON, &MyFrame::OnNext, this);
        prevButton->Bind(wxEVT_BUTTON, &MyFrame::OnPrevious, this);
        volumeSlider->Bind(wxEVT_SLIDER, [&](wxCommandEvent&) {
            volume = volumeSlider->GetValue() / 100.0f;
            if (soundLoaded) {
                ma_sound_set_volume(&currentSound, volume);
            }
        });
        Bind(wxEVT_TIMER, &MyFrame::OnTimer, this, playTimer->GetId());
        Bind(wxEVT_CLOSE_WINDOW, &MyFrame::OnClose, this);
    }


private:
    void OnBrowse(wxCommandEvent&)
    {
        wxDirDialog dialog(this, "Select Music Folder");

        if (dialog.ShowModal() == wxID_OK)
        {
            wxString folder = dialog.GetPath();
            folderPath->SetValue(folder);

            playlist.clear();
            fileList->Clear();
            currentIndex = -1;

            wxDir dir(folder);
            wxString filename;
            bool cont = dir.GetFirst(&filename, "*.wav", wxDIR_FILES);

            while (cont)
            {
                wxString fullPath = folder + "\\" + filename;
                playlist.push_back(std::string(fullPath.mb_str()));
                fileList->Append(filename);

                cont = dir.GetNext(&filename);
            }

            if (!playlist.empty())
            {
                currentIndex = 0;
                UpdateNextLabel();
            }
        }
    }

    void PlayCurrent()
    {
        if (playlist.empty() || currentIndex < 0)
            return;

        // Stop previous sound
        if (soundLoaded)
        {
            ma_sound_stop(&currentSound);
            ma_sound_uninit(&currentSound);
            soundLoaded = false;
        }

        // Init current sound
        if (ma_sound_init_from_file(&engine,
                                    playlist[currentIndex].c_str(),
                                    0,
                                    NULL,
                                    NULL,
                                    &currentSound) == MA_SUCCESS)
        {
            ma_sound_set_volume(&currentSound, volume);
            ma_sound_start(&currentSound);
            soundLoaded = true;
        }

        UpdateNextLabel();
        fileList->SetSelection(currentIndex);  // highlight current
    }

    void OnNext(wxCommandEvent&)
    {
        if (playlist.empty()) return;

        currentIndex = (currentIndex + 1) % playlist.size();
        PlayCurrent();
    }

    void OnPrevious(wxCommandEvent&)
    {
        if (playlist.empty()) return;

        currentIndex--;
        if (currentIndex < 0)
            currentIndex = playlist.size() - 1;

        PlayCurrent();
    }

    void UpdateNextLabel()
    {
        if (playlist.empty())
        {
            nextLabel->SetLabel("Next: None");
            return;
        }

        int nextIndex = (currentIndex + 1) % playlist.size();

        wxFileName fn(playlist[nextIndex]);
        nextLabel->SetLabel("Next: " + fn.GetFullName());
    }

    void OnTimer(wxTimerEvent&)
    {
        if (!isPlaying || playlist.empty() || !soundLoaded)
            return;

        // Check if current sound has finished
        if (ma_sound_at_end(&currentSound))
        {
            // Move to next track (looping)
            currentIndex = (currentIndex + 1) % playlist.size();
            PlayCurrent();
        }
    }

    void OnStartStop(wxCommandEvent&)
    {
        if (playlist.empty()) return;

        if (!isPlaying)
        {
            startStopButton->SetLabel("Stop");
            isPlaying = true;

            if (currentIndex < 0)
                currentIndex = 0;

            PlayCurrent();
        }
        else
        {
            startStopButton->SetLabel("Start");
            isPlaying = false;

            if (soundLoaded)
            {
                ma_sound_stop(&currentSound);
            }
        }
    }

    void OnClose(wxCloseEvent& event)
    {
        // Stop and clean up the audio playing
        if (soundLoaded)
        {
            ma_sound_stop(&currentSound);
            ma_sound_uninit(&currentSound);
        }

        // Cleanup the timer
        playTimer->Stop();
        delete playTimer;

        // Close the audio engine use and close app
        ma_engine_uninit(&engine);
        Destroy();
    }
};


// Main
class MyApp : public wxApp
{
public:
    bool OnInit()
    {
        MyFrame* frame = new MyFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);